// Differential test: ZEngineDataBase_RemapCreatedDataBlock (0x0041E590) against the original code. Lab v2: the direct call 0x005BFAF0 is mocked
// (__thiscall with ECX = the first stack argument of the wrapper, five stack args, result in EAX).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZEngineDataBase_RemapCreatedDataBlock.cpp"

LAB_TEST(0x0041E590, 31, ZEngineDataBase_RemapCreatedDataBlock) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t);   // RET 0x10; EAX = the 0x005BFAF0 result
    const Fn original = (Fn)0x0041E590;
    lab::CallMocks cm;
    cm.mock(0x005BFAF0, (void*)&lab::MockU32<0x005BFAF0, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x0041E5A7});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32();     // all different: a wrong order shows up in the log
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, a4); },
                  [&] { return h2::impl::ZEngineDataBase_RemapCreatedDataBlock(self, nullptr, reinterpret_cast<void*>(static_cast<uintptr_t>(a1)),
                                                                              reinterpret_cast<const uint32_t*>(static_cast<uintptr_t>(a2)), a3,
                                                                              reinterpret_cast<const uint32_t*>(static_cast<uintptr_t>(a4))); });
    }
}
