// Differential test: FUN_0040e980 (0x0040E980, __thiscall, one stack argument, RET 4). this+4 holds an enumerator with a mock vtable (slot 18 fills the 12-byte buffer, slot 21 logs a buffer
// checksum and returns an entry block or null); each entry block's dword 0 points at a member whose vtable slot 5 (one arg) returns a random EAX (only AL decides). The argument is 0 in a
// fifth of the cases, this+4 is null in a quarter of them. Full EAX compared.
#include "lab.h"
#include "../../src/engine/FUN_0040e980.cpp"

namespace {
uint32_t __fastcall T980_En18(void* self, void*, void* buf) {
    lab::rec(18, self);
    for (int k = 0; k < 3; ++k) lab::put32(buf, 4 * k, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall T980_En21(void* self, void*, void* buf) {
    uint32_t h = 0;
    for (int k = 0; k < 3; ++k) h = (h * 31u) ^ lab::get32(buf, 4 * k);
    lab::rec(21, self, h);
    return (uint32_t)(uintptr_t)lab::retPtr();
}
uint32_t __fastcall T980_My5(void* self, void*, uint32_t a) {
    lab::rec(5, self, a);
    const uint32_t r = lab::ret32();
    return (r % 4 == 0) ? (r & 0xFFFFFF00u) : r;     // AL == 0 about a quarter of the time (upper bits random)
}
} // namespace

LAB_TEST(0x0040E980, 103, FUN_0040e980) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0040E980;
    lab::MockVT vtEn, vtMy;
    vtEn.set(18, (void*)&T980_En18);
    vtEn.set(21, (void*)&T980_En21);
    vtMy.set(5, (void*)&T980_My5);
    alignas(16) uint8_t self[0x40], en[0x40], x[3][0x20], my[3][0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(en, sizeof en);
    for (int k = 0; k < 3; ++k) { sc.add(x[k], sizeof x[k]); sc.add(my[k], sizeof my[k]); }
    lab::g_retPtrs = {x[0], x[1], x[2], nullptr, nullptr};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, en, sizeof en);
        lab::putp(en, 0, vtEn.slot);
        for (int k = 0; k < 3; ++k) {
            lab::fill(c.rng, x[k], sizeof x[k]);
            lab::fill(c.rng, my[k], sizeof my[k]);
            lab::putp(my[k], 0, vtMy.slot);
            lab::putp(x[k], 0, my[k]);
        }
        lab::putp(self, 4, c.rng.below(4) == 0 ? nullptr : (void*)en);
        const uint32_t a = c.rng.below(5) == 0 ? 0u : c.rng.u32() | 1u;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_0040e980(self, nullptr, a); });
    }
    lab::g_retPtrs.clear();
}
