// Differential test: CLevelControl_SetActorAnger (0x00507B70, `mov eax,[esp+8] ; cmp eax,[ecx+0x24d] ; jle skip ; mov [ecx+0x24d],eax ; ret 8`) against the original code. The signed
// compare is driven with a2 < / == / > the stored value, across the sign boundary (negative values, INT_MIN, INT_MAX); the first stack argument is random and never read. EAX = a2 in full.
#include "lab.h"
#include "../../src/player/CLevelControl_SetActorAnger.cpp"

LAB_TEST(0x00507B70, 21, CLevelControl_SetActorAnger) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, int32_t);
    const Fn original = (Fn)0x00507B70;
    alignas(16) uint8_t self[0x280];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const int32_t cur = static_cast<int32_t>(lab::get32(self, 0x24D));
        int32_t a2 = static_cast<int32_t>(c.rng.u32());
        switch (c.rng.below(7)) {
            case 0: a2 = cur; break;
            case 1: a2 = static_cast<int32_t>(static_cast<uint32_t>(cur) + 1u); break;
            case 2: a2 = static_cast<int32_t>(static_cast<uint32_t>(cur) - 1u); break;
            case 3: lab::put32(self, 0x24D, 0x80000000u); a2 = static_cast<int32_t>(0x80000000u) + static_cast<int32_t>(c.rng.below(2)); break;
            case 4: lab::put32(self, 0x24D, 0x7FFFFFFFu); a2 = 0x7FFFFFFF - static_cast<int32_t>(c.rng.below(2)); break;
            case 5: lab::put32(self, 0x24D, 0u); a2 = static_cast<int32_t>(c.rng.below(3)) - 1; break;
            default: break;
        }
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::CLevelControl_SetActorAnger(self, nullptr, a1, a2); });
    }
}
