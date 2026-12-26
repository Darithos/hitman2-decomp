// Differential test: FUN_005e68b0 (0x005E68B0, two stack arguments (arr, sink), RET 8, ECX unread): walks 8-byte {value, kind} records. Kind 3 -> sink.vf0(value); kind 4 -> value.vf14(),
// sink's vtable[0](result) (vtable pointer loaded before), value.vf15(sink), 0x005DEC70(sink, value) (site 0x005E68F9, __thiscall one argument). The element objects and the sink have
// mock vtables (slot 14: no argument, slot 15: one, slot 0: one). EAX = the record count.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005e68b0.cpp"

LAB_TEST(0x005E68B0, 104, FUN_005e68b0) {
    typedef uint32_t(__stdcall * Fn)(void*, void*);
    const Fn original = (Fn)0x005E68B0;
    lab::CallMocks cm;
    cm.mock(0x005DEC70, (void*)&lab::MockU32<0x005DEC70, uint32_t>::fn);
    cm.sites({0x005E68F9});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtE;
    vtE.set(14, (void*)&lab::MockU32<14>::fn);
    vtE.set(15, (void*)&lab::MockU32<15, uint32_t>::fn);
    lab::MockVT vtS;
    vtS.set(0, (void*)&lab::MockU32<0, uint32_t>::fn);
    alignas(16) uint8_t arr[0x10];
    alignas(16) uint8_t recs[5][8];
    alignas(16) uint8_t objs[3][0x10];
    alignas(16) uint8_t sink[0x10];
    lab::Scene sc;
    sc.add(arr, sizeof arr);
    sc.add(recs, sizeof recs);
    sc.add(objs, sizeof objs);
    sc.add(sink, sizeof sink);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, arr, sizeof arr);
        lab::fill(c.rng, recs, sizeof recs);
        lab::fill(c.rng, objs, sizeof objs);
        lab::fill(c.rng, sink, sizeof sink);
        lab::putp(sink, 0, vtS.slot);
        for (int k = 0; k < 3; ++k) lab::putp(objs[k], 0, vtE.slot);
        lab::putp(arr, 0, recs);
        h2::wr<uint32_t>(arr, 8, c.rng.below(6));
        for (int k = 0; k < 5; ++k) {
            const uint32_t kind = c.rng.below(6);                       // 3 and 4 matter, others skip
            recs[k][4] = (uint8_t)(kind <= 2 ? 3 + kind : (kind == 3 ? 4 : c.rng.below(256)));
            if (recs[k][4] == 4) lab::putp(recs[k], 0, objs[c.rng.below(3)]);
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(arr, sink); }, [&] { return h2::impl::FUN_005e68b0(nullptr, nullptr, arr, sink); });
    }
}
