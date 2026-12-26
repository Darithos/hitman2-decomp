// Differential test: ZHM2MovementFall_TerminateControl (0x0052BC80, plain RET) against the original code. EAX is a full 0 / 1 (`xor eax,eax ; setz al`): compared in all 32 bits, with the
// byte at +0x828 driven zero / non-zero. The entry EAX is garbage (the original overwrites it).
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/ZHM2MovementFall_TerminateControl.cpp"

LAB_TEST(0x0052BC80, 14, ZHM2MovementFall_TerminateControl) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x0052BC80);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x840];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(2) == 0) self[0x828] = 0;
        th.set(c.rng.u32());
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZHM2MovementFall_TerminateControl(self, nullptr); });
    }
}
