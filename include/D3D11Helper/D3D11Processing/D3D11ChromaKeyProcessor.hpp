#pragma once
#include <D3D11Helper/D3D11Processing/D3D11ProcessingContext.hpp>
#include <D3D11Helper/D3D11Gpu/D3D11ResourceView.hpp>
#include <D3D11Helper/D3D11Gpu/D3D11ComputePipeline.hpp>

namespace D3D11CoreLib::Processing {

class D3D11ChromaKeyProcessor {
public:
    void Initialize(D3D11ProcessingContext& context);

    void DispatchChromaKey(ID3D11DeviceContext* context, D3D11Resource& src, D3D11Resource& dst,
        const ChromaKeyDesc& desc);

    // The external owner keeps borrowed resources alive through GPU completion.
    void DispatchChromaKeyView(ID3D11DeviceContext* context, D3D11ResourceView src, D3D11ResourceView dst,
        const ChromaKeyDesc& desc);

    D3D11Resource CreateOutputTexture(D3D11Core& core, UINT width, UINT height, DXGI_FORMAT format) const;

private:
    D3D11ProcessingContext* m_context = nullptr;
    D3D11ComputePipeline m_pipeline;
};

} // namespace D3D11CoreLib::Processing
