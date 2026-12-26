// Differential test: Routine_ZGEOM_Action (0x0048AA70) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, sysif.h); sys->0x98 (the engine block) holds at +4 a
// mock object `obj`. Virtual slot 17 of obj (the call whose result is EAX) is a naked mock that sometimes returns its ENTRY EAX unchanged (= obj in the original) or writes only AL
// (callee-EAX); the direct call 0x0048ADD0 (ECX = the result) is mocked and logs its ECX.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/Routine_ZGEOM_Action.cpp"

namespace {
uint32_t __cdecl H17(void* ecxv, uint32_t eaxIn, uint32_t arg) {
    lab::rec(17, ecxv, arg);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;                                       // returns without writing EAX
    if (r & 2) return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFF);   // writes only AL
    return lab::ret32();
}
__declspec(naked) void M17() {                                     // __thiscall(ecx, 1 stack arg), RET 4: H17(ecx, eax, arg)
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H17
        add  esp, 12
        ret  4
    }
}
}

LAB_TEST(0x0048AA70, 36, Routine_ZGEOM_Action) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0048AA70;
    lab::CallMocks cm;
    cm.mock(0x0048ADD0, (void*)&lab::MockU32<0x0048ADD0>::fn);
    cm.sites({0x0048AA8B});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtObj;
    vtObj.set(17, (void*)&M17);
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t obj[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vtObj.slot);
        sys.fill(c.rng);
        lab::putp(sys.engine, 4, obj);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::Routine_ZGEOM_Action(self, nullptr); });
    }
}
