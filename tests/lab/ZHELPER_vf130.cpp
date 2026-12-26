// Differential test: ZHELPER_vf130 (0x00441BF0) against the original code, including a source that overlaps the destination dwords; the helper at 0x00404C80 runs as original code in both versions.
// EAX: the original is called through an EaxThunk with a known entry EAX (returned unchanged when the flag bit is clear); with the bit set it returns src[2] (a plain-RET helper leaves EAX alone).
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/ZHELPER_vf130.cpp"

LAB_TEST(0x00441BF0, 66, ZHELPER_vf130) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, const void*, uint32_t);
    lab::EaxThunk th(0x00441BF0);
    const Fn original = th.as<Fn>();
    lab::MockVT vt;
    vt.set(30, (void*)&lab::MockVoid<30, uint32_t, uint32_t>::fn);
    alignas(16) uint8_t buf[0x100], owner[0x40];
    lab::Scene sc;
    sc.add(buf, sizeof buf);
    sc.add(owner, sizeof owner);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, buf, sizeof buf);
        lab::fill(c.rng, owner, sizeof owner);
        uint8_t* self = buf;
        uint8_t* src = buf + 0x80;                                  // a separate source ...
        const uint32_t m = c.rng.below(6);
        if (m == 0) src = buf + 0x18;                               // ... or one overlapping the destination dwords (the copy is interleaved)
        else if (m == 1) src = buf + 0x1C;
        else if (m == 2) src = buf + 0x20;
        lab::putp(self, 0, vt.slot);
        lab::putp(self, 0x8, owner);
        if (c.rng.below(3) != 0) self[0x18] |= 2;                   // usually take the main path
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a4 = c.rng.u32();
        const uint32_t k = c.rng.u32();                             // the caller's EAX at entry
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, src, a4); }, [&] { return h2::impl::ZHELPER_vf130(self, k, a1, a2, src, a4); });
    }
}
