// Differential test: ZEngineDataBase_GetSceneName (0x0041D090) against the original code. The tail jump 0x0041D096 -> 0x005B3060 (`mov eax,[ecx] ; ret`, __thiscall) is mocked:
// it logs ECX (this + 0xBB7) and returns a random full EAX.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZEngineDataBase_GetSceneName.cpp"

LAB_TEST(0x0041D090, 11, ZEngineDataBase_GetSceneName) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0041D090;
    lab::CallMocks cm;
    cm.mock(0x005B3060, (void*)&lab::MockU32<0x005B3060>::fn);
    cm.sites({0x0041D096});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xC00];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZEngineDataBase_GetSceneName(self, nullptr); });
    }
}
