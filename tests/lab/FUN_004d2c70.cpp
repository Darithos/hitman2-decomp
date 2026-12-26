// Differential test: FUN_004d2c70 (0x004D2C70, __thiscall, no stack argument, plain RET) against the original code. Two direct calls, both mocked:
//  * 0x00424310 (__thiscall on the engine object [[g_pSysInterface]+0x98], ONE stack argument [this+0x6E], RET 4 through its tail jump): MockU32, logs ECX and the argument;
//  * 0x0049DB40 (ECX = [this+0x6E], EDX = [this+0x84], six stack arguments, RET 0x18): a NAKED pass-through that logs ECX, EDX, the six arguments (e, 6, word, r1, 0x64, 0x32) and the entry
//    EAX (= r1) and sometimes returns without writing EAX, sometimes only AL, sometimes all of EAX. The full EAX of the function is compared.
// g_pSysInterface (0x006A8C64) comes from the ready-made fixture (sysif.h).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_004d2c70.cpp"

namespace {
uint32_t __cdecl H9DB40(uint32_t eaxIn, void* ecxv, uint32_t edxv, uint32_t s0, uint32_t s1, uint32_t s2, uint32_t s3, uint32_t s4, uint32_t s5) {
    lab::rec(0x0049DB40, ecxv, edxv, s0, s1, s2, s3, s4, s5, eaxIn);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M9DB40() {         // ECX, EDX inputs + six stack arguments, RET 0x18
    __asm {
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push edx
        push ecx
        push eax
        call H9DB40
        add  esp, 36
        ret  24
    }
}
} // namespace

LAB_TEST(0x004D2C70, 59, FUN_004d2c70) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004D2C70;
    lab::CallMocks cm;
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.mock(0x0049DB40, (void*)&M9DB40);
    cm.sites({0x004D2C8E, 0x004D2CA3});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::SysIf sys;
    alignas(16) uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_004d2c70(self, nullptr); });
    }
}
