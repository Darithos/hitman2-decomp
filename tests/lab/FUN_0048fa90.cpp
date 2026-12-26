// Differential test: FUN_0048fa90 (0x0048FA90, __thiscall, no stack arguments, plain RET). Global g_pSysInterface (pointer fixture). The container object at this+0x76 has a mock vtable: slot 18 (one arg)
// fills the 12-byte iterator area with random bytes (first dword zero sometimes: the loop is skipped), slot 20 (one arg) is a NAKED pass-through that logs its entry EAX (= the vtable pointer), refills
// the area (first dword zero one time in three, so the loop ends) and returns its entry EAX or a random value, slot 3 (no arg) a NAKED pass-through (its result is the function's EAX). Direct callee
// 0x00424330 (RET 4, mocked: an engine object with a slot-127 mock, or null). The pointers written through the iterator argument are stack addresses, so the mocks do not log them. EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_0048fa90.cpp"

namespace {
void fill12(uint32_t* p, bool zeroFirst) {
    p[0] = zeroFirst ? 0u : (lab::ret32() | 1u);
    p[1] = lab::ret32();
    p[2] = lab::ret32();
}
uint32_t __fastcall fa_V18(void* self, void*, uint32_t* p) {
    lab::rec(18, self);
    fill12(p, (lab::ret32() & 3) == 0);
    return lab::ret32();
}
uint32_t __cdecl fa_H20(uint32_t eaxIn, void* ecxIn, uint32_t* p) {
    lab::rec(20, ecxIn, eaxIn);
    fill12(p, (lab::ret32() % 3) == 0);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void fa_M20() {
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push eax
        call fa_H20
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl fa_H3(uint32_t eaxIn, void* ecxIn) {
    lab::rec(3, ecxIn, eaxIn);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void fa_M3() {
    __asm {
        push ecx
        push eax
        call fa_H3
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x0048FA90, 115, FUN_0048fa90) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0048FA90;
    lab::MockVT vtC, vtE;
    vtC.set(18, (void*)&fa_V18);
    vtC.set(20, (void*)&fa_M20);
    vtC.set(3, (void*)&fa_M3);
    vtE.set(127, (void*)&lab::MockU32<127, uint32_t>::fn);
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);
    cm.sites({0x0048FACC});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t cont[0x40];
    alignas(16) uint8_t eng0[0x40], eng1[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(cont, sizeof cont);
    sc.add(eng0, sizeof eng0);
    sc.add(eng1, sizeof eng1);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, cont, sizeof cont);
        lab::fill(c.rng, eng0, sizeof eng0);
        lab::fill(c.rng, eng1, sizeof eng1);
        sys.fill(c.rng);
        lab::putp(cont, 0, vtC.slot);
        lab::putp(eng0, 0, vtE.slot);
        lab::putp(eng1, 0, vtE.slot);
        lab::putp(self, 0x76, cont);
        lab::g_retPtrs = {nullptr, eng0, eng1, eng0};
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0048fa90(self, nullptr); });
    }
}
