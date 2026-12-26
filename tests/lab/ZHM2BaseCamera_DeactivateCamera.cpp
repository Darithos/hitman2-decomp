// Differential test: ZHM2BaseCamera_DeactivateCamera (0x004EA0B0). __thiscall, no stack argument, plain RET. Slot 23 of this (TWO stack arguments, MockU32, result dead) is driven; 0x00422270
// (__thiscall, no stack argument, RET; sites 0x004EA0CF / 0x004EA0F5) returns one of two fake engine-state objects (random per call); their slot 22 (THREE stack arguments: the address of a global, a
// field, 3) is a NAKED pass-through mock that logs ECX, the arguments and the entry EAX and returns the entry EAX unchanged / only AL replaced / random. g_pSysInterface (0x006A8C64) is a pointer
// fixture (lab::SysIf; the original reads it twice). this+0x84 (byte) is cleared; EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZHM2BaseCamera_DeactivateCamera.cpp"

namespace {
alignas(16) uint8_t g_o1[0x40], g_o2[0x40];
void* __fastcall d0_Get(void* self, void*) { lab::rec(0x00422270, self); return (lab::ret32() & 1) ? static_cast<void*>(g_o1) : static_cast<void*>(g_o2); }
uint32_t __cdecl d0_H(uint32_t eaxIn, void* ecxIn, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(22, ecxIn, a1, a2, a3, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void d0_M22() { __asm { push dword ptr [esp + 12]
                                          push dword ptr [esp + 12]
                                          push dword ptr [esp + 12]
                                          push ecx
                                          push eax
                                          call d0_H
                                          add  esp, 20
                                          ret  12 } }
} // namespace

LAB_TEST(0x004EA0B0, 97, ZHM2BaseCamera_DeactivateCamera) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004EA0B0;
    lab::CallMocks cm;
    cm.mock(0x00422270, (void*)&d0_Get);
    cm.sites({0x004EA0CF, 0x004EA0F5});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT tvt, ovt;
    tvt.set(23, (void*)&lab::MockU32<23, uint32_t, uint32_t>::fn);
    ovt.set(22, (void*)&d0_M22);
    alignas(16) uint8_t self[0x180];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(g_o1, sizeof g_o1);
    sc.add(g_o2, sizeof g_o2);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, g_o1, sizeof g_o1);
        lab::fill(c.rng, g_o2, sizeof g_o2);
        sys.fill(c.rng);
        lab::putp(self, 0, tvt.slot);
        lab::putp(g_o1, 0, ovt.slot);
        lab::putp(g_o2, 0, ovt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZHM2BaseCamera_DeactivateCamera(self, nullptr); });
    }
}
