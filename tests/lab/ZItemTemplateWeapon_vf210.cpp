// Differential test: ZItemTemplateWeapon_vf210 (0x004757A0) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf). The direct call 0x00424330 is mocked and returns a
// mock object R (or null); R->0xC points at a flags block whose dword at +0x23 is tested against 0x100000; R's vtable slot 144 (RET 8) is a naked EAX pass-through that returns its entry EAX (= R),
// 0 or another valid object; that object's slot 144 is a naked pass-through that returns its entry EAX unchanged / only AL written / a random full EAX / 0: the full EAX proves the preload
// of ECX/EAX/EDX like the original for both virtual calls.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/weapons/ZItemTemplateWeapon_vf210.cpp"

namespace {
uint8_t* g_objE = nullptr;
uint32_t __cdecl HVa(void* ecxv, uint32_t eaxIn, uint32_t edxIn, uint32_t a1, uint32_t a2) {     // first call: the result is tested and dereferenced -> entry EAX / 0 / a valid object
    lab::rec(144, ecxv, a1, a2, edxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return 0u;
        default: return (uint32_t)(uintptr_t)g_objE;
    }
}
uint32_t __cdecl HVb(void* ecxv, uint32_t eaxIn, uint32_t edxIn, uint32_t a1, uint32_t a2) {     // last call: any EAX
    lab::rec(1144, ecxv, a1, a2, edxIn);
    const uint32_t r = lab::ret32();
    switch (r % 4) {
        case 0: return eaxIn;                                                  // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);         // only AL written
        case 2: return 0u;
        default: return lab::ret32();
    }
}
// __thiscall(ecx, 2 stack args), RET 8: HV(ecx, eax, edx, a1, a2)
__declspec(naked) void MVa() {
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push edx
        push eax
        push ecx
        call HVa
        add  esp, 20
        ret  8
    }
}
__declspec(naked) void MVb() {
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push edx
        push eax
        push ecx
        call HVb
        add  esp, 20
        ret  8
    }
}
} // namespace

LAB_TEST(0x004757A0, 84, ZItemTemplateWeapon_vf210) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004757A0;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);        // __thiscall, 1 stack arg, returns a pointer to a mock object (or null)
    cm.sites({0x004757B3});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x120];
    alignas(16) uint8_t objR0[0x40], objR1[0x40], objE[0x40], fl0[0x60], fl1[0x60], flE[0x60];
    g_objE = objE;
    lab::MockVT vtR, vtE;
    vtR.set(144, (void*)&MVa);
    vtE.set(144, (void*)&MVb);
    lab::g_retPtrs = {nullptr, objR0, objR1, objR0, objR1};
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objR0, sizeof objR0); sc.add(objR1, sizeof objR1); sc.add(objE, sizeof objE);
    sc.add(fl0, sizeof fl0); sc.add(fl1, sizeof fl1); sc.add(flE, sizeof flE);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objR0, sizeof objR0); lab::fill(c.rng, objR1, sizeof objR1); lab::fill(c.rng, objE, sizeof objE);
        lab::fill(c.rng, fl0, sizeof fl0); lab::fill(c.rng, fl1, sizeof fl1); lab::fill(c.rng, flE, sizeof flE);
        sys.fill(c.rng);
        lab::putp(objR0, 0, vtR.slot); lab::putp(objR1, 0, vtR.slot); lab::putp(objE, 0, vtE.slot);
        lab::putp(objR0, 0xC, fl0); lab::putp(objR1, 0xC, fl1); lab::putp(objE, 0xC, flE);
        // the flag bit 0x100000 of the dword at +0x23 (set most of the time; also the neighbouring bits)
        const uint32_t f0 = lab::get32(fl0, 0x23), f1 = lab::get32(fl1, 0x23);
        lab::put32(fl0, 0x23, c.rng.below(4) ? (f0 | 0x100000u) : (f0 & ~0x100000u));
        lab::put32(fl1, 0x23, c.rng.below(4) ? (f1 | 0x100000u) : (f1 & ~0x100000u));
        if (c.rng.below(8) == 0) { lab::put32(fl0, 0x23, 0x00100000u); lab::put32(fl1, 0x23, 0xFFEFFFFFu); }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZItemTemplateWeapon_vf210(self, nullptr); });
    }
}
