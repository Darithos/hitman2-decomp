// Differential test: FUN_0041af70 (0x0041AF70, __thiscall, one unused stack arg, RET 4, entryEax on the null path). The enumerator at this+0x20 has a mock vtable: slot 18 fills the 0x40-byte
// buffer with scripted bytes, slot 21 logs a checksum of the whole buffer and returns an entry block (whose [+0xC] points at 50 flag dwords, each zero or not) or null. this+0x20 is
// null in a quarter of the cases. The original is entered through lab::EaxThunk; full EAX compared.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_0041af70.cpp"

namespace {
uint32_t __fastcall M18(void* self, void*, void* buf) {
    lab::rec(18, self);
    for (int k = 0; k < 16; ++k) lab::put32(buf, 4 * k, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M21(void* self, void*, void* buf) {
    uint32_t h = 0;
    for (int k = 0; k < 16; ++k) h = (h * 31u) ^ lab::get32(buf, 4 * k);
    lab::rec(21, self, h);
    return (uint32_t)(uintptr_t)lab::retPtr();
}
} // namespace

LAB_TEST(0x0041AF70, 96, FUN_0041af70) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x0041AF70);
    const Fn original = th.as<Fn>();
    lab::MockVT vt;
    vt.set(18, (void*)&M18);
    vt.set(21, (void*)&M21);
    alignas(16) uint8_t self[0x40], en[0x40], x[3][0x20], fl[3][0xE0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(en, sizeof en);
    for (int k = 0; k < 3; ++k) { sc.add(x[k], sizeof x[k]); sc.add(fl[k], sizeof fl[k]); }
    lab::g_retPtrs = {x[0], x[1], x[2], nullptr, nullptr};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, en, sizeof en);
        lab::putp(en, 0, vt.slot);
        for (int k = 0; k < 3; ++k) {
            lab::fill(c.rng, x[k], sizeof x[k]);
            lab::fill(c.rng, fl[k], sizeof fl[k]);
            for (int j = 0; j < 50; ++j) if (c.rng.below(2)) lab::put32(fl[k], 4 * j, 0);
            lab::putp(x[k], 0xC, fl[k]);
        }
        lab::putp(self, 0x20, c.rng.below(4) == 0 ? nullptr : (void*)en);
        const uint32_t k = c.rng.u32();
        th.set(k);
        const uint32_t u = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, u); }, [&] { return h2::impl::FUN_0041af70(self, k, u); });
    }
    lab::g_retPtrs.clear();
}
