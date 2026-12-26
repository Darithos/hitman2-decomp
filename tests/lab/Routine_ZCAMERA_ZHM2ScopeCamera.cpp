// Differential test: Routine_ZCAMERA_ZHM2ScopeCamera (0x004F31A0) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, tests/lab/sysif.h) whose engine object holds at +4 a
// receiver object with a mock vtable; its slot 17 (vtable +0x44, one stack arg) is a NAKED mock that sometimes returns its ENTRY EAX unchanged (or only AL changed), as real
// callees may, so the reimplementation must preload EAX = receiver like the original. The direct call 0x004F31D0 is mocked.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/Routine_ZCAMERA_ZHM2ScopeCamera.cpp"

namespace {
uint32_t __cdecl HSlot17(void* ecxv, uint32_t eaxIn, uint32_t arg) {
    lab::rec(17, ecxv, arg);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
    case 0:
    case 1: return eaxIn;                                                  // returns without writing EAX
    case 2: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);         // writes only AL
    default: return lab::ret32();                                          // full EAX
    }
}
__declspec(naked) void MSlot17() {                                         // __thiscall(ecx, 1 stack arg), RET 4: HSlot17(ecx, eax, arg)
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call HSlot17
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x004F31A0, 36, Routine_ZCAMERA_ZHM2ScopeCamera) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004F31A0;
    lab::CallMocks cm;
    cm.mock(0x004F31D0, (void*)&lab::MockU32<0x004F31D0>::fn);               // __thiscall, no stack args
    cm.sites({0x004F31BB});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t recv[0x40];
    lab::SysIf sys;
    lab::MockVT vtR;
    vtR.set(17, (void*)&MSlot17);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(recv, sizeof recv);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, recv, sizeof recv);
        sys.fill(c.rng);
        lab::putp(recv, 0, vtR.slot);
        lab::putp(sys.engine, 4, recv);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::Routine_ZCAMERA_ZHM2ScopeCamera(self, nullptr); });
    }
}
