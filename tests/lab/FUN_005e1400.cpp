// Differential test: FUN_005e1400 (0x005E1400) against the original code. __thiscall, no stack argument, plain RET, EAX = 0 always. The array (8-byte entries, base at this+0xC, count at
// this+0x14, 0..6 entries) holds entries of type 4 (value = a mock object whose slot 9 returns another mock object and whose slot 10 is called with no argument) and other types (value kept).
// Not drivable: the `e == &local` skip (+0x29): a heap array cannot alias the original's stack local.
#include "lab.h"
#include "../../src/engine/FUN_005e1400.cpp"

namespace {
alignas(16) uint8_t k1400_arr[0x80], k1400_objs[4][0x40], k1400_self[0x40];
lab::MockVT k1400_vt;
} // namespace

LAB_TEST(0x005E1400, 110, FUN_005e1400) {
    typedef uint32_t(__fastcall * Fn)(void*);
    const Fn original = (Fn)0x005E1400;
    k1400_vt.set(9, (void*)&lab::MockPtr<9>::fn);
    k1400_vt.set(10, (void*)&lab::MockU32<10>::fn);
    lab::Scene sc;
    sc.add(k1400_arr, sizeof k1400_arr);
    sc.add(k1400_objs, sizeof k1400_objs);
    sc.add(k1400_self, sizeof k1400_self);
    lab::g_retPtrs.clear();
    for (auto& o : k1400_objs) lab::g_retPtrs.push_back(o);

    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, k1400_arr, sizeof k1400_arr);
        lab::fill(c.rng, k1400_objs, sizeof k1400_objs);
        lab::fill(c.rng, k1400_self, sizeof k1400_self);
        for (auto& o : k1400_objs) lab::putp(o, 0, k1400_vt.slot);
        const uint32_t count = c.rng.u32() % 7;
        for (uint32_t k = 0; k < count; ++k) {
            const bool t4 = c.rng.u32() % 2 == 0;
            lab::put32(k1400_arr, 8 * k + 4, t4 ? 4u : [&] { const uint32_t x = c.rng.u32() & 0xFFu; return x == 4u ? 5u : x; }());
            if (t4) lab::putp(k1400_arr, 8 * k, k1400_objs[c.rng.u32() % 4]);
        }
        lab::putp(k1400_self, 0xC, k1400_arr);
        lab::put32(k1400_self, 0x14, count);
        lab::Both(c, sc, c.rng.u32(),
                  [&] { return original(k1400_self); },
                  [&] { return h2::impl::FUN_005e1400(k1400_self, nullptr); });
    }
}
