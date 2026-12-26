// Differential test: ZWaypointBeacon_ActivateBeacon (0x0050FF90) against the original code. Global fixture: g_pSysInterface (0x006A8C64) via lab::SysIf (the engine object at sys+0x98 is the ECX of
// the direct call 0x00424330, mocked: logs ECX and the argument, returns a pointer to an own object block). That object's slot 115 (+0x1CC, ONE stack argument 0x0800001A, RET 4) is a NAKED mock
// that logs its entry EAX (must be the object pointer) and sometimes returns it unchanged, sometimes writes only AL (zero and non-zero), sometimes a full EAX; the AL test picks the branch.
// 0x00404C80 (a bare `ret`: ECX = this, no stack argument) and 0x0050FFD0 (__thiscall, RET 4) are NAKED pass-through mocks that log ECX, their stack argument and entry EAX and sometimes return
// it unchanged, so the full EAX of both branches is compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/player/ZWaypointBeacon_ActivateBeacon.cpp"

namespace {
uint8_t* g_obj = nullptr;
uint32_t __fastcall M424330(void* ecx, void*, uint32_t a) {
    lab::rec(0x00424330, ecx, a);
    lab::ret32();                                                            // keep the script position independent of the object choice
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_obj));
}
uint32_t PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 4) {
        case 0: return eaxIn;                                                     // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);            // only AL written
        case 2: return (eaxIn & 0xFFFFFF00u);                                     // only AL written: zero
        default: return lab::ret32();                                             // full EAX
    }
}
uint32_t __cdecl H1(uint32_t id, uint32_t eaxIn, void* self, uint32_t a0) {
    lab::rec(id, self, a0, eaxIn);
    return PartialEax(eaxIn);
}
uint32_t __cdecl H0(uint32_t id, uint32_t eaxIn, void* self) {
    lab::rec(id, self, eaxIn);
    return PartialEax(eaxIn);
}
__declspec(naked) void M115() { __asm { push dword ptr [esp + 4]
                                        push ecx
                                        push eax
                                        push 115
                                        call H1
                                        add  esp, 16
                                        ret  4 } }
__declspec(naked) void M50FFD0() { __asm { push dword ptr [esp + 4]
                                           push ecx
                                           push eax
                                           push 0x0050FFD0
                                           call H1
                                           add  esp, 16
                                           ret  4 } }
__declspec(naked) void M404C80() { __asm { push ecx
                                           push eax
                                           push 0x00404C80
                                           call H0
                                           add  esp, 12
                                           ret } }
} // namespace

LAB_TEST(0x0050FF90, 64, ZWaypointBeacon_ActivateBeacon) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0050FF90;
    lab::SysIf sys;
    lab::MockVT vt;
    vt.set(115, (void*)&M115);
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&M424330);
    cm.mock(0x00404C80, (void*)&M404C80);
    cm.mock(0x0050FFD0, (void*)&M50FFD0);
    cm.sites({0x0050FFA4, 0x0050FFC2, 0x0050FFC8});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t obj[0x40];
    g_obj = obj;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vt.slot);
        sys.fill(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZWaypointBeacon_ActivateBeacon(self, nullptr); });
    }
}
