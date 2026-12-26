// Differential test: ZActionChamberItem_Execute (0x00485F40, __thiscall, no stack argument, plain RET, x87) against the original code.
//  * this+0xC -> object A (vtable vtA). Slot 4 (call [eax+0x10], EAX AT THE CALL = A's vtable pointer, no stack arg): NAKED pass-through mock that logs ECX and the entry EAX and returns
//    either a real object W (vtW) or its ENTRY EAX unchanged (= vtA.slot, so EBX is then "an object" whose dword 0 is vtA.slot[0] = a fake vtable): the full EAX the original keeps is thus compared.
//  * __ftol 0x005A145C (site 0x00485F67): NAKED mock that pops ST0 as a double, logs its exact bits (the FLD/FMUL chain at the live precision) and returns a scripted EAX k.
//  * slot 203 (call [edx+0x32C], ECX = EBX, EAX AT THE CALL = k, no stack arg): NAKED pass-through (logs ECX, entry EAX; returns the entry EAX, an AL patch of it, or random) -> the argument of
//  * 0x00485E50 (GetChamberAnim: thiscall, one stack argument, RET 4; mocked at site 0x00485F86 with MockU32, writes the full EAX): EAX of the function = (that result & 0xFFFFFF00) | 1.
//  * global 0x006A8C64 (g_pSysInterface, a pointer; [+0x38] is read AFTER the __ftol call; the lab::SysIf fixture).
// The `cmp edi,ecx ; jz` against the function's own pushed-ECX slot (a stack address) never holds for a heap object: only the not-equal path is driven. Run at FNLAB_PC=24 and 53.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZActionChamberItem_Execute.cpp"

namespace {
uint32_t __cdecl Hftol(uint32_t lo, uint32_t hi) {
    lab::rec(0x005A145Cu, nullptr, lo, hi);
    return lab::ret32();
}
__declspec(naked) void Mftol() {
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
void* g_objW = nullptr;
uint32_t __cdecl H4(void* self, uint32_t eaxIn) {
    lab::rec(4, self);
    lab::g_env.log.push_back(eaxIn);
    return (lab::ret32() & 1) ? eaxIn : (uint32_t)(uintptr_t)g_objW;
}
__declspec(naked) void M4() { __asm push eax __asm push ecx __asm call H4 __asm add esp, 8 __asm ret }
uint32_t __cdecl H203(void* self, uint32_t eaxIn) {
    lab::rec(203, self);
    lab::g_env.log.push_back(eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M203() { __asm push eax __asm push ecx __asm call H203 __asm add esp, 8 __asm ret }
} // namespace

LAB_TEST(0x00485F40, 85, ZActionChamberItem_Execute) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00485F40;
    lab::CallMocks cm;
    cm.mock(0x005A145C, (void*)&Mftol);
    cm.mock(0x00485E50, (void*)&lab::MockU32<0x00485E50, uint32_t>::fn);
    cm.sites({0x00485F67, 0x00485F86});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtA, vtW, vtFake;
    vtA.set(4, (void*)&M4);
    vtA.slot[0] = vtFake.slot;                    // when EBX = vtA.slot (the entry EAX handed back), [EBX] is this fake vtable
    vtW.set(203, (void*)&M203);
    vtFake.set(203, (void*)&M203);
    alignas(16) uint8_t self[0x40], objA[0x40], objW[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objA, sizeof objA);
    sc.add(objW, sizeof objW);
    sys.declare(sc);
    g_objW = objW;
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objW, sizeof objW);
        sys.fill(c.rng);
        lab::putp(self, 0x0C, objA);
        lab::putp(objA, 0, vtA.slot);
        lab::putp(objW, 0, vtW.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZActionChamberItem_Execute(self, nullptr); });
    }
    g_objW = nullptr;
}
