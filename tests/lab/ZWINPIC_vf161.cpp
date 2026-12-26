// Differential test: ZWINPIC_vf161 (0x004C4B00) against the original code, with all six code fields set to small values (first match wins).
#include "lab.h"
#include "../../src/ui/ZWINPIC_vf161.cpp"

LAB_TEST(0x004C4B00, 137, ZWINPIC_vf161) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x004C4B00;
    lab::MockVT vt;
    vt.set(34, (void*)&lab::MockF32<34>::fn);
    vt.set(35, (void*)&lab::MockVoid<35, void*>::fn);
    vt.set(36, (void*)&lab::MockVoid<36>::fn);
    vt.set(37, (void*)&lab::MockVoid<37, uint32_t>::fn);
    vt.set(38, (void*)&lab::MockVoid<38>::fn);
    alignas(16) uint8_t self[0x90], out[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(out, sizeof out);
    static const unsigned offs[] = {0x72, 0x76, 0x78, 0x7A, 0x7C, 0x82};
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, out, sizeof out);
        lab::putp(self, 0, vt.slot);
        for (unsigned o : offs) { const uint16_t w = (uint16_t)c.rng.below(8); memcpy(self + o, &w, 2); }   // small codes: matches and duplicates are common
        const uint32_t code = (c.rng.below(5) == 0) ? c.rng.u32() : (c.rng.u32() & 0xFFFF0000u) | c.rng.below(9);   // only the low word is compared
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, code, out); }, [&] { return (uint32_t)h2::impl::ZWINPIC_vf161(self, nullptr, code, out); });
    }
}
