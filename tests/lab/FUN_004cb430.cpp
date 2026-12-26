// Differential test: FUN_004cb430 (0x004CB430, __thiscall, no stack argument, plain RET) against the original code. Three direct calls, all mocked:
//  * 0x005A145C (__ftol, plain RET): NAKED, pops ST0 as a double (the FLD of the float at this+0x88) and logs its two dwords, returns a scripted EAX (so a wrong or missing FLD fails);
//  * 0x00424310 (__thiscall on the engine object [[g_pSysInterface]+0x98], ONE stack argument [this+0x6E], RET 4 through its tail jump): MockU32, logs ECX and the argument;
//  * 0x0049DB40 (ECX = [this+0x6E], EDX = [this+0x84], six stack arguments, RET 0x18): a NAKED pass-through that logs ECX, EDX, the six arguments (e, 6, word, r1, 0x64, ftol result) and the entry
//    EAX (= r1) and sometimes returns without writing EAX, sometimes only AL, sometimes all of EAX. The full EAX of the function is compared.
// g_pSysInterface (0x006A8C64) comes from the ready-made fixture (sysif.h). Run at FNLAB_PC=24 / 53 / 64 (the FLD of a float is exact in every precision; the mock logs the double).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_004cb430.cpp"

namespace {
uint32_t __cdecl Hftol(uint32_t lo, uint32_t hi) {
    lab::rec(0x005A145C, nullptr, lo, hi);
    return lab::ret32();
}
__declspec(naked) void Mftol() {            // pops ST0 as a double, calls Hftol(lo, hi), returns its EAX; plain RET like __ftol
    __asm {
        sub  esp, 8
        fstp qword ptr [esp]
        push dword ptr [esp + 4]
        push dword ptr [esp + 4]
        call Hftol
        add  esp, 16
        ret
    }
}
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

LAB_TEST(0x004CB430, 69, FUN_004cb430) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004CB430;
    lab::CallMocks cm;
    cm.mock(0x005A145C, (void*)&Mftol);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.mock(0x0049DB40, (void*)&M9DB40);
    cm.sites({0x004CB440, 0x004CB458, 0x004CB46D});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::SysIf sys;
    alignas(16) uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    static const uint32_t special[] = {0x00000000u, 0x80000000u, 0x3F800000u, 0x7F800000u, 0xFF800000u, 0x7FC00000u, 0x7F800001u, 0x4EFFFFFFu, 0xCF000000u, 0x00000001u};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        if (i % 3 == 0) lab::put32(self, 0x88, special[c.rng.below(sizeof special / sizeof special[0])]);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_004cb430(self, nullptr); });
    }
}
