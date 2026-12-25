#pragma once

#include <windows.h>
#include <dxgi.h>
#include <memory>
#include "panel.h"

namespace panel {

// One composition target hosts the desktop blur and the UI swap chain.
class WindowBlur
{
public:
    WindowBlur();
    ~WindowBlur();
    bool Init(HWND hwnd, IDXGISwapChain* swapChain);
    void Shutdown();
    void Update(const WindowShape& shape, float radius, float opacity);
private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace panel
