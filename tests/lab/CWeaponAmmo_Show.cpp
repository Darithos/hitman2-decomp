// Differential test: CWeaponAmmo_Show (0x00560EC0, RET 4). Direct call 0x00563540 (SetAmmoNum, __thiscall, RET 4, full EAX; sites 0x00560EE0 / 0x00560F01) is a normal mock. The two virtual calls
// (slot 22 = +0x58 with 1 stack arg, slot 23 = +0x5C with 2 stack args, read from the call operands) are NAKED pass-through mocks that log ECX, their entry EAX and the stack arguments and return
// the entry EAX unchanged / with only AL replaced / random, so the EAX preload (0x00563540's result resp. the vtable pointer) and the full result are checked. Drives show != 0 with this+0x76 == 0 / != 0
// and show == 0; the byte argument has random upper bytes (only the low byte is used).
#include "lab.h"
#include "callmock.h"
#include "../../src/weapons/CWeaponAmmo_Show.cpp"

namespace {
uint32_t __cdecl ws_H(uint32_t eaxIn, void* ecxIn, uint32_t a, uint32_t b, uint32_t id) {
    lab::rec(id, ecxIn, a, b, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void ws_M22() { __asm { push 22
                                          push 0
                                          push dword ptr [esp + 12]
                                          push ecx
                                          push eax
                                          call ws_H
                                          add  esp, 20
                                          ret  4 } }
__declspec(naked) void ws_M23() { __asm { push 23
                                          push dword ptr [esp + 12]
                                          push dword ptr [esp + 12]
                                          push ecx
                                          push eax
                                          call ws_H
                                          add  esp, 20
                                          ret  8 } }
} // namespace

LAB_TEST(0x00560EC0, 92, CWeaponAmmo_Show) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00560EC0;
    lab::MockVT vt;
    vt.set(22, (void*)&ws_M22);
    vt.set(23, (void*)&ws_M23);
    lab::CallMocks cm;
    cm.mock(0x00563540, (void*)&lab::MockU32<0x00563540, uint32_t>::fn);
    cm.sites({0x00560EE0, 0x00560F01});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x200];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        if (c.rng.below(4) == 0) lab::put32(self, 0x76, 0);
        uint32_t arg = c.rng.u32();
        switch (c.rng.below(3)) {
            case 0: arg &= 0xFFFFFF00u; break;          // show == 0 (upper bytes random)
            case 1: arg = (arg & 0xFFFFFF00u) | 1u; break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::CWeaponAmmo_Show(self, nullptr, arg); });
    }
}
