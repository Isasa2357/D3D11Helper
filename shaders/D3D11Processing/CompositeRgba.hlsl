#include "ProcessingCommon.hlsli"
Texture2D<float4> Base : register(t0);
Texture2D<float4> Overlay : register(t1);
RWTexture2D<float4> Dst : register(u0);
float4 Blend(float4 baseColor, float4 overlayColor)
{
    float opacity = saturate(Opacity);

    if (BlendMode == COMPOSITE_COPY) {
        float4 copied = overlayColor;
        copied.a *= opacity;
        return copied;
    }

    if (BlendMode == COMPOSITE_ADD) {
        float3 rgb = baseColor.rgb + overlayColor.rgb * (overlayColor.a * opacity);
        float a = max(baseColor.a, overlayColor.a * opacity);
        return float4(rgb, a);
    }

    float alpha = saturate(overlayColor.a * opacity);

    if (BlendMode == COMPOSITE_PREMULTIPLIED_ALPHA) {
        float3 rgb = overlayColor.rgb * opacity + baseColor.rgb * (1.0f - alpha);
        float a = alpha + baseColor.a * (1.0f - alpha);
        return float4(rgb, a);
    }

    float3 rgbStraight = overlayColor.rgb * alpha + baseColor.rgb * (1.0f - alpha);
    float aStraight = alpha + baseColor.a * (1.0f - alpha);
    return float4(rgbStraight, aStraight);
}

[numthreads(THREAD_GROUP_X, THREAD_GROUP_Y, 1)]
void main(uint3 tid : SV_DispatchThreadID)
{
    uint2 p = tid.xy;
    if (!InRect(p, DstWidth, DstHeight)) return;
    uint2 bp = OffsetPosition(BaseX, BaseY, p);
    uint2 op = OffsetPosition(OverlayX, OverlayY, p);
    uint2 dp = OffsetPosition(DstX, DstY, p);
    float4 b = ToLogicalRgba(Base.Load(LoadCoord(bp)), SrcFormat);
    float4 o = ToLogicalRgba(Overlay.Load(LoadCoord(op)), MapFormat);
    Dst[dp] = FromLogicalRgba(saturate(Blend(b, o)), DstFormat);
}
