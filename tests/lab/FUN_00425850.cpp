// Differential test: FUN_00425850 (0x00425850, __thiscall, no stack args, plain RET) against the original. The array (this+4 -> block of 8 dwords, count this+0x10 = 0..8) holds random entry
// values; the call 0x0040D7D0 (__thiscall, plain RET, no args) is mocked to return one of four object blocks or null. Object bytes +0x24 / +0x66 are 0/0x10 mixes so every keep/drop
// path runs; the objects are compared in the post-state (the cleared flag), as is the in-place compaction and the new count. EAX = the loop index.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00425850.cpp"

LAB_TEST(0x00425850, 107, FUN_00425850) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00425850;
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t arr[8 * 4 + 8];
    alignas(16) uint8_t objs[4][0x80];
    lab::g_retPtrs = {objs[0], objs[1], objs[2], objs[3], nullptr};
    lab::CallMocks cm;
    cm.mock(0x0040D7D0, (void*)&lab::MockPtr<0x0040D7D0>::fn);
    cm.sites({0x00425877});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arr, sizeof arr);
    for (auto& o : objs) sc.add(o, sizeof o);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arr, sizeof arr);
        for (auto& o : objs) {
            lab::fill(c.rng, o, sizeof o);
            o[0x24] = c.rng.below(2) ? 0x10 : (uint8_t)(c.rng.u32() & ~0x10u);
            o[0x66] = c.rng.below(2) ? (uint8_t)(c.rng.u32() | 0x10u) : (uint8_t)(c.rng.u32() & ~0x10u);
        }
        lab::putp(self, 4, arr);
        lab::put32(self, 0x10, c.rng.below(9));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00425850(self, nullptr); });
    }
}
