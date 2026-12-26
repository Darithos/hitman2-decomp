// Differential test: ZWINOBJSPRITEHOLDER_vf001 (0x005ADEC0) against the original code: empty list, partly filled tail, full tail (new chunk linked in), and all link fields compared.
#include "lab.h"
#include "../../src/ui/ZWINOBJSPRITEHOLDER_vf001.cpp"

namespace {
uint8_t (*g_pool)[0x80] = nullptr;
uint32_t g_next = 0;
void* __fastcall Slot26(void* self, void*) { lab::rec(26, self); return g_pool[g_next++ % 3]; }
} // namespace

LAB_TEST(0x005ADEC0, 123, ZWINOBJSPRITEHOLDER_vf001) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005ADEC0;
    lab::MockVT vt;
    vt.set(26, (void*)&Slot26);
    alignas(16) uint8_t self[0x40], head[0x80], other[0x80], pool[3][0x80];
    g_pool = pool;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(head, sizeof head);
    sc.add(other, sizeof other);
    sc.add(pool, sizeof pool);
    for (int i = 0; i < 10000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, head, sizeof head);
        lab::fill(c.rng, other, sizeof other);
        lab::fill(c.rng, pool, sizeof pool);
        lab::putp(self, 0, vt.slot);
        const uint32_t cap = 1 + c.rng.below(6);
        lab::put32(self, 0x10, cap);
        if (c.rng.below(2) == 0) lab::put32(self, 0x18, c.rng.below(4));
        const uint32_t m = c.rng.below(5);
        if (m == 0) {                                              // empty list (a stale tail pointer is ignored)
            lab::put32(self, 0x4, 0);
            lab::putp(self, 0x8, other);
        } else {                                                   // one or two chunks; the tail's fill counter is 0..cap+1 (== cap needs a new chunk)
            lab::putp(self, 0x4, head);
            void* tail = (m == 1) ? (void*)head : (void*)other;
            lab::putp(self, 0x8, tail);
            lab::put32(tail, 0x8, c.rng.below(cap + 2));
        }
        const uint32_t value = c.rng.u32();
        auto run = [&](auto&& f) { g_next = 0; return f(); };
        lab::Both(c, sc, c.rng.u32(), [&] { return run([&] { return original(self, value); }); }, [&] { return run([&] { return (uint32_t)(uintptr_t)h2::impl::ZWINOBJSPRITEHOLDER_vf001(self, nullptr, value); }); });
    }
}
