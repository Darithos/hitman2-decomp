// Differential test: FUN_00428f50 (0x00428F50) against the original code (__thiscall, 4 stack args, RET 0x10).
// Mocks: 0x00422C00 (site 0x00428F66) MockU32 with two arguments (RET 8; logs ECX = the engine object); slot 1 of this's vtable: NAKED, 4 stack args, RET 0x10,
// logs ECX, the 4 args, the entry EAX (a1 in the original) and the entry EDX (the vtable pointer); returns the entry EAX unchanged / only AL written / random.
// Global: 0x006A8C64 (g_pSysInterface, sysif.h fixture).
// Size 54 checked against the exe bytes with capstone: the last instruction is `ret 0x10` at 0x00428F83 (3 bytes); 0x00428F86.. is nop padding.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_00428f50.cpp"

namespace {
uint32_t __cdecl t428f50_H1(const uint32_t* a, uint32_t edxIn, uint32_t eaxIn, void* self) {
    lab::rec(1, self, a[0], a[1], a[2], a[3], eaxIn, edxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void t428f50_M1() {
    __asm {
        push ecx
        push eax
        push edx
        lea  eax, [esp + 16]
        push eax
        call t428f50_H1
        add  esp, 16
        ret  16
    }
}
}

LAB_TEST(0x00428F50, 54, FUN_00428f50) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00428F50;
    lab::CallMocks cm;
    cm.mock(0x00422C00, (void*)&lab::MockU32<0x00422C00, uint32_t, uint32_t>::fn);
    cm.sites({0x00428F66});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(1, (void*)&t428f50_M1);
    alignas(16) uint8_t self[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        sys.fill(c.rng);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, a4); },
                  [&] { return h2::impl::FUN_00428f50(self, nullptr, a1, a2, a3, a4); });
    }
}
