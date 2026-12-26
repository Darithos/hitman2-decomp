// Differential test: ZEngineDataBase_GeomRefToBasePtr (0x00424320) against the original code. The tail jump 0x00424323 -> 0x00428400 (__thiscall, 1 stack arg, RET 4) is mocked: it logs
// ECX (= this->0x4) and the argument and returns a random full EAX.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZEngineDataBase_GeomRefToBasePtr.cpp"

LAB_TEST(0x00424320, 8, ZEngineDataBase_GeomRefToBasePtr) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00424320;
    lab::CallMocks cm;
    cm.mock(0x00428400, (void*)&lab::MockU32<0x00428400, uint32_t>::fn);
    cm.sites({0x00424323});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(4) == 0) lab::put32(self, 0x4, 0);
        const uint32_t ref = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, ref); }, [&] { return h2::impl::ZEngineDataBase_GeomRefToBasePtr(self, nullptr, ref); });
    }
}
