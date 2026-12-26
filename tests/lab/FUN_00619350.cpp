// Differential test: FUN_00619350 (0x00619350): `[this] = 0x00663F9C ; h = [this+5] ; if (h) return [0x0063B004](h)` (ADVAPI32!RegCloseKey through its IAT slot, __stdcall, one argument).
//   LIMIT: the lab maps the exe with UNRESOLVED imports, so the real API never runs. The test patches the IAT dword 0x0063B004 (in the lab's private copy of the image) with a __stdcall
//   mock that logs its argument and returns a full random EAX, and restores the slot afterwards. It does NOT check what the real RegCloseKey does.
// The original writes EAX only on the API path, so it is entered through lab::EaxThunk with a random EAX (also passed as `entryEax`) and all 32 bits are compared; the handle at +5
// (an unaligned dword) is driven to 0 about a third of the time.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_00619350.cpp"

namespace {
uint32_t __stdcall MockApi(uint32_t h) {
    lab::rec(0x0063B004u, nullptr, h);
    return lab::ret32();
}
struct IatPatch {
    uintptr_t slot; uint32_t old;
    IatPatch(uintptr_t s, void* fn) : slot(s) {
        DWORD prot;
        VirtualProtect((void*)slot, 4, PAGE_EXECUTE_READWRITE, &prot);
        memcpy(&old, (void*)slot, 4);
        const uint32_t v = (uint32_t)(uintptr_t)fn;
        memcpy((void*)slot, &v, 4);
    }
    ~IatPatch() { memcpy((void*)slot, &old, 4); }
};
} // namespace

LAB_TEST(0x00619350, 21, FUN_00619350) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x00619350);
    const Fn original = th.as<Fn>();
    IatPatch patch(0x0063B004, (void*)&MockApi);
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(3) == 0) lab::put32(self, 5, 0);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00619350(self, k); });
    }
}
