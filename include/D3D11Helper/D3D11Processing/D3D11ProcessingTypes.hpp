#pragma once
//
// D3D11ProcessingTypes.hpp
// Common public types for the D3D11 Processing Layer.
//
#include <D3D11Helper/D3D11Core/D3D11Common.hpp>

#include <stdexcept>
#include <string>

namespace D3D11CoreLib {
namespace Processing {

struct ProcessingRect {
    INT x = 0;
    INT y = 0;
    UINT width = 0;
    UINT height = 0;
};

enum class ProcessingFilter : UINT {
    Point = 0,
    Linear = 1,
};

enum class ProcessingColorMatrix : UINT {
    Identity = 0,
    BT601 = 1,
    BT709 = 2,
    BT2020 = 3,
};

enum class ProcessingColorRange : UINT {
    Full = 0,
    Limited = 1,
};

enum class ProcessingAlphaMode : UINT {
    Ignore = 0,
    Preserve = 1,
    Premultiplied = 2,
};

enum class RemapCoordinateMode : UINT {
    AbsolutePixels = 0,
    NormalizedZeroToOne = 1,
};

enum class RemapBorderMode : UINT {
    Clamp = 0,
    Constant = 1,
};

enum class CompositeBlendMode : UINT {
    Copy = 0,
    AlphaBlend = 1,
    PremultipliedAlpha = 2,
    Add = 3,
};

enum class BlurMode : UINT {
    Box = 0,
    Gaussian = 1,
};

enum class BlurEdgeMode : UINT {
    Clamp = 0,
    Constant = 1,
};

enum class RegionShape : UINT {
    Circle = 0,
    Rect = 1,
};

enum class RegionSelection : UINT {
    Inside = 0,
    Outside = 1,
};

enum class RegionEffectMode : UINT {
    Copy = 0,
    Darken = 1,
    Tint = 2,
    Grayscale = 3,
    Highlight = 4,
    AlphaFade = 5,
    Vignette = 6,
};

enum class KernelFilterMode : UINT {
    Custom3x3 = 0,
    Sharpen = 1,
    EdgeDetect = 2,
};

enum class KernelEdgeMode : UINT {
    Clamp = 0,
    Constant = 1,
};


enum class MaskChannel : UINT {
    Red = 0,
    Green = 1,
    Blue = 2,
    Alpha = 3,
    Luma = 4,
};

enum class MaskApplyMode : UINT {
    ApplyAlpha = 0,
    MultiplyRgb = 1,
    MultiplyRgba = 2,
    ReplaceAlpha = 3,
};

enum class MaskCombineMode : UINT {
    Add = 0,
    Multiply = 1,
    Max = 2,
    Min = 3,
    Subtract = 4,
};


enum class HeatmapMode : UINT {
    Grayscale = 0,
    RedGreen = 1,
    BlueRed = 2,
    TurboApprox = 3,
};


enum class PyramidEdgeMode : UINT {
    Clamp = 0,
    Constant = 1,
};

struct ProcessingColorDesc {
    ProcessingColorMatrix srcMatrix = ProcessingColorMatrix::BT709;
    ProcessingColorRange  srcRange  = ProcessingColorRange::Full;
    ProcessingColorMatrix dstMatrix = ProcessingColorMatrix::BT709;
    ProcessingColorRange  dstRange  = ProcessingColorRange::Full;
    ProcessingAlphaMode   alphaMode = ProcessingAlphaMode::Ignore;
};

struct FormatConvertDesc {
    DXGI_FORMAT srcFormat = DXGI_FORMAT_UNKNOWN;
    DXGI_FORMAT dstFormat = DXGI_FORMAT_UNKNOWN;
    ProcessingColorDesc color = {};
    ProcessingRect srcRect = {};
    ProcessingRect dstRect = {};
};

struct ResizeDesc {
    ProcessingFilter filter = ProcessingFilter::Linear;
    ProcessingRect srcRect = {};
    ProcessingRect dstRect = {};
};

struct FusedConvertResizeDesc {
    DXGI_FORMAT srcFormat = DXGI_FORMAT_UNKNOWN;
    DXGI_FORMAT dstFormat = DXGI_FORMAT_UNKNOWN;
    ProcessingColorDesc color = {};
    ProcessingFilter filter = ProcessingFilter::Linear;
    ProcessingRect srcRect = {};
    ProcessingRect dstRect = {};
};

struct RemapDesc {
    DXGI_FORMAT srcFormat = DXGI_FORMAT_UNKNOWN;
    DXGI_FORMAT dstFormat = DXGI_FORMAT_UNKNOWN;
    DXGI_FORMAT mapFormat = DXGI_FORMAT_R32G32_FLOAT;
    ProcessingFilter filter = ProcessingFilter::Linear;
    ProcessingRect dstRect = {};
    RemapCoordinateMode coordinateMode = RemapCoordinateMode::AbsolutePixels;
    RemapBorderMode borderMode = RemapBorderMode::Clamp;
    float borderColor[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
};

struct CompositeDesc {
    DXGI_FORMAT baseFormat = DXGI_FORMAT_UNKNOWN;
    DXGI_FORMAT overlayFormat = DXGI_FORMAT_UNKNOWN;
    DXGI_FORMAT dstFormat = DXGI_FORMAT_UNKNOWN;
    ProcessingRect baseRect = {};
    ProcessingRect overlayRect = {};
    ProcessingRect dstRect = {};
    CompositeBlendMode blendMode = CompositeBlendMode::AlphaBlend;
    float opacity = 1.0f;
};

struct BlurDesc {
    BlurMode mode = BlurMode::Gaussian;
    ProcessingRect srcRect = {};
    ProcessingRect dstRect = {};
    UINT radius = 5;
    float sigma = 2.0f;
    BlurEdgeMode edgeMode = BlurEdgeMode::Clamp;
    float borderColor[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    DXGI_FORMAT srcFormat = DXGI_FORMAT_UNKNOWN;
    DXGI_FORMAT dstFormat = DXGI_FORMAT_UNKNOWN;
};

struct RegionEffectDesc {
    DXGI_FORMAT srcFormat = DXGI_FORMAT_UNKNOWN;
    DXGI_FORMAT dstFormat = DXGI_FORMAT_UNKNOWN;
    ProcessingRect srcRect = {};
    ProcessingRect dstRect = {};

    RegionShape shape = RegionShape::Circle;
    RegionSelection selection = RegionSelection::Outside;
    RegionEffectMode effect = RegionEffectMode::Darken;

    // Circle parameters are in destination texture pixel coordinates.
    float centerX = 0.0f;
    float centerY = 0.0f;
    float radius = 0.0f;

    // Rect parameters are in destination texture pixel coordinates.
    float rectX = 0.0f;
    float rectY = 0.0f;
    float rectWidth = 0.0f;
    float rectHeight = 0.0f;

    // Soft transition width in pixels. 0 gives a hard edge.
    float edgeSoftness = 0.0f;

    // Darken/Vignette: RGB is multiplied by lerp(1, darkenFactor, mask).
    float darkenFactor = 0.5f;

    // Tint: RGB is lerped toward tintColor.rgb by tintStrength * mask.
    float tintColor[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
    float tintStrength = 0.25f;

    // Grayscale: RGB is lerped toward luma by grayscaleStrength * mask.
    float grayscaleStrength = 1.0f;

    // Highlight: RGB is boosted by highlightColor.rgb * highlightStrength * mask.
    float highlightColor[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
    float highlightStrength = 0.25f;

    // AlphaFade: alpha is multiplied by lerp(1, alphaFactor, mask).
    float alphaFactor = 0.0f;

    // Vignette: mask is additionally scaled by vignetteStrength.
    float vignetteStrength = 1.0f;
};

struct RegionBlurDesc {
    DXGI_FORMAT srcFormat = DXGI_FORMAT_UNKNOWN;
    DXGI_FORMAT dstFormat = DXGI_FORMAT_UNKNOWN;
    ProcessingRect srcRect = {};
    ProcessingRect dstRect = {};

    RegionShape shape = RegionShape::Circle;
    RegionSelection selection = RegionSelection::Outside;

    // Circle parameters are in destination texture pixel coordinates.
    float centerX = 0.0f;
    float centerY = 0.0f;
    float radius = 0.0f;

    // Rect parameters are in destination texture pixel coordinates.
    float rectX = 0.0f;
    float rectY = 0.0f;
    float rectWidth = 0.0f;
    float rectHeight = 0.0f;

    // Soft transition width in pixels. 0 gives a hard edge.
    float edgeSoftness = 0.0f;

    // Final blend amount between original and blurred image inside the selected region.
    float blurStrength = 1.0f;

    BlurMode blurMode = BlurMode::Gaussian;
    UINT blurRadius = 5;
    float blurSigma = 2.0f;
    BlurEdgeMode blurEdgeMode = BlurEdgeMode::Clamp;
    float blurBorderColor[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
};



enum class ChromaKeyOutputMode : UINT {
    KeyedColor = 0, // Straight RGB and source alpha times foreground coverage.
    Matte = 1,      // Foreground coverage in every channel, independent of source alpha.
    BinaryMatte = 2, // Hard foreground mask computed with binary.method.
};

enum class BinaryKeyMethod : UINT { HueDominance, ChannelDifference, FilteredChroma, Polyhedron, LocalUnmix };

struct BinaryKeySettings {
    BinaryKeyMethod method = BinaryKeyMethod::HueDominance;
    float hueDegrees = 20.f;
    float minExcess = 40.f / 255.f;
    float screenFraction = 0.50f;
    float balance = 0.50f;
    float similarity = 0.09f;
    float neighborWeight = 1.f;
    float rgbRadius = 64.f / 255.f;
    float protection = 0.50f;
    float minBackgroundWeight = 0.90f;
    float maxResidual = 32.f / 255.f;
    // Three foreground RGB exemplars in the same signal space as keyColor.
    float foreground[3][3] = {{0,0,0}, {0.5f,0.5f,0.5f}, {1,1,1}};
};

struct ChromaKeyDesc {
    ProcessingRect srcRect = {};
    ProcessingRect dstRect = {};
    DXGI_FORMAT srcFormat = DXGI_FORMAT_UNKNOWN;
    DXGI_FORMAT dstFormat = DXGI_FORMAT_UNKNOWN;
    float keyColor[3] = { 0.0f, 1.0f, 0.0f }; // Nonlinear normalized RGB signal.
    float tolerance = 0.10f; // Cb/Cr radius for KeyedColor and Matte.
    float softness = 0.10f; // Transition width for KeyedColor and Matte.
    ChromaKeyOutputMode outputMode = ChromaKeyOutputMode::KeyedColor;
    BinaryKeySettings binary{};
};

struct ColorAdjustDesc {
    DXGI_FORMAT srcFormat = DXGI_FORMAT_UNKNOWN;
    DXGI_FORMAT dstFormat = DXGI_FORMAT_UNKNOWN;
    ProcessingRect srcRect = {};
    ProcessingRect dstRect = {};

    // RGB is adjusted in normalized [0, 1] space.
    // brightness is additive, contrast/saturation are multipliers, gamma must be > 0.
    float brightness = 0.0f;
    float contrast = 1.0f;
    float gamma = 1.0f;
    float saturation = 1.0f;
    bool preserveAlpha = true;
};

struct KernelFilterDesc {
    DXGI_FORMAT srcFormat = DXGI_FORMAT_UNKNOWN;
    DXGI_FORMAT dstFormat = DXGI_FORMAT_UNKNOWN;
    ProcessingRect srcRect = {};
    ProcessingRect dstRect = {};

    KernelFilterMode mode = KernelFilterMode::Sharpen;
    KernelEdgeMode edgeMode = KernelEdgeMode::Clamp;

    // Used only when mode == Custom3x3. Row-major 3x3 kernel.
    float kernel[9] = {
        0.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f,
        0.0f, 0.0f, 0.0f,
    };

    float scale = 1.0f;
    float bias = 0.0f;
    bool preserveAlpha = true;
    float borderColor[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
};


struct MaskApplyDesc {
    DXGI_FORMAT srcFormat = DXGI_FORMAT_UNKNOWN;
    DXGI_FORMAT maskFormat = DXGI_FORMAT_UNKNOWN;
    DXGI_FORMAT dstFormat = DXGI_FORMAT_UNKNOWN;
    ProcessingRect srcRect = {};
    ProcessingRect maskRect = {};
    ProcessingRect dstRect = {};

    MaskApplyMode mode = MaskApplyMode::ApplyAlpha;
    MaskChannel channel = MaskChannel::Alpha;
    bool invert = false;

    // Final strength of the mask operation. 0 keeps src, 1 applies the full operation.
    float strength = 1.0f;
};

struct MaskBlendDesc {
    DXGI_FORMAT baseFormat = DXGI_FORMAT_UNKNOWN;
    DXGI_FORMAT overlayFormat = DXGI_FORMAT_UNKNOWN;
    DXGI_FORMAT maskFormat = DXGI_FORMAT_UNKNOWN;
    DXGI_FORMAT dstFormat = DXGI_FORMAT_UNKNOWN;
    ProcessingRect baseRect = {};
    ProcessingRect overlayRect = {};
    ProcessingRect maskRect = {};
    ProcessingRect dstRect = {};

    MaskChannel channel = MaskChannel::Alpha;
    bool invert = false;

    // Multiplies the mask value before blend. 0 keeps base, 1 uses mask as-is.
    float opacity = 1.0f;
};

struct MaskCombineDesc {
    DXGI_FORMAT maskAFormat = DXGI_FORMAT_UNKNOWN;
    DXGI_FORMAT maskBFormat = DXGI_FORMAT_UNKNOWN;
    DXGI_FORMAT dstFormat = DXGI_FORMAT_UNKNOWN;
    ProcessingRect maskARect = {};
    ProcessingRect maskBRect = {};
    ProcessingRect dstRect = {};

    MaskCombineMode mode = MaskCombineMode::Max;
    MaskChannel channelA = MaskChannel::Alpha;
    MaskChannel channelB = MaskChannel::Alpha;
    bool invertA = false;
    bool invertB = false;

    // Output mask value is saturate(combined * scale + bias).
    float scale = 1.0f;
    float bias = 0.0f;
};

struct MaskInvertDesc {
    DXGI_FORMAT maskFormat = DXGI_FORMAT_UNKNOWN;
    DXGI_FORMAT dstFormat = DXGI_FORMAT_UNKNOWN;
    ProcessingRect maskRect = {};
    ProcessingRect dstRect = {};

    MaskChannel channel = MaskChannel::Alpha;
};


struct ThresholdDesc {
    DXGI_FORMAT srcFormat = DXGI_FORMAT_UNKNOWN;
    DXGI_FORMAT dstFormat = DXGI_FORMAT_UNKNOWN;
    ProcessingRect srcRect = {};
    ProcessingRect dstRect = {};

    MaskChannel channel = MaskChannel::Luma;
    float threshold = 0.5f;
    bool invert = false;

    float foregroundColor[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
    float backgroundColor[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
};

struct RangeThresholdDesc {
    DXGI_FORMAT srcFormat = DXGI_FORMAT_UNKNOWN;
    DXGI_FORMAT dstFormat = DXGI_FORMAT_UNKNOWN;
    ProcessingRect srcRect = {};
    ProcessingRect dstRect = {};

    MaskChannel channel = MaskChannel::Luma;
    float minValue = 0.25f;
    float maxValue = 0.75f;
    bool invert = false;

    float foregroundColor[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
    float backgroundColor[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
};

struct ConfidenceHeatmapDesc {
    DXGI_FORMAT srcFormat = DXGI_FORMAT_UNKNOWN;
    DXGI_FORMAT dstFormat = DXGI_FORMAT_UNKNOWN;
    ProcessingRect srcRect = {};
    ProcessingRect dstRect = {};

    MaskChannel channel = MaskChannel::Red;
    HeatmapMode mode = HeatmapMode::TurboApprox;
    float minValue = 0.0f;
    float maxValue = 1.0f;
    float opacity = 1.0f;
};

struct ClassColorMapDesc {
    DXGI_FORMAT srcFormat = DXGI_FORMAT_UNKNOWN;
    DXGI_FORMAT dstFormat = DXGI_FORMAT_UNKNOWN;
    ProcessingRect srcRect = {};
    ProcessingRect dstRect = {};

    MaskChannel channel = MaskChannel::Red;

    // HLSL reads normalized UNORM values. classScale=255 recovers 0..255 class ids from R8-style data.
    float classScale = 255.0f;
    UINT classCount = 16;
    float opacity = 1.0f;
};

struct MaskOverlayDesc {
    DXGI_FORMAT maskFormat = DXGI_FORMAT_UNKNOWN;
    DXGI_FORMAT dstFormat = DXGI_FORMAT_UNKNOWN;
    ProcessingRect maskRect = {};
    ProcessingRect dstRect = {};

    MaskChannel channel = MaskChannel::Alpha;
    bool invert = false;
    float opacity = 1.0f;
    float overlayColor[4] = { 1.0f, 0.0f, 0.0f, 1.0f };
};



struct PyramidDownsampleDesc {
    DXGI_FORMAT srcFormat = DXGI_FORMAT_UNKNOWN;
    DXGI_FORMAT dstFormat = DXGI_FORMAT_UNKNOWN;
    ProcessingRect srcRect = {};
    ProcessingRect dstRect = {};

    // Used only when the 2x2 source footprint crosses srcRect boundaries.
    PyramidEdgeMode edgeMode = PyramidEdgeMode::Clamp;
    float borderColor[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
};

struct PyramidUpsampleDesc {
    DXGI_FORMAT srcFormat = DXGI_FORMAT_UNKNOWN;
    DXGI_FORMAT dstFormat = DXGI_FORMAT_UNKNOWN;
    ProcessingRect srcRect = {};
    ProcessingRect dstRect = {};

    ProcessingFilter filter = ProcessingFilter::Linear;
    PyramidEdgeMode edgeMode = PyramidEdgeMode::Clamp;
    float borderColor[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
};



struct PyramidBlurDesc {
    DXGI_FORMAT srcFormat = DXGI_FORMAT_UNKNOWN;
    DXGI_FORMAT dstFormat = DXGI_FORMAT_UNKNOWN;
    ProcessingRect srcRect = {};
    ProcessingRect dstRect = {};

    // Number of 2x downsample steps before blurring. src/dst rect sizes must be divisible by 2^levels.
    UINT levels = 1;

    BlurMode blurMode = BlurMode::Gaussian;
    UINT blurRadius = 5;
    float blurSigma = 2.0f;
    BlurEdgeMode blurEdgeMode = BlurEdgeMode::Clamp;
    float blurBorderColor[4] = { 0.0f, 0.0f, 0.0f, 0.0f };

    ProcessingFilter upsampleFilter = ProcessingFilter::Linear;
    PyramidEdgeMode pyramidEdgeMode = PyramidEdgeMode::Clamp;
    float pyramidBorderColor[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
};

struct PyramidRegionBlurDesc {
    DXGI_FORMAT srcFormat = DXGI_FORMAT_UNKNOWN;
    DXGI_FORMAT dstFormat = DXGI_FORMAT_UNKNOWN;
    ProcessingRect srcRect = {};
    ProcessingRect dstRect = {};

    RegionShape shape = RegionShape::Circle;
    RegionSelection selection = RegionSelection::Outside;

    // Circle parameters are in destination texture pixel coordinates.
    float centerX = 0.0f;
    float centerY = 0.0f;
    float radius = 1.0f;

    // Rect parameters are in destination texture pixel coordinates.
    float rectX = 0.0f;
    float rectY = 0.0f;
    float rectWidth = 1.0f;
    float rectHeight = 1.0f;

    // Soft transition width in pixels. 0 gives a hard edge.
    float edgeSoftness = 0.0f;

    // Final blend amount between original and blurred image inside the selected region.
    float blurStrength = 1.0f;

    // Pyramid blur settings. src/dst rect sizes must be divisible by 2^levels.
    UINT levels = 1;
    BlurMode blurMode = BlurMode::Gaussian;
    UINT blurRadius = 5;
    float blurSigma = 2.0f;
    BlurEdgeMode blurEdgeMode = BlurEdgeMode::Clamp;
    float blurBorderColor[4] = { 0.0f, 0.0f, 0.0f, 0.0f };

    ProcessingFilter upsampleFilter = ProcessingFilter::Linear;
    PyramidEdgeMode pyramidEdgeMode = PyramidEdgeMode::Clamp;
    float pyramidBorderColor[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
};

struct D3D11ProcessingCaps {

    bool rgba8Uav = false;
    bool bgra8Uav = false;
    bool rgba16FloatUav = false;

    bool nv12Srv = false;
    bool nv12Uav = false;
    bool p010Srv = false;
    bool p010Uav = false;

    bool r8Uav = false;
    bool rg8Uav = false;
    bool r16Uav = false;
    bool rg16Uav = false;
};

class ProcessingError : public std::runtime_error {
public:
    explicit ProcessingError(const std::string& message) : std::runtime_error(message) {}
};

class UnsupportedFormatError : public ProcessingError {
public:
    explicit UnsupportedFormatError(const std::string& message) : ProcessingError(message) {}
};

class UnsupportedFeatureError : public ProcessingError {
public:
    explicit UnsupportedFeatureError(const std::string& message) : ProcessingError(message) {}
};

class ValidationError : public ProcessingError {
public:
    explicit ValidationError(const std::string& message) : ProcessingError(message) {}
};

bool IsRgbaLikeFormat(DXGI_FORMAT format) noexcept;
bool IsYuv420Format(DXGI_FORMAT format) noexcept;
bool IsSupportedProcessingFormat(DXGI_FORMAT format) noexcept;
bool IsSupportedRgbaOutputFormat(DXGI_FORMAT format) noexcept;
bool IsSupportedRemapMapFormat(DXGI_FORMAT format) noexcept;
bool IsSupportedCompositeFormat(DXGI_FORMAT format) noexcept;

ProcessingRect ResolveRect(const ProcessingRect& rect, UINT fallbackWidth, UINT fallbackHeight);
void ValidateRectInside(const ProcessingRect& rect, UINT width, UINT height, const char* functionName, const char* argumentName);
void ValidateEvenSize(UINT width, UINT height, DXGI_FORMAT format, const char* functionName);
void ValidateYuv420Rect(const ProcessingRect& rect, const char* functionName, const char* argumentName);
void ValidateOpacity(float opacity, const char* functionName);

} // namespace Processing
} // namespace D3D11CoreLib
