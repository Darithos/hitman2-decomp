// Differential test: FUN_005e6990 (0x005E6990) against the original code: __thiscall (this, obj, a2, arr), RET 0xC. obj.vf11(count) is a virtual call (slot 0x2C/4 = 11 of the object's own vtable, one stack
// argument, mocked with MockU32); then 0x005EAC60 (__thiscall, three arguments obj / a2 / this, RET 0xC, mocked at 0x005E69BE) runs on each 8-byte record of the array {records +0, count +8}; EAX = the
// count as last loaded (0 for an empty array). Counts 0..6, records in their own block.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005e6990.cpp"

LAB_TEST(0x005E6990, 66, FUN_005e6990) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t, void*);
    const Fn original = (Fn)0x005E6990;
    lab::CallMocks cm;
    cm.mock(0x005EAC60, (void*)&lab::MockU32<0x005EAC60, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x005E69BE});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(11, (void*)&lab::MockU32<11, uint32_t>::fn);
    alignas(16) uint8_t self[16];
    alignas(16) uint8_t obj[16];
    alignas(16) uint8_t arr[16];
    alignas(16) uint8_t recs[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sc.add(arr, sizeof arr);
    sc.add(recs, sizeof recs);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, arr, sizeof arr);
        lab::fill(c.rng, recs, sizeof recs);
        lab::putp(obj, 0, vt.slot);
        lab::putp(arr, 0, recs);
        lab::put32(arr, 8, c.rng.below(7));
        const uint32_t a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, obj, a2, arr); }, [&] { return h2::impl::FUN_005e6990(self, nullptr, obj, a2, arr); });
    }
}
