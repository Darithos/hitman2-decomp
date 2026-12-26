// Differential test: CPenetrateEvent_vfXX_Init_thunk (0x004D6FE0) against the original code. Lab v2: the init routine 0x004D6FA0 (__thiscall, 1 stack arg, RET 4) is mocked.
// The thunk gets two stack arguments and forwards only the SECOND one (the mock logs this + the argument, so a swapped / dropped / wrong argument shows up); it must return the
// callee's full EAX (scripted random 32-bit value). The mock scribbles into `this` (the real callee stores a value at +0x72) so the post-state is checked as well.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/CPenetrateEvent_vfXX_Init_thunk.cpp"

namespace {
uint32_t __fastcall Mock4D6FA0(void* self, void*, uint32_t a) {
    lab::rec(0x004D6FA0, self, a);
    lab::put32(self, 0x72, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004D6FE0, 13, CPenetrateEvent_vfXX_Init_thunk) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);     // RET 8
    const Fn original = (Fn)0x004D6FE0;
    lab::CallMocks cm;
    cm.mock(0x004D6FA0, (void*)&Mock4D6FA0);
    cm.sites({0x004D6FE5});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);                                      // no heap growth (a syscall) while the original is being traced: it kills the host with 0x80000004
    alignas(16) uint8_t obj[0x90];
    lab::Scene sc;
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(obj, a1, a2); }, [&] { return h2::impl::CPenetrateEvent_vfXX_Init_thunk(obj, nullptr, a1, a2); });
    }
}
