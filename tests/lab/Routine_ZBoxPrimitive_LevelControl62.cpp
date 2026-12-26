// Differential test: Routine_ZBoxPrimitive_LevelControl62 (0x00501390) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface) via tests/lab/sysif.h; the engine object at sys+0x98 holds a pointer to a mock
// object `objB` at +0x4 whose vtable slot 17 is a NAKED mock (__thiscall, 1 stack arg, RET 4) that logs (this, arg) and then, per case, writes all of EAX (random), writes only AL
// (keeps entry-EAX bits 8..31 = the object pointer), or returns without writing EAX at all (EAX = entry EAX = objB): the reimplementation must preload EAX like the original.
// The direct callee 0x005013C0 (__thiscall, no stack args, result unused) is mocked and logs its ECX = the virtual call's result.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/Routine_ZBoxPrimitive_LevelControl62.cpp"

namespace {
uint32_t __cdecl HRoutine_ZBoxPrimitive_LevelControl62(void* ecxv, uint32_t eaxIn, uint32_t arg) {
    lab::rec(0x44, ecxv, arg);
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) return eaxIn;                                       // returns without writing EAX
    if ((r & 3) == 1) return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);   // mov al, x
    return lab::ret32();                                                  // full EAX
}
__declspec(naked) void MRoutine_ZBoxPrimitive_LevelControl62() {                                       // __thiscall(ecx, 1 stack arg), RET 4: H(ecx, eax, arg)
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call HRoutine_ZBoxPrimitive_LevelControl62
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x00501390, 36, Routine_ZBoxPrimitive_LevelControl62) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00501390;
    lab::CallMocks cm;
    cm.mock(0x005013C0, (void*)&lab::MockU32<0x005013C0>::fn);
    cm.sites({0x005013AB});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtObj;
    vtObj.set(17, (void*)&MRoutine_ZBoxPrimitive_LevelControl62);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t objB[0x80];
    lab::SysIf sys;                                                       // g_pSysInterface fixture
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objB, sizeof objB);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objB, sizeof objB);
        sys.fill(c.rng);
        lab::putp(sys.engine, 4, objB);
        lab::putp(objB, 0, vtObj.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::Routine_ZBoxPrimitive_LevelControl62(self, nullptr); });
    }
}
