// Differential test: FUN_005fa5f0 (0x005FA5F0) against the original code: __thiscall, no stack argument. A flag byte per slot at this+0x4093+index (current index = dword at this+0x4099); virtual slot 18
// (0x48) is called with EAX preloaded (the flag address the first time, the vtable pointer the second time). The slot-18 mock is NAKED: it logs ECX and its ENTRY EAX (so the preload thunks are checked)
// and returns a scripted small index in all of EAX (a callee that returned its entry EAX untouched would make the original read [this + pointer], outside the block: that variant cannot be driven; limit). Some results carry non-zero upper bits (the address wraps back into the block).
// EAX is compared in full: (address & ~0xFF)|1, (index & ~0xFF)|1 or index & ~0xFF.
#include "lab.h"
#include "../../src/engine/FUN_005fa5f0.cpp"

namespace {
uint32_t __cdecl M18H(uint32_t eaxIn, void* self) {
    lab::rec(18, self, eaxIn);
    const uint32_t x = lab::ret32();
    const uint32_t k = (x >> 8) % 0x40u;
    switch (x & 3u) { case 0: return k + 0xFFFFFF00u; case 1: return k + 0xFFFFFE00u; default: return k; }       // wrap-around adds keep the address inside the block, upper bits non-zero
}
__declspec(naked) void M18() { __asm { push ecx
                                       push eax
                                       call M18H
                                       add  esp, 8
                                       ret } }
} // namespace

LAB_TEST(0x005FA5F0, 75, FUN_005fa5f0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005FA5F0;
    lab::MockVT vt;
    vt.set(18, (void*)&M18);
    alignas(16) static uint8_t self[0x4200];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, 0x40);
        for (unsigned k = 0x3E00; k < 0x4130; ++k) self[k] = c.rng.below(2) ? 0 : (uint8_t)c.rng.u32();      // flag bytes: about half zero
        lab::putp(self, 0, vt.slot);
        lab::put32(self, 0x4099, c.rng.below(0x40));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005fa5f0(self, nullptr); });
    }
}
