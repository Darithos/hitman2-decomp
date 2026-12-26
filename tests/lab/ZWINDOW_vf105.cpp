// Differential test: ZWINDOW_vf105 (0x004C4020) against the original code: `mov dword ptr [esp+0x14],0 ; jmp 0x0043F9A0` (tail call, E9 site 0x004C4028).
//   0x0043F9A0 is mocked (the E9 site is rewritten to the mock) as a __thiscall callee with 5 stack argument(s); the mock logs ECX and every stack argument, so the test sees the `this`
//   and the arguments that reach the callee (the 5th must be 0, whatever the caller passed); its scripted result is the result of ZWINDOW_vf105 (full EAX compared).
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/ZWINDOW_vf105.cpp"

LAB_TEST(0x004C4020, 13, ZWINDOW_vf105) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x004C4020;
    lab::CallMocks cm;
    cm.mock(0x0043F9A0, (void*)&lab::MockU32<0x0043F9A0, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x004C4028});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32();
        const uint32_t a2 = c.rng.u32();
        const uint32_t a3 = c.rng.u32();
        const uint32_t a4 = c.rng.u32();
        const uint32_t a5 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, a4, a5); }, [&] { return h2::impl::ZWINDOW_vf105(self, nullptr, a1, a2, a3, a4, a5); });
    }
}
