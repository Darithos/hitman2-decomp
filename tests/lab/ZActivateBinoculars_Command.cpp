// Differential test: ZActivateBinoculars_Command (0x004AE9E0) against the original code. __thiscall(this, a1, a2), RET 8. The receiver a2 is a mock object whose vtable slot 34
// (RET 8: 0x006872B0, &a1) is a mock that logs the receiver, the first argument and the dword BEHIND the second (the argument is a pointer to the caller's own stack slot, so it is
// compared by value, not by address). The command id is driven equal / unequal to this->0x72 (the upper half of a1 is random: only the low word is compared), a2 is null in some cases.
// EAX = 0 is compared in full.
#include "lab.h"
#include "../../src/game/ZActivateBinoculars_Command.cpp"

namespace {
uint32_t __fastcall M34(void* self, void*, uint32_t a, const uint32_t* p) {
    lab::rec(34, self, a, *p);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004AE9E0, 42, ZActivateBinoculars_Command) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x004AE9E0;
    lab::MockVT vt;
    vt.set(34, (void*)&M34);
    alignas(16) uint8_t self[0x90], recv[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(recv, sizeof recv);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, recv, sizeof recv);
        lab::putp(recv, 0, vt.slot);
        uint32_t a1 = c.rng.u32();
        switch (c.rng.below(4)) {
            case 0: lab::put32(self, 0x70, (lab::get32(self, 0x70) & 0xFFFFu) | ((a1 & 0xFFFFu) << 16)); break;           // word at +0x72 = low word of a1
            case 1: lab::put32(self, 0x70, (lab::get32(self, 0x70) & 0xFFFFu) | (((a1 & 0xFFFFu) ^ 0x8000u) << 16)); break;
            case 2: lab::put32(self, 0x70, (lab::get32(self, 0x70) & 0xFFFFu) | (((a1 + 1u) & 0xFFFFu) << 16)); break;     // off by one
            default: break;                                                                                                   // random
        }
        void* a2 = (c.rng.below(4) == 0) ? nullptr : (void*)recv;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::ZActivateBinoculars_Command(self, nullptr, a1, a2); });
    }
}
