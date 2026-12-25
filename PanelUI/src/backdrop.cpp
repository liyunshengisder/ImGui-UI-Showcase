// ============================================================================
//  backdrop.cpp - Noise and hover-light textures. Desktop blur uses WindowBlur.
// ============================================================================
#include "backdrop.h"

#include <cmath>
#include <vector>
#include <wrl/client.h>

namespace panel {

bool Backdrop::Init(ID3D11Device* device)
{
    device_ = device;
    return CreateHoverLight();
}

bool Backdrop::CreateHoverLight()
{
    constexpr int side = 64;
    ImU32 pixels[side * side];
    for (int y = 0; y < side; ++y)
        for (int x = 0; x < side; ++x)
        {
            const float dx = 2.0f * x / (side - 1) - 1.0f;
            const float dy = 2.0f * y / (side - 1) - 1.0f;
            const float t = fmaxf(0.0f, 1.0f - dx * dx - dy * dy);
            pixels[y * side + x] = IM_COL32(255, 255, 255, (int)(255.0f * t * t * t));
        }
    D3D11_TEXTURE2D_DESC desc = {};
    desc.Width = desc.Height = side;
    desc.ArraySize = desc.MipLevels = desc.SampleDesc.Count = 1;
    desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    desc.Usage = D3D11_USAGE_IMMUTABLE;
    desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
    D3D11_SUBRESOURCE_DATA data = { pixels, side * sizeof(ImU32), 0 };
    ID3D11Texture2D* tex = nullptr;
    if (FAILED(device_->CreateTexture2D(&desc, &data, &tex))) return false;
    const HRESULT hr = device_->CreateShaderResourceView(tex, nullptr, &hoverLightSRV_);
    tex->Release();
    return SUCCEEDED(hr);
}

bool Backdrop::CreateNoise()
{
    // ImGui 的采样器是 CLAMP，纹理不能被平铺，所以直接生成一张
    // 够大的白噪声，整块贴在面板上（0..1 UV）
    const int N = 512;
    std::vector<unsigned char> data(N * N * 4);
    for (int y = 0; y < N; ++y)
    {
        for (int x = 0; x < N; ++x)
        {
            unsigned int h = (unsigned int)(x * 374761393u + y * 668265263u);
            h = (h ^ (h >> 13)) * 1274126177u;
            h ^= h >> 16;
            unsigned char v = (unsigned char)(88 + (h & 0x4F));   // 88..175 的细颗粒
            int i = (y * N + x) * 4;
            data[i + 0] = v;
            data[i + 1] = v;
            data[i + 2] = v;
            data[i + 3] = 255;
        }
    }

    D3D11_TEXTURE2D_DESC desc = {};
    desc.Width  = N;
    desc.Height = N;
    desc.MipLevels = 1;
    desc.ArraySize = 1;
    desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    desc.SampleDesc.Count = 1;
    desc.Usage = D3D11_USAGE_IMMUTABLE;
    desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;

    D3D11_SUBRESOURCE_DATA init = {};
    init.pSysMem = data.data();
    init.SysMemPitch = N * 4;

    Microsoft::WRL::ComPtr<ID3D11Texture2D> texture;
    return SUCCEEDED(device_->CreateTexture2D(&desc, &init, &texture)) &&
           SUCCEEDED(device_->CreateShaderResourceView(texture.Get(), nullptr, &noiseSRV_));
}

ImTextureID Backdrop::Noise()
{
    if (!noiseSRV_ && !CreateNoise()) return 0;
    return (ImTextureID)(intptr_t)noiseSRV_;
}

void Backdrop::Shutdown()
{
    auto rel = [](auto*& p) { if (p) { p->Release(); p = nullptr; } };
    rel(noiseSRV_);
    rel(hoverLightSRV_);
    device_ = nullptr;
}

} // namespace panel
