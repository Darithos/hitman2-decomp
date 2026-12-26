// Differential test: ZEngineDataBase_CheckGRefActive (0x00424340) against the original code: `mov ecx,[ecx+4]; jmp 0x00428490` (tail call, E9 site 0x00424343).
//   0x00428490  __thiscall (ECX = this->0x4), RET 4; its result is the result of CheckGRefActive. The callee is mocked (the E9 site is rewritten to the mock) and logs ECX and its one
//   stack argument, so the test sees the `this` and the argument that reach it; the mock pops 4 bytes like the callee and returns a full random EAX.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZEngineDataBase_CheckGRefActive.cpp"

LAB_TEST(0x00424340, 8, ZEngineDataBase_CheckGRefActive) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00424340;
    lab::CallMocks cm;
    cm.mock(0x00428490, (void*)&lab::MockU32<0x00428490, uint32_t>::fn);
    cm.sites({0x00424343});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t ref = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, ref); }, [&] { return h2::impl::ZEngineDataBase_CheckGRefActive(self, nullptr, ref); });
    }
}
