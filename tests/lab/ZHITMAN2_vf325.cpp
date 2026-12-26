// Differential test: ZHITMAN2_vf325 (0x0051F560) against the original code. Lab v2 + global fixture 0x006A8C64 (g_pSysInterface, tests/lab/sysif.h). Full EAX compared.
//   a1 == 0 in half of the cases (the lookup path), else straight to 0x0045F510.
//   0x00422270 GetSceneCom(ECX = sys+0x98) -> the mock object `com`;  com slot 34 (0x0068F910, &out) RET 8: logs the string address and writes a random dword through `out` (in the original: its own a1 stack slot)
//   0x00424330 (sys+0x98, out) -> a mock object or null;  obj slot 58 (0x0068F904) RET 4: NAKED pass-through mock: returns its ENTRY EAX (= obj) unchanged, another mock object, or 0
//   slot 50 (no args) on whatever slot 58 returned;  0x0045F510 (this, a1, a2) RET 8 -> random full EAX (the original must pass the ORIGINAL a1, not the value written to the slot)
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/player/ZHITMAN2_vf325.cpp"

namespace {
uint32_t __fastcall S34(void* self, void*, const void* name, uint32_t* out) {
    lab::rec(34, self, name);
    *out = lab::ret32();
    return lab::ret32();
}
uint8_t* g_objB = nullptr;
uint8_t* g_com = nullptr;
uint8_t* g_objA = nullptr;
uint32_t __fastcall M422270(void* self, void*) { lab::rec(0x00422270, self); return (uint32_t)(uintptr_t)g_com; }
uint32_t __fastcall M424330(void* self, void*, uint32_t id) {
    lab::rec(0x00424330, self, id);
    return (lab::ret32() & 3) ? (uint32_t)(uintptr_t)g_objA : 0u;           // an object, or null
}
uint32_t __cdecl H58(void* ecxv, uint32_t eaxIn, uint32_t arg) {
    lab::rec(58, ecxv, arg);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;                                                  // returns without writing EAX
        case 1: return (uint32_t)(uintptr_t)g_objB;
        default: return 0u;
    }
}
__declspec(naked) void M58() {                                                 // __thiscall, 1 stack arg (RET 4): H58(ecx, eax, arg)
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H58
        add  esp, 12
        ret  4
    }
}
}

LAB_TEST(0x0051F560, 124, ZHITMAN2_vf325) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0051F560;
    lab::MockVT vtCom, vtA, vtB;
    vtCom.set(34, (void*)&S34);
    vtA.set(58, (void*)&M58);
    vtA.set(50, (void*)&lab::MockU32<50>::fn);
    vtB.set(50, (void*)&lab::MockU32<50>::fn);
    lab::CallMocks cm;
    cm.mock(0x00422270, (void*)&M422270);
    cm.mock(0x00424330, (void*)&M424330);
    cm.mock(0x0045F510, (void*)&lab::MockU32<0x0045F510, uint32_t, uint32_t>::fn);
    cm.sites({0x0051F577, 0x0051F5A4, 0x0051F5D2});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t com[0x40];
    alignas(16) uint8_t objA[0x40];
    alignas(16) uint8_t objB[0x40];
    g_objB = objB; g_com = com; g_objA = objA;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(com, sizeof com);
    sc.add(objA, sizeof objA);
    sc.add(objB, sizeof objB);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, com, sizeof com);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objB, sizeof objB);
        sys.fill(c.rng);
        lab::putp(com, 0, vtCom.slot);
        lab::putp(objA, 0, vtA.slot);
        lab::putp(objB, 0, vtB.slot);
        const uint32_t a1 = c.rng.coin() ? 0u : c.rng.u32();
        const uint32_t a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::ZHITMAN2_vf325(self, nullptr, a1, a2); });
    }
}
