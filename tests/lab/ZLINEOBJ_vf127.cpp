// Differential test: ZLINEOBJ_vf127 (0x004C06C0) against the original code. Lab v2: both callees are mocked (tests/lab/callmock.h):
//   0x004C06E0  destructor body, __thiscall, no stack args (its real code installs SEH frames and runs the base destructor: not runnable in the lab);
//   0x0043EE40  cdecl free-style routine with one stack argument (`push esi ; call ; add esp,4`): a __cdecl mock that logs the argument.
// Both mocks return random full EAX values, which must NOT reach the result (the original returns ESI = this). The flag argument is a full random dword: only bit 0 of its low byte matters.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLINEOBJ_vf127.cpp"

namespace {
uint32_t __cdecl M43EE40(void* p) {
    lab::rec(0x0043EE40, p);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004C06C0, 30, ZLINEOBJ_vf127) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004C06C0;
    lab::CallMocks cm;
    cm.mock(0x004C06E0, (void*)&lab::MockU32<0x004C06E0>::fn);
    cm.mock(0x0043EE40, (void*)&M43EE40);
    cm.sites({0x004C06C3, 0x004C06D0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t flags = c.rng.u32();
        // both sides run on the SAME object, so EAX (= this) is compared as the raw address
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); },
                  [&] { return h2::impl::ZLINEOBJ_vf127(self, nullptr, flags); });
    }
}
