// Differential test: CGeometryToggle_Command (0x004D4AF0, __thiscall, RET 8: a 16-bit command id and an unused pointer) against the original code. The original is called through
// lab::EaxThunk with a random entry EAX K (also passed as `entryEax`): the dword pushed for the vf33 call is (K & 0xFFFF0000) | (id & 0xFF00) | z, which the slot-33 mock (MockU32, RET 4)
// logs. When the id equals the word at this+0x1CA the state byte at this+0x1CC is flipped and vf33 is called once; EAX = 0 on every path.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/game/CGeometryToggle_Command.cpp"

LAB_TEST(0x004D4AF0, 45, CGeometryToggle_Command) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    lab::EaxThunk th(0x004D4AF0);
    const Fn original = th.as<Fn>();
    lab::MockVT vt;
    vt.set(33, (void*)&lab::MockU32<33, uint32_t>::fn);
    alignas(16) uint8_t self[0x200], other[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(other, sizeof other);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        if (c.rng.below(4) == 0) self[0x1CC] = 0;             // state 0 -> z = 1
        if (c.rng.below(4) == 0) self[0x1CC] = 1;
        uint32_t id = c.rng.u32();
        uint16_t w;
        memcpy(&w, self + 0x1CA, 2);
        const uint32_t pick = c.rng.below(3);
        if (pick != 0) id = (id & 0xFFFF0000u) | w;                                     // equal low word, random high word
        else if (c.rng.below(2) == 0) id = (id & 0xFFFF0000u) | (uint16_t)(w ^ (1u << c.rng.below(16)));   // one bit off
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, id, (void*)other); }, [&] { return h2::impl::CGeometryToggle_Command(self, k, id, (void*)other); });
    }
}
