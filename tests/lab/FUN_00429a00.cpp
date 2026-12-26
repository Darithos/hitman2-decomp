// Differential test: FUN_00429a00 (0x00429A00, __thiscall(this, p), RET 4) against the original. this+0x39 (unaligned) -> a table of 16 pointers into an element
// arena (entries may repeat, one may be p itself); p+0x6C = a random key. 0x00429AA0 (thiscall, RET 8: read from its bytes) is mocked: logs ECX and both arguments,
// returns (hi << 16) | lo with hi 0..7 and lo 0..8 (n = hi + lo = 0..15; n == 0 in about 1 case of 8) and random junk never (the count indexes the table).
// EAX compared in full; self, p, the table and the elements are compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00429a00.cpp"

namespace {
uint32_t __fastcall t429a00_M(void* self, void* edx, uint32_t a, uint32_t b) {
    lab::rec(0x00429AA0u, self, a, b);
    (void)edx;
    const uint32_t k = lab::ret32();
    if ((k & 7) == 0) return 0u;
    return (((k >> 4) & 7u) << 16) | ((k >> 8) % 9u);
}
} // namespace

LAB_TEST(0x00429A00, 84, FUN_00429a00) {
    typedef uint32_t(__fastcall * Fn)(void*, void*, void*);
    const Fn original = (Fn)0x00429A00;
    lab::CallMocks cm;
    cm.mock(0x00429AA0, (void*)&t429a00_M);
    cm.sites({0x00429A10});
    if (!cm.ok()) { c.fail("call mock setup"); return; }
    alignas(16) static uint8_t self[0x60], p[0x80], tbl[0x40], elems[16 * 0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(p, sizeof p);
    sc.add(tbl, sizeof tbl);
    sc.add(elems, sizeof elems);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, p, sizeof p);
        lab::fill(c.rng, elems, sizeof elems);
        lab::putp(self, 0x39, tbl);
        for (int k = 0; k < 16; ++k) {
            const uint32_t s = c.rng.below(17);
            lab::putp(tbl, 4 * k, (s == 16) ? (void*)p : (void*)(elems + 0x40 * c.rng.below(16)));
        }
        const uint32_t edx = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, (void*)(uintptr_t)edx, p); },
                  [&] { return h2::impl::FUN_00429a00(self, (void*)(uintptr_t)edx, p); });
    }
}
