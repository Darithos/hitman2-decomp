// Differential test: ZHM2StickCam_DeactivateCamera (0x004F4850) against the original code. 0x004EA0B0 (__thiscall, RET 0) is mocked. The object at g_pSysInterface+0x1704 is a mock object whose vtable slots are NAKED mocks that, like real
// callees, sometimes return WITHOUT writing EAX, sometimes write only AL, sometimes all of EAX (the entry EAX is logged as well, so a missing preload in the reimplementation shows up in the
// call log). g_pSysInterface is the lab::SysIf fixture (declared global pointer). The final EAX is compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZHM2StickCam_DeactivateCamera.cpp"

namespace {
uint32_t PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;                                                     // returns without writing EAX
        case 1: { const uint32_t x = lab::ret32(); return (eaxIn & 0xFFFFFF00u) | ((x % 3 == 0) ? 0u : (x & 0xFFu)); }   // only AL written
        default: { const uint32_t x = lab::ret32(); return (x % 3 == 0) ? 0u : x; }                                    // all of EAX written
    }
}
uint32_t __cdecl H1(uint32_t slot, uint32_t eaxIn, void* self, uint32_t a) {
    lab::rec(slot, self, a, eaxIn);
    return PartialEax(eaxIn);
}
uint32_t __cdecl H3(uint32_t slot, uint32_t eaxIn, void* self, uint32_t a, uint32_t b, uint32_t d) {
    lab::rec(slot, self, a, b, d, eaxIn);
    return PartialEax(eaxIn);
}
__declspec(naked) void M5() { __asm { push dword ptr [esp + 4]
                                      push ecx
                                      push eax
                                      push 5
                                      call H1
                                      add  esp, 16
                                      ret  4 } }
__declspec(naked) void M27() { __asm { push dword ptr [esp + 4]
                                       push ecx
                                       push eax
                                       push 27
                                       call H1
                                       add  esp, 16
                                       ret  4 } }
__declspec(naked) void M3() { __asm { push dword ptr [esp + 12]
                                      push dword ptr [esp + 12]
                                      push dword ptr [esp + 12]
                                      push ecx
                                      push eax
                                      push 3
                                      call H3
                                      add  esp, 24
                                      ret  12 } }
} // namespace

LAB_TEST(0x004F4850, 27, ZHM2StickCam_DeactivateCamera) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004F4850;
    lab::CallMocks cm;
    cm.mock(0x004EA0B0, (void*)&lab::MockU32<0x004EA0B0>::fn);          // __thiscall, RET 0
    cm.sites({0x004F4850});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(27, (void*)&M27);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t obj[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        sys.fill(c.rng);
        lab::putp(obj, 0, vt.slot);
        lab::putp(sys.blk, 0x1704, obj);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZHM2StickCam_DeactivateCamera(self, nullptr); });
    }
}
