// Differential test: ZCloth_vf007 (0x00435EF0) against the original code. Lab v2: both direct calls are mocked:
//   0x0043BC70  __thiscall, no stack args, result dead (the mock leaves a random full EAX that must NOT leak into our return value)
//   0x00435F20  __thiscall, ONE stack arg (always 0 here: logged), returns a random full EAX that the original returns unchanged (compared in full)
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZCloth_vf007.cpp"

LAB_TEST(0x00435EF0, 19, ZCloth_vf007) {
    typedef uint32_t(__thiscall * Fn)(void*);                          // plain RET; EAX = the result of the 0x00435F20 call
    const Fn original = (Fn)0x00435EF0;
    lab::CallMocks cm;
    cm.mock(0x0043BC70, (void*)&lab::MockU32<0x0043BC70>::fn);
    cm.mock(0x00435F20, (void*)&lab::MockU32<0x00435F20, uint32_t>::fn);
    cm.sites({0x00435EF3, 0x00435EFC});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x40];                                  // two different `this` objects: both calls must receive the same pointer
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); },
                  [&] { return h2::impl::ZCloth_vf007(self, nullptr); });
    }
}
