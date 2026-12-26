// Differential test: ZScriptDll_GetScriptEngineStatus (0x005D45E0, `mov eax,0x69C104 ; ret`) against the original code. EAX = the constant address, compared in full; ECX is a random object.
#include "lab.h"
#include "../../src/engine/ZScriptDll_GetScriptEngineStatus.cpp"

LAB_TEST(0x005D45E0, 6, ZScriptDll_GetScriptEngineStatus) {
    typedef void*(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005D45E0;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZScriptDll_GetScriptEngineStatus(self, nullptr); });
    }
}
