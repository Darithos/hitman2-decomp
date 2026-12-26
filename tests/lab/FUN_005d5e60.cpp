// Differential test: FUN_005d5e60 (0x005D5E60) against the original code: `mov eax,[ecx+0xc] ; mov ecx,[eax] ; mov al,[ecx+0x18] ; ret` (__thiscall, no argument, plain RET). x = [this+0xc] points at a
// block whose dword 0 points at a second block; EAX = (x & 0xFFFFFF00) | byte [inner+0x18]: the upper 24 bits are the POINTER x, compared in full (a bool/uint8 return would show). The original is
// not entered with a chosen EAX because it writes EAX before it reads it.
#include "lab.h"
#include "../../src/engine/FUN_005d5e60.cpp"

LAB_TEST(0x005D5E60, 9, FUN_005d5e60) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005D5E60;
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t holder[0x20];
    alignas(16) uint8_t inner[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(holder, sizeof holder);
    sc.add(inner, sizeof inner);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, holder, sizeof holder);
        lab::fill(c.rng, inner, sizeof inner);
        uint8_t* x = holder + (c.rng.u32() & 0x10);        // x: an address inside the block
        lab::putp(self, 0xC, x);
        lab::putp(x, 0, inner);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005d5e60(self, nullptr); });
    }
}
