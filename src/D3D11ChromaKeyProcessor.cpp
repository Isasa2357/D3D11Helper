#include <D3D11Helper/D3D11Processing/D3D11ChromaKeyProcessor.hpp>
#include <D3D11Helper/D3D11Processing/D3D11ProcessingShaderCache.hpp>
#include <D3D11Helper/D3D11Processing/D3D11TextureViews.hpp>
#include <D3D11Helper/D3D11Gpu/D3D11Helpers.hpp>

#include <cmath>
#include <utility>

namespace D3D11CoreLib::Processing {
namespace {

struct Constants {
    UINT width, height;
    INT srcX, srcY, dstX, dstY;
    float tolerance, softness;
    float keyColor[3];
    UINT outputMode;
    UINT method;
    float first, second, padding;
    float foreground[3][4];
};
static_assert(sizeof(Constants) == 112, "ChromaKeyConstants layout");

DXGI_FORMAT KeyViewFormat(DXGI_FORMAT resource, DXGI_FORMAT requested) {
    const auto view = requested == DXGI_FORMAT_UNKNOWN ? resource : requested;
    if ((view == DXGI_FORMAT_R8G8B8A8_UNORM && (resource == view || resource == DXGI_FORMAT_R8G8B8A8_TYPELESS)) ||
        (view == DXGI_FORMAT_B8G8R8A8_UNORM && (resource == view || resource == DXGI_FORMAT_B8G8R8A8_TYPELESS)))
        return view;
    throw UnsupportedFormatError("ChromaKey requires a compatible RGBA8 or BGRA8 UNORM view");
}

Constants MakeConstants(const ChromaKeyDesc& desc, UINT srcW, UINT srcH, UINT dstW, UINT dstH) {
    for (float value : desc.keyColor) {
        if (!std::isfinite(value) || value < 0 || value > 1)
            throw ValidationError("ChromaKey: keyColor must contain finite normalized RGB values");
    }
    if (!std::isfinite(desc.tolerance) || desc.tolerance < 0 ||
        !std::isfinite(desc.softness) || desc.softness < 0)
        throw ValidationError("ChromaKey: tolerance and softness must be finite and nonnegative");
    if (desc.outputMode != ChromaKeyOutputMode::BinaryMatte && desc.outputMode != ChromaKeyOutputMode::KeyedColor &&
        desc.outputMode != ChromaKeyOutputMode::Matte) throw ValidationError("ChromaKey: invalid outputMode");
    const auto src = ResolveRect(desc.srcRect, srcW, srcH);
    const auto dst = ResolveRect(desc.dstRect, dstW, dstH);
    ValidateRectInside(src, srcW, srcH, "ChromaKey", "srcRect");
    ValidateRectInside(dst, dstW, dstH, "ChromaKey", "dstRect");
    if (src.width != dst.width || src.height != dst.height)
        throw ValidationError("ChromaKey: source and destination rectangles must have equal extents");
    Constants data{src.width, src.height, src.x, src.y, dst.x, dst.y, desc.tolerance, desc.softness,
        {desc.keyColor[0], desc.keyColor[1], desc.keyColor[2]}, static_cast<UINT>(desc.outputMode)};
    if (desc.outputMode != ChromaKeyOutputMode::BinaryMatte) return data;
    const auto& b = desc.binary;
    auto unit = [](float v) {
        if (!std::isfinite(v) || v < 0.f || v > 1.f) throw ValidationError("Binary key parameter outside [0,1]");
        return v;
    };
    data.method = static_cast<UINT>(b.method);
    switch (b.method) {
    case BinaryKeyMethod::HueDominance:
        data.first = std::cos(unit(b.hueDegrees / 180.f) * 3.14159265f);
        data.second = unit(b.minExcess); break;
    case BinaryKeyMethod::ChannelDifference:
        data.first = unit(b.screenFraction); data.second = unit(b.balance); break;
    case BinaryKeyMethod::FilteredChroma:
        data.first = unit(b.similarity); data.second = unit(b.neighborWeight); break;
    case BinaryKeyMethod::Polyhedron:
        data.first = unit(b.rgbRadius); data.second = unit(b.protection); break;
    case BinaryKeyMethod::LocalUnmix:
        data.first = unit(b.minBackgroundWeight); data.second = unit(b.maxResidual); break;
    default: throw ValidationError("Invalid binary key method");
    }
    for (int i = 0; i < 3; ++i)
        for (int c = 0; c < 3; ++c) data.foreground[i][c] = unit(b.foreground[i][c]);
    return data;
}

} // namespace

void D3D11ChromaKeyProcessor::Initialize(D3D11ProcessingContext& context) {
    D3D11ProcessingShaderCache cache;
    cache.Initialize(context);
    D3D11ComputePipeline pipeline;
    const auto& shader = cache.GetComputeShader("ChromaKeyRgba.hlsl");
    pipeline.Initialize(context.GetDevice(), shader);
    m_pipeline = std::move(pipeline);
    m_context = &context;
}

void D3D11ChromaKeyProcessor::DispatchChromaKeyView(ID3D11DeviceContext* context,
    D3D11ResourceView src, D3D11ResourceView dst, const ChromaKeyDesc& desc) {
    Detail::D3D11ScopedResourceViewAdapter source(src);
    Detail::D3D11ScopedResourceViewAdapter target(dst);
    DispatchChromaKey(context, source.Resource(), target.Resource(), desc);
}

void D3D11ChromaKeyProcessor::DispatchChromaKey(ID3D11DeviceContext* context,
    D3D11Resource& src, D3D11Resource& dst, const ChromaKeyDesc& desc) {
    if (!m_context || !context || !src.Get() || !dst.Get() || src.Get() == dst.Get())
        throw ValidationError("ChromaKey requires an initialized context and distinct input/output resources");
    const auto input = src.GetTexture2DDesc();
    const auto output = dst.GetTexture2DDesc();
    if (input.ArraySize != 1 || output.ArraySize != 1 ||
        input.SampleDesc.Count != 1 || output.SampleDesc.Count != 1)
        throw ValidationError("ChromaKey requires single-sample, non-array Texture2D resources");
    if (!(input.BindFlags & D3D11_BIND_SHADER_RESOURCE) || !(output.BindFlags & D3D11_BIND_UNORDERED_ACCESS))
        throw ValidationError("ChromaKey requires an SRV input and UAV output");

    const auto srcFormat = KeyViewFormat(input.Format, desc.srcFormat);
    const auto dstFormat = KeyViewFormat(output.Format, desc.dstFormat);
    const auto constants = MakeConstants(desc, static_cast<UINT>(input.Width), input.Height,
        static_cast<UINT>(output.Width), output.Height);
    auto srv = CreateRgbaTextureViewSet(*m_context, src, true, false, srcFormat);
    auto uav = CreateRgbaTextureViewSet(*m_context, dst, false, true, dstFormat);

    m_context->UpdateConstants(context, &constants, sizeof(constants));
    auto* cb = m_context->ConstantBuffer();
    context->CSSetConstantBuffers(0, 1, &cb);
    context->CSSetShaderResources(0, 1, srv.srv.GetAddressOf());
    context->CSSetUnorderedAccessViews(0, 1, uav.uav.GetAddressOf(), nullptr);
    m_pipeline.Dispatch(context, (constants.width + 15) / 16, (constants.height + 15) / 16);
    ID3D11ShaderResourceView* nullSrv = nullptr;
    ID3D11UnorderedAccessView* nullUav = nullptr;
    context->CSSetShaderResources(0, 1, &nullSrv);
    context->CSSetUnorderedAccessViews(0, 1, &nullUav, nullptr);
    cb = nullptr;
    context->CSSetConstantBuffers(0, 1, &cb);
}

D3D11Resource D3D11ChromaKeyProcessor::CreateOutputTexture(D3D11Core& core, UINT width, UINT height,
    DXGI_FORMAT format) const {
    if (!m_context || !width || !height) throw ValidationError("ChromaKey: invalid context or output size");
    KeyViewFormat(format, DXGI_FORMAT_UNKNOWN);
    if (format == DXGI_FORMAT_R8G8B8A8_UNORM ? !m_context->SupportsRgba8Uav() : !m_context->SupportsBgra8Uav())
        throw UnsupportedFeatureError("ChromaKey: output format does not support typed UAV stores");
    return CreateTexture2D(core, width, height, format, D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_UNORDERED_ACCESS);
}

} // namespace D3D11CoreLib::Processing
