// Differential test: FUN_0040e4f0 (0x0040E4F0, __thiscall, one stack argument, RET 4, entryEax on the null path). this+4 holds an enumerator with a mock vtable (slot 18 fills the 12-byte buffer,
// slot 21 logs a buffer checksum and returns an entry block or null); this's own vtable slot 70 (one arg) returns zero / non-zero scripted values; each entry block's dword 0 points at a
// member object whose vtable slot 21 (one arg, not a buffer) is logged. this+4 is null in a quarter of the cases. The original is entered through lab::EaxThunk; full EAX compared.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_0040e4f0.cpp"

namespace {
uint32_t __fastcall T4F0_En18(void* self, void*, void* buf) {
    lab::rec(18, self);
    for (int k = 0; k < 3; ++k) lab::put32(buf, 4 * k, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall T4F0_En21(void* self, void*, void* buf) {
    uint32_t h = 0;
    for (int k = 0; k < 3; ++k) h = (h * 31u) ^ lab::get32(buf, 4 * k);
    lab::rec(21, self, h);
    return (uint32_t)(uintptr_t)lab::retPtr();
}
uint32_t __fastcall T4F0_My21(void* self, void*, uint32_t r) {
    lab::rec(0x1021, self, r);
    return lab::ret32();
}
uint32_t __fastcall T4F0_Self70(void* self, void*, uint32_t a) {
    lab::rec(70, self, a);
    const uint32_t r = lab::ret32();
    return (r % 3 == 0) ? 0u : r;
}
} // namespace

LAB_TEST(0x0040E4F0, 99, FUN_0040e4f0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x0040E4F0);
    const Fn original = th.as<Fn>();
    lab::MockVT vtEn, vtMy, vtSelf;
    vtEn.set(18, (void*)&T4F0_En18);
    vtEn.set(21, (void*)&T4F0_En21);
    vtMy.set(21, (void*)&T4F0_My21);
    vtSelf.set(70, (void*)&T4F0_Self70);
    alignas(16) uint8_t self[0x40], en[0x40], x[3][0x20], my[3][0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(en, sizeof en);
    for (int k = 0; k < 3; ++k) { sc.add(x[k], sizeof x[k]); sc.add(my[k], sizeof my[k]); }
    lab::g_retPtrs = {x[0], x[1], x[2], nullptr, nullptr};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vtSelf.slot);
        lab::fill(c.rng, en, sizeof en);
        lab::putp(en, 0, vtEn.slot);
        for (int k = 0; k < 3; ++k) {
            lab::fill(c.rng, x[k], sizeof x[k]);
            lab::fill(c.rng, my[k], sizeof my[k]);
            lab::putp(my[k], 0, vtMy.slot);
            lab::putp(x[k], 0, my[k]);
        }
        lab::putp(self, 4, c.rng.below(4) == 0 ? nullptr : (void*)en);
        const uint32_t k = c.rng.u32();
        th.set(k);
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_0040e4f0(self, k, a); });
    }
    lab::g_retPtrs.clear();
}
