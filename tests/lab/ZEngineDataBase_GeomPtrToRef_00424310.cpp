// Differential test: ZEngineDataBase_GeomPtrToRef_00424310 (0x00424310) against the original code. The tail jump 0x00424313 -> 0x004283E0 (__thiscall in effect: ECX is forwarded, one stack
// arg, RET 4) is mocked: it logs ECX (= this->0x4) and the argument and returns a random full EAX.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZEngineDataBase_GeomPtrToRef_00424310.cpp"

LAB_TEST(0x00424310, 8, ZEngineDataBase_GeomPtrToRef_00424310) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00424310;
    lab::CallMocks cm;
    cm.mock(0x004283E0, (void*)&lab::MockU32<0x004283E0, uint32_t>::fn);
    cm.sites({0x00424313});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(4) == 0) lab::put32(self, 0x4, 0);
        void* const arg = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::ZEngineDataBase_GeomPtrToRef_00424310(self, nullptr, arg); });
    }
}
