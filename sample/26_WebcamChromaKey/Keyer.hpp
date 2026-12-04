#pragma once
#include <D3D11Helper/D3D11Gpu/D3D11TextureTransfer.hpp>
#include <D3D11Helper/D3D11Processing/D3D11Processing.hpp>
#include <filesystem>

using namespace D3D11CoreLib;
using namespace D3D11CoreLib::Processing;
using CpuImage = D3D11CpuImage;

inline constexpr char keyBackend[] = "D3D11";

class Keyer {
public:
    Keyer() {
        D3D11CoreConfig config;
        config.enableDebugLayer = false;
        config.enableInfoQueue = false;
        config.allowWarpAdapter = true;
        core_ = D3D11Core::CreateShared(config);
        wchar_t executable[32768];
        DWORD length = GetModuleFileNameW(nullptr, executable, _countof(executable));
        if (!length || length == _countof(executable)) throw std::runtime_error("Cannot locate shader assets");
        const auto shaders = std::filesystem::path(executable).parent_path() / "D3D11Helper/shaders/D3D11Processing";
        processing_.Initialize(*core_, shaders);
        key_.Initialize(processing_);
    }

    CpuImage Run(const CpuImage& input, const ChromaKeyDesc& settings) {
        if (input.width != width_ || input.height != height_) {
            source_ = CreateTexture2DFromCpuImage(*core_, input);
            output_ = key_.CreateOutputTexture(*core_, input.width, input.height, DXGI_FORMAT_R8G8B8A8_UNORM);
            width_ = input.width;
            height_ = input.height;
        } else {
            UpdateTexture2DFromCpuImage(*core_, source_, input);
        }
        key_.DispatchChromaKey(core_->GetImmediateContext(), source_, output_, settings);
        return ReadbackTexture2DToCpuImage(*core_, output_);
    }

private:
    std::shared_ptr<D3D11Core> core_;
    D3D11ProcessingContext processing_;
    D3D11ChromaKeyProcessor key_;
    D3D11Resource source_, output_;
    UINT width_ = 0, height_ = 0;
};
