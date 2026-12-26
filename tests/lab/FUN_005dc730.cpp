// Differential test: FUN_005dc730 (0x005DC730, __thiscall, four stack arguments, RET 0x10 = the target's) against the original code: `mov ecx,[ecx+4] ; jmp 0x005D73D0` (the original also moves
// a3 through EDX and stores it back unchanged). The target 0x005D73D0 (__thiscall, four stack arguments, RET 0x10; it overwrites EAX first) is a mock reached from the original's jmp site 0x005DC73B:
// it logs ECX (= [this+4], a pointer to an inner block) and the four arguments and returns a scripted value, which must come back in full as EAX.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005dc730.cpp"

LAB_TEST(0x005DC730, 16, FUN_005dc730) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x005DC730;
    lab::CallMocks cm;
    cm.mock(0x005D73D0, (void*)&lab::MockU32<0x005D73D0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x005DC73B});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t inner[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(inner, sizeof inner);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, inner, sizeof inner);
        lab::putp(self, 4, inner);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, a4); }, [&] { return h2::impl::FUN_005dc730(self, nullptr, a1, a2, a3, a4); });
    }
}
