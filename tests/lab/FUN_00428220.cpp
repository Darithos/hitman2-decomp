// Differential test: FUN_00428220 (0x00428220) against the original code (__thiscall, one argument, RET 4). Direct callees (mocked):
//   0x00472240  __thiscall, no argument, `mov eax,[ecx+4]` (full EAX): the mock logs ECX and returns a value chosen by the test, so that t = value + this->0x28 lands on both sides of a1
//               (a1 = t - 1, t, t + 1, 0, 0xFFFFFFFF, random; the sum also wraps around);
//   0x00428260  __thiscall, RET 4: logs ECX and a1 and returns a pointer into test memory (the original stores 0 through it, the post-state shows the store).
// this->0x24 is zero in about a third of the cases (the first early return). The full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00428220.cpp"

namespace {
uint32_t g_base = 0;
uint32_t __fastcall M72240(void* self, void*) { lab::rec(0x00472240, self); return g_base; }
}

LAB_TEST(0x00428220, 55, FUN_00428220) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00428220;
    alignas(16) uint8_t self[0x40], slots[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(slots, sizeof slots);
    lab::g_retPtrs = {slots, slots + 8, slots + 0x20};
    lab::CallMocks cm;
    cm.mock(0x00472240, (void*)&M72240);
    cm.mock(0x00428260, (void*)&lab::MockPtr<0x00428260, uint32_t>::fn);
    cm.sites({0x0042822D, 0x00428242});
    if (!cm.ok()) c.fail("call mock setup failed");
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, slots, sizeof slots);
        if (c.rng.below(3) == 0) lab::put32(self, 0x24, 0);
        static const uint32_t bases[] = {0, 1, 100, 0x7FFFFFFFu, 0xFFFFFFF0u};
        g_base = c.rng.below(5) == 0 ? c.rng.u32() : bases[c.rng.below(5)];
        const uint32_t t = g_base + lab::get32(self, 0x28);
        uint32_t a1;
        switch (c.rng.below(6)) {
            case 0: a1 = t - 1u; break;
            case 1: a1 = t; break;
            case 2: a1 = t + 1u; break;
            case 3: a1 = 0; break;
            case 4: a1 = 0xFFFFFFFFu; break;
            default: a1 = c.rng.u32(); break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_00428220(self, nullptr, a1); });
    }
    lab::g_retPtrs.clear();
}
