// Differential test: ZIKLNKOBJ_vf239 (0x004709E0) against the original code. The original is called through lab::EaxThunk (random K) and K is passed as `entryEax`: the no-list paths return
// (K & 0xFFFFFF00) (`xor al,al` without any earlier EAX write). The result is a partial EAX (AL) with specific upper bits, so the FULL EAX is compared.
//   Some mock methods swap this+0x1F1 to a second list object (same vtable) so every re-read of the field is observable.
//   a1 == -1: count path (`setnz al` keeps the upper 24 bits of the count result). Otherwise the iterator loop: list mock slot 18 begin(it), slot 20 next(it) returns the entry object itself
//   (alternating two element blocks, never null: the original dereferences it) and rewrites the 12-byte iterator buffer (the word at it[0] is zero about a third of the time, which ends the loop);
//   element slot 1 returns a1 on some laps (match -> (v & ~0xFF)|1) else a random value. Count slot 5 returns zero about half of the time.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/ZIKLNKOBJ_vf239.cpp"

namespace {
uint32_t g_a1 = 0;
alignas(16) uint8_t g_el[2][0x40];
void* g_self = nullptr;
uint8_t* g_lists[2] = {nullptr, nullptr};
// A mock method that may swap this+0x1F1 between the two list objects (same vtable): the original re-reads the field before every use, so a stale pointer in the reimplementation logs another `this`.
void maybeSwap() {
    if ((lab::ret32() & 3) != 0) return;
    const uint32_t cur = lab::get32(g_self, 0x1F1);
    if (cur == (uint32_t)(uintptr_t)g_lists[0]) lab::putp(g_self, 0x1F1, g_lists[1]);
    else if (cur == (uint32_t)(uintptr_t)g_lists[1]) lab::putp(g_self, 0x1F1, g_lists[0]);
}
uint32_t __fastcall S5(void* self, void*) {
    lab::rec(5u, self);
    const uint32_t r = lab::ret32();
    maybeSwap();
    return (r & 1) ? (r | 2) : 0u;
}
uint32_t __fastcall S18(void* self, void*, void* it) {
    lab::rec(18u, self);
    for (int k = 0; k < 3; ++k) lab::put32(it, 4 * k, lab::ret32());
    maybeSwap();
    return lab::ret32();
}
uint32_t __fastcall S20(void* self, void*, void* it) {
    lab::rec(20u, self, lab::get32(it, 0), lab::get32(it, 4), lab::get32(it, 8));
    const uint32_t r = lab::ret32();
    lab::put32(it, 0, (r % 3 == 0) ? 0u : lab::ret32() | 1u);
    lab::put32(it, 4, lab::ret32());
    lab::put32(it, 8, lab::ret32());
    maybeSwap();
    return (uint32_t)(uintptr_t)g_el[lab::ret32() & 1];
}
uint32_t __fastcall S1(void* self, void*) {
    lab::rec(1u, self);
    const uint32_t r = lab::ret32();
    const uint32_t v = lab::ret32();
    maybeSwap();
    return ((r & 3) == 0) ? g_a1 : v;
}
} // namespace

LAB_TEST(0x004709E0, 137, ZIKLNKOBJ_vf239) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x004709E0);
    const Fn original = th.as<Fn>();
    lab::MockVT lvt, evt;
    lvt.set(5, (void*)&S5);
    lvt.set(18, (void*)&S18);
    lvt.set(20, (void*)&S20);
    evt.set(1, (void*)&S1);
    alignas(16) uint8_t self[0x200];
    alignas(16) uint8_t list[0x40];
    alignas(16) uint8_t list2[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(list, sizeof list);
    sc.add(list2, sizeof list2);
    sc.add(g_el[0], 0x40);
    sc.add(g_el[1], 0x40);
    g_self = self;
    g_lists[0] = list;
    g_lists[1] = list2;
    for (int i = 0; i < 10000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, list, sizeof list);
        lab::fill(c.rng, list2, sizeof list2);
        lab::fill(c.rng, g_el[0], 0x40);
        lab::fill(c.rng, g_el[1], 0x40);
        lab::putp(list, 0, lvt.slot);
        lab::putp(list2, 0, lvt.slot);
        lab::putp(g_el[0], 0, evt.slot);
        lab::putp(g_el[1], 0, evt.slot);
        lab::putp(self, 0x1F1, (c.rng.below(6) == 0) ? nullptr : (void*)list);
        uint32_t a1 = (c.rng.below(4) == 0) ? 0xFFFFFFFFu : c.rng.u32();
        if (c.rng.below(8) == 0) a1 = 0xFFFFFF00u | c.rng.below(256);
        g_a1 = a1;
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::ZIKLNKOBJ_vf239(self, k, a1); });
    }
}
