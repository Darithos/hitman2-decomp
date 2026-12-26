// Differential test: FUN_00429950 (0x00429950, __thiscall(out), RET 4) against the original: `*out = [this+0x31] ; return [this+0x35]`. `out` points into a
// separate block, or INTO this (offsets 0x2F..0x3B, so the store overlaps the +0x35 field on part of the cases: the load-after-store order is compared), or at
// this+0x35 exactly. EAX compared in full; both blocks compared after the call.
#include "lab.h"
#include "../../src/engine/FUN_00429950.cpp"

LAB_TEST(0x00429950, 15, FUN_00429950) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t*);
    const Fn original = (Fn)0x00429950;
    alignas(16) uint8_t self[0x40], buf[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(buf, sizeof buf);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, buf, sizeof buf);
        uint32_t* out;
        switch (i % 4) {
            case 0: out = (uint32_t*)(buf + (c.rng.u32() % 12)); break;
            case 1: out = (uint32_t*)(self + 0x2F + (c.rng.u32() % 13)); break;   // overlaps +0x31 / +0x35 on most offsets
            case 2: out = (uint32_t*)(self + 0x35); break;                      // exactly the returned field
            default: out = (uint32_t*)(buf + 4); break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, out); }, [&] { return h2::impl::FUN_00429950(self, nullptr, out); });
    }
}
