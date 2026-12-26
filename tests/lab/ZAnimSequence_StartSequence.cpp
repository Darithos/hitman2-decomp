// Differential test: ZAnimSequence_StartSequence (0x004B25D0) against the original code. __thiscall, no stack argument, plain RET. Mocks: the setup call 0x004B25A0 (__thiscall, RET 0, logs
// ECX) and virtual slot 22 of this (RET 4, the argument 0x10 is logged); the slot-22 mock also overwrites the game-time dword at g_pSysInterface+0x38 (the real callee may touch it), so a
// reimplementation that read the time before the virtual call differs. g_pSysInterface (0x006A8C64) points at a block of one arena that also holds `this`: in half of the cases
// sys+0x38 == this+0x8D (the alias path: the original skips the copy), otherwise they are apart. EAX = sys+0x38 is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZAnimSequence_StartSequence.cpp"

namespace {
uint8_t* g_sys = nullptr;
uint32_t __fastcall M22(void* self, void*, uint32_t a) {
    lab::rec(22, self, a);
    lab::put32(g_sys, 0x38, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004B25D0, 49, ZAnimSequence_StartSequence) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004B25D0;
    lab::CallMocks cm;
    cm.mock(0x004B25A0, (void*)&lab::MockU32<0x004B25A0>::fn);
    cm.sites({0x004B25D3});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(22, (void*)&M22);
    alignas(16) static uint8_t arena[0x2000];
    uint8_t* const self = arena + 0x100;
    lab::Scene sc;
    sc.add(arena, sizeof arena);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, arena, sizeof arena);
        lab::putp(self, 0, vt.slot);
        g_sys = (i & 1) ? self + 0x8D - 0x38 : arena + 0x1000;
        sc.globalPtr(0x006A8C64, g_sys, 0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZAnimSequence_StartSequence(self, nullptr); });
    }
}
