// Differential test: FUN_005eef70 (0x005EEF70, __thiscall(a1, a2, a3), RET 12) against the original code. this+0x4A04 -> engine block (the list of entry offsets lives at base + [a1+0x10]); the descriptor a1
// holds the signed count at +8 (-1 / 0 / 1..5) and the table offset at +0x10 (0 = null case). Slot 113 (0x1C4) of the object's vtable (MockZ, one stack argument = base + entry) and the direct call
// 0x005B2020 (register convention ECX = object, EDX = name, plain RET; mocked at the call site by a __fastcall(ecx, edx) mock that logs both) return zero / non-zero from the lab's random stream, so the
// walk stops after 1..5 iterations, on a null entry, a null lookup, or a match (the entry is re-read for the result). EAX (0 or a stored entry) compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005eef70.cpp"

namespace {
uint32_t __fastcall kWalk_Match(void* ecx, uint32_t edx) {
    lab::rec(0x005B2020, ecx, edx);
    const uint32_t r = lab::ret32();
    return (r % 4 == 0) ? 0u : (r | 1u);
}
} // namespace

LAB_TEST(0x005EEF70, 130, FUN_005eef70) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, const char*, uint32_t);
    const Fn original = (Fn)0x005EEF70;
    lab::CallMocks cm;
    cm.mock(0x005B2020, (void*)&kWalk_Match);
    cm.sites({0x005EEFCE});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x4B00];
    alignas(16) uint8_t base[0x100];
    alignas(16) uint8_t desc[0x20];
    alignas(16) uint8_t name[0x10];
    lab::MockVT vt;
    vt.set(113, (void*)&lab::MockZ<113, uint32_t>::fn);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(base, sizeof base);
    sc.add(desc, sizeof desc);
    sc.add(name, sizeof name);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, base, sizeof base);
        lab::fill(c.rng, desc, sizeof desc);
        lab::fill(c.rng, name, sizeof name);
        lab::putp(self, 0, vt.slot);
        lab::putp(self, 0x4A04, c.rng.below(30) == 0 ? nullptr : base);
        static const int32_t counts[] = {-1, 0, 1, 2, 3, 4, 5, 5, 3, 4};
        lab::put32(desc, 8, (uint32_t)counts[c.rng.below(10)]);
        lab::put32(desc, 0x10, c.rng.below(25) == 0 ? 0u : 0x40u);                 // table offset (0 = null table)
        for (uint32_t k = 0; k < 5; ++k) if (c.rng.below(12) == 0) lab::put32(base, 0x40 + 4 * k, 0);     // some null entries
        void* a1 = c.rng.below(30) == 0 ? nullptr : (void*)desc;
        const char* a2 = c.rng.below(30) == 0 ? nullptr : (const char*)name;
        const uint32_t a3 = c.rng.below(10) == 0 ? 0u : c.rng.u32() | 1u;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); },
                  [&] { return h2::impl::FUN_005eef70(self, nullptr, a1, a2, a3); });
    }
}
