// Differential test: ZEngineDataBase_NewEventClass (0x0041C1D0) against the original code.
#include "lab.h"
#include "../../src/engine/ZEngineDataBase_NewEventClass.cpp"

LAB_TEST(0x0041C1D0, 71, ZEngineDataBase_NewEventClass) {
    typedef void*(__thiscall * Fn)(void*, void*);                      // EAX = ev
    const Fn original = (Fn)0x0041C1D0;
    alignas(16) static uint8_t eng[0x5D40];
    alignas(16) uint8_t ev[0x80], head[0x80];
    lab::Scene sc;
    sc.add(eng, sizeof eng);
    sc.add(ev, sizeof ev);
    sc.add(head, sizeof head);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, eng, sizeof eng);
        lab::fill(c.rng, ev, sizeof ev);
        lab::fill(c.rng, head, sizeof head);
        switch (c.rng.below(4)) {
            case 0: lab::put32(eng, 0x5D13, 0); break;                 // empty list
            case 1: lab::putp(eng, 0x5D13, ev); break;                 // the new event is already the head
            default: lab::putp(eng, 0x5D13, head); break;
        }
        if (c.rng.coin()) eng[0xBAC] = 0;                              // debug flag off / on
        sc.save();
        void* ro = lab::Orig(c, [&] { return original(eng, ev); });
        sc.keepOrig();
        void* const rm = h2::impl::ZEngineDataBase_NewEventClass(eng, nullptr, ev);
        c.eq32((uint32_t)(uintptr_t)ro, (uint32_t)(uintptr_t)rm, "returns its ev argument");   // same buffers for both runs: compare the pointers
        sc.compare(c, "post-state");
    }
}
