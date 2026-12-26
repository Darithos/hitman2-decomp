// Differential test: CSelectListDraw_GetEntryNr (0x0055C480) against the original code. The entry count [this+0x96] and the index are driven to equal, one apart either way, small, and large
// values (the compare is unsigned: 0x80000000 and 0xFFFFFFFF boundaries too). Full EAX compared.
#include "lab.h"
#include "../../src/engine/CSelectListDraw_GetEntryNr.cpp"

LAB_TEST(0x0055C480, 30, CSelectListDraw_GetEntryNr) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0055C480;
    alignas(16) static uint8_t self[0x300];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t count, idx;
        switch (c.rng.below(6)) {
            case 0: count = c.rng.below(6); idx = count; break;                         // idx == count: the `jbe` boundary
            case 1: count = 1 + c.rng.below(6); idx = count - 1; break;                  // last valid
            case 2: count = c.rng.below(6); idx = count + 1; break;
            case 3: count = 0x80000000u; idx = c.rng.coin() ? 0x7FFFFFFFu : 0x80000000u; break;
            case 4: count = 0; idx = c.rng.below(3); break;
            default: count = c.rng.u32(); idx = c.rng.u32(); break;
        }
        lab::put32(self, 0x96, count);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, idx); }, [&] { return h2::impl::CSelectListDraw_GetEntryNr(self, nullptr, idx); });
    }
}
