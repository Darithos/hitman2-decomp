// Differential test: FUN_0054f3a0 (0x0054F3A0, __thiscall, one pointer argument, RET 4) against the original code. Direct calls mocked: 0x005C1430 x3 (__thiscall, ECX = the argument, no stack
// argument, full EAX) at 0x0054F3AA / 0x0054F3B7 / 0x0054F3C4, and 0x0054C7C0 (__thiscall, one stack argument, RET 4) at 0x0054F3D8. The mock results are stored in this+0xDC/+0xD8/+0xD4 and the
// 0x0054C7C0 argument (this+0xDC re-read) is logged. EAX (the last call's result) is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0054f3a0.cpp"

namespace {
alignas(16) uint8_t g_src[0x40];
uint32_t __fastcall M5C1430(void* self, void*) {
    lab::rec(0x005C1430, self);
    return lab::ret32();
}
uint32_t __fastcall M54C7C0(void* self, void*, uint32_t a) {
    lab::rec(0x0054C7C0, self, a);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0054F3A0, 66, FUN_0054f3a0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0054F3A0;
    lab::CallMocks cm;
    cm.mock(0x005C1430, (void*)&M5C1430);
    cm.mock(0x0054C7C0, (void*)&M54C7C0);
    cm.sites({0x0054F3AA, 0x0054F3B7, 0x0054F3C4, 0x0054F3D8});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(g_src, sizeof g_src);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, g_src, sizeof g_src);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, g_src); }, [&] { return h2::impl::FUN_0054f3a0(self, nullptr, g_src); });
    }
}
