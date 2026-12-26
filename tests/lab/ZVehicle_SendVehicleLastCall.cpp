// Differential test: ZVehicle_SendVehicleLastCall (0x00595DB0) against the original code. __thiscall, two stack arguments, RET 8. Global fixture g_pSysInterface (lab::SysIf); 0x00424310 (__thiscall on
// [sys+0x98], 1 arg, mocked at 0x00595DDB, full EAX); virtual slot 72 of `this` (3 stack args, RET 12, [vt+0x120]) is a NAKED EAX pass-through that logs ECX, the entry EAX (= a1), its arguments AND the
// four dwords of the 16-byte record it receives by pointer (compared by value: the record lives on each side's own stack), and returns the entry EAX / AL replaced / random (EAX compared in full).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/player/ZVehicle_SendVehicleLastCall.cpp"

namespace {
uint32_t __cdecl sri95db0_H(uint32_t eaxIn, void* ecxIn, uint32_t a1, uint32_t w, const uint32_t* rec) {
    lab::rec(72, ecxIn, a1, w, rec[0], rec[1], rec[2], rec[3], eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void sri95db0_M() { __asm { push dword ptr [esp + 12]
                                             push dword ptr [esp + 12]
                                             push dword ptr [esp + 12]
                                             push ecx
                                             push eax
                                             call sri95db0_H
                                             add  esp, 20
                                             ret  12 } }
} // namespace

LAB_TEST(0x00595DB0, 89, ZVehicle_SendVehicleLastCall) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00595DB0;
    lab::CallMocks cm;
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.sites({0x00595DDB});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(72, (void*)&sri95db0_M);                                    // [vt+0x120]
    alignas(16) uint8_t self[0x300];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        lab::putp(self, 0, vt.slot);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::ZVehicle_SendVehicleLastCall(self, nullptr, a1, a2); });
    }
}
