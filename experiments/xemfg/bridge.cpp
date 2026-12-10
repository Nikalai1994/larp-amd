// Wrapper for the MIT-licensed upstream host_unlock module.
// Upstream copyright (c) 2026 Michael Robles. See XeMFG-LICENSE.txt.
// Only the stock network route is used. No Intel shaders or weights shipped.
#include <Windows.h>
#include <memory>
#include <mutex>
#include <exception>
#include "host_unlock.h"

extern "C" __declspec(dllexport) int larp_xemfg_apply(HMODULE fg, HMODULE ll, unsigned count) noexcept {
    static std::mutex mutex;
    static xess_host_unlock::Unlock* applied = nullptr;
    static HMODULE appliedFg = nullptr, appliedLl = nullptr;
    std::lock_guard<std::mutex> lock(mutex);
    if (!fg || !ll || count != 5) return 1;
    if (applied) return appliedFg == fg && appliedLl == ll ? 0 : 2;
    try {
        if (!xess_layout::Pair(fg, ll)) {
            OutputDebugStringA("LARP XeMFG: SDK pair not profiled\n");
            return 3;
        }
        applied = new xess_host_unlock::Unlock(fg, ll, static_cast<uint8_t>(count), true);
        appliedFg = fg;
        appliedLl = ll;
        return 0;
    } catch (const std::exception& e) {
        OutputDebugStringA(e.what());
        return 4;
    } catch (...) {
        return 5;
    }
}
