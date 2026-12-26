// Differential test: FUN_005eb2a0 (0x005EB2A0) against the original code (__thiscall, no argument, plain RET): for i in 0 .. count-1 call this.vf136(i), count = this->0x4B70 re-read after every call;
// EAX = the last count read. Slot 136 (`call [vt+0x220]`, RET 4 in the real class: 0x005EC3F0) is a mock that logs ECX and i and sometimes REWRITES the count (to 0, a negative value, or a small
// positive one), so the re-read, the signed compare and the exit paths (count 0, count <= 0, loop end) are all driven. The initial count is 0, negative, or 1..8. Full EAX compared.
#include "lab.h"
#include "../../src/engine/FUN_005eb2a0.cpp"

namespace {
uint32_t __fastcall M136(void* self, void*, uint32_t i) {
    lab::rec(136, self, i);
    const uint32_t r = lab::ret32();
    switch (r % 5) {
        case 0: lab::put32(self, 0x4B70, 0u); break;
        case 1: lab::put32(self, 0x4B70, (uint32_t)(-(int)(lab::ret32() % 5) - 1)); break;
        case 2: lab::put32(self, 0x4B70, lab::ret32() % 9); break;
        default: break;                                         // count unchanged
    }
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005EB2A0, 45, FUN_005eb2a0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005EB2A0;
    lab::MockVT vt;
    vt.set(136, (void*)&M136);
    alignas(16) static uint8_t self[0x4C00];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        switch (c.rng.below(6)) {
            case 0: lab::put32(self, 0x4B70, 0u); break;
            case 1: lab::put32(self, 0x4B70, (uint32_t)(-(int)(c.rng.below(5)) - 1)); break;
            case 2: lab::put32(self, 0x4B70, 0x80000000u); break;
            default: lab::put32(self, 0x4B70, 1u + c.rng.below(8)); break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005eb2a0(self, nullptr); });
    }
}
