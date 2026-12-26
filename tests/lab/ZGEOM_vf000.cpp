// Differential test: ZGEOM_vf000 (0x005A0E2D) against the original code. The only call, 0x005A2D04 (__amsg_exit, __cdecl, 1 stack argument, never returns in the game),
// is mocked with a cdecl mock that logs its argument and returns a scripted full 32-bit EAX; that EAX must come back unchanged.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGEOM_vf000.cpp"

namespace {
// __cdecl __amsg_exit(int): the caller pops the argument (`pop ecx` in the original)
uint32_t __cdecl AmsgExitMock(uint32_t code) {
    lab::rec(0x005A2D04, nullptr, code);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005A0E2D, 9, ZGEOM_vf000) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005A0E2D;
    lab::CallMocks cm;
    cm.mock(0x005A2D04, (void*)&AmsgExitMock);
    cm.sites({0x005A0E2F});                                                          // the `call 0x005a2d04` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZGEOM_vf000(self, nullptr); });
    }
}
