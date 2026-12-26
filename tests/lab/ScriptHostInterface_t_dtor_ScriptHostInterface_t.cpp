// Differential test: ScriptHostInterface_t_dtor_ScriptHostInterface_t (0x005DF530, scalar deleting destructor, RET 4) against the original code. The destructor body 0x005DF550 (__thiscall, no stack
// args, plain RET) and the free 0x005F4400 (__cdecl, one stack arg popped by the caller) are mocked; the order of the two calls is part of the call log. EAX (this) is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ScriptHostInterface_t_dtor_ScriptHostInterface_t.cpp"

namespace {
uint32_t __cdecl M5F4400(void* p) {
    lab::rec(0x005F4400, nullptr, p);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005DF530, 30, ScriptHostInterface_t_dtor_ScriptHostInterface_t) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005DF530;
    lab::CallMocks cm;
    cm.mock(0x005DF550, (void*)&lab::MockU32<0x005DF550>::fn);
    cm.mock(0x005F4400, (void*)&M5F4400);
    cm.sites({0x005DF533, 0x005DF540});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x40];
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        uint32_t flags = c.rng.u32();
        switch (i & 7) {
            case 0: flags = 0; break;
            case 1: flags = 1; break;
            case 2: flags = 0xFFFFFFFEu; break;
            case 3: flags = 0xFFFFFFFFu; break;
            case 4: flags = 0x00000100u; break;                        // bit 8 only: a byte test must NOT see it
            case 5: flags = 0x00000101u; break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); },
                  [&] { return h2::impl::ScriptHostInterface_t_dtor_ScriptHostInterface_t(self, nullptr, flags); });
    }
}
