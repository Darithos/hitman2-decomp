// Differential test: ZConditionList_vf150 (0x0046BF50) against the original code, with scripted element lists (small first dwords) and mock slots 18 / 21 / 5 / 12.
#include "lab.h"
#include "../../src/engine/ZConditionList_vf150.cpp"

namespace {
uint8_t (*g_E)[0x10] = nullptr;
uint32_t g_n = 0, g_pos = 0;
void __fastcall SlotInit(void* self, void*, uint32_t*) { lab::rec(18, self); g_pos = 0; }
void* __fastcall SlotNext(void* self, void*, uint32_t*) { lab::rec(21, self); return (g_pos < g_n) ? (void*)g_E[g_pos++] : nullptr; }
} // namespace

LAB_TEST(0x0046BF50, 113, ZConditionList_vf150) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0046BF50;
    lab::MockVT vt;
    vt.set(5, (void*)&lab::MockVoid<5>::fn);
    vt.set(18, (void*)&SlotInit);
    vt.set(21, (void*)&SlotNext);
    vt.set(12, (void*)&lab::MockU32<12, uint32_t>::fn);
    alignas(16) uint8_t self[0x40], list[0x40], E[6][0x10];
    g_E = E;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(list, sizeof list);
    sc.add(E, sizeof E);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, list, sizeof list);
        lab::fill(c.rng, E, sizeof E);
        lab::putp(list, 0, vt.slot);
        lab::putp(self, 0x18, list);
        g_n = c.rng.below(7);
        for (auto& e : E) lab::put32(e, 0, c.rng.below(5));          // small first dwords: repeats and misses are both common
        const uint32_t key = c.rng.below(6);
        auto run = [&](auto&& f) { g_pos = 0; return f(); };
        lab::Both(c, sc, c.rng.u32(), [&] { return run([&] { return original(self, key); }); }, [&] { return run([&] { return h2::impl::ZConditionList_vf150(self, nullptr, key); }); });
    }
}
