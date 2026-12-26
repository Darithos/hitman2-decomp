// Differential test: ZEngineDataBase_GeomPtrToRef (0x00424300) against the original code. The tail jump 0x00424303 -> 0x00428370 (__thiscall, 1 stack arg, RET 4) is mocked: it logs
// ECX (= this->0x4) and the argument and returns a random full EAX.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZEngineDataBase_GeomPtrToRef.cpp"

LAB_TEST(0x00424300, 8, ZEngineDataBase_GeomPtrToRef) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00424300;
    lab::CallMocks cm;
    cm.mock(0x00428370, (void*)&lab::MockU32<0x00428370, uint32_t>::fn);
    cm.sites({0x00424303});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(4) == 0) lab::put32(self, 0x4, 0);
        void* const geom = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, geom); }, [&] { return h2::impl::ZEngineDataBase_GeomPtrToRef(self, nullptr, geom); });
    }
}
