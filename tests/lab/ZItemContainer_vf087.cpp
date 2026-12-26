// Differential test: ZItemContainer_vf087 (0x004792F0) against the original code. The direct call 0x004747D0 is mocked (callmock.h); the
// virtual slot 192 (+0x300) is a vtable mock on the object itself. EAX is the result of 0x004747D0.
#include "lab.h"
#include "callmock.h"
#include "../../src/items/ZItemContainer_vf087.cpp"

LAB_TEST(0x004792F0, 46, ZItemContainer_vf087) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004792F0;
    lab::MockVT vt;
    vt.set(192, (void*)&lab::MockU32<192, uint32_t>::fn);                        // this.vf192(arg): 1 stack arg, result ignored by the caller
    lab::CallMocks cm;
    cm.mock(0x004747D0, (void*)&lab::MockU32<0x004747D0, uint32_t, uint32_t>::fn);   // thiscall, 2 stack args
    cm.sites({0x00479313});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xA0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint16_t word = lab::get32(self, 0x86) & 0xFFFF;                    // the word at this+0x86
        uint32_t id = c.rng.u32();
        switch (c.rng.below(5)) {
            case 0: id = (id & 0xFFFF0000u) | word; break;                         // equal low word, random high word
            case 1: id = (uint32_t)word; break;                                    // equal, zero-extended
            case 2: id = (id & 0xFFFF0000u) | (uint16_t)(word + 1); break;         // off by one
            case 3: id = ((uint32_t)(uint16_t)(word ^ 0x8000) << 16) | word; break; // only the high word differs: still equal
            default: break;                                                        // random
        }
        const uint32_t arg = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, id, arg); },
                  [&] { return h2::impl::ZItemContainer_vf087(self, nullptr, id, arg); });
    }
}
