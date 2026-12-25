// ============================================================================
//  backdrop.h — 噪点与悬停高光纹理；桌面模糊由 WindowBlur 提供
// ============================================================================
#pragma once

#include <d3d11.h>
#include "imgui.h"

namespace panel {

class Backdrop
{
public:
    bool Init(ID3D11Device* device);
    void Shutdown();
    ImTextureID Noise();
    ImTextureID HoverLight() const { return (ImTextureID)(intptr_t)hoverLightSRV_; }

private:
    bool CreateNoise();
    bool CreateHoverLight();

    ID3D11Device*        device_ = nullptr;

    // 噪点
    ID3D11ShaderResourceView* noiseSRV_ = nullptr;
    ID3D11ShaderResourceView* hoverLightSRV_ = nullptr;

};

} // namespace panel
