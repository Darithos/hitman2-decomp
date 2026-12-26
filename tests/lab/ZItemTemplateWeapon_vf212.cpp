// Differential test: ZItemTemplateWeapon_vf212 (0x00475840) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf; +0x98 = the helper object, only passed
// on). The direct call 0x00424330 is mocked (__thiscall, 1 arg; returns null / one of two mock objects). Each object has +0xC = a flag record whose dword at +0x23 holds the 0x100000
// bit (or not) and a vtable whose slot 144 (RET 8, args = 0x006874CC and 0) is a naked EAX pass-through that sometimes returns without writing EAX / writes only AL, so the full EAX
// proves the preload of ECX/EAX/EDX like the original. Both early exits (null object, flag clear) must give EAX = 0.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/weapons/ZItemTemplateWeapon_vf212.cpp"

namespace {
uint32_t __cdecl HV144(void* ecxv, uint32_t eaxIn, uint32_t edxIn, uint32_t a1, uint32_t a2) {
    lab::rec(144, ecxv, a1, a2, edxIn);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;                                                  // returns without writing EAX: the original's EAX = obj
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);         // only AL written
        default: return lab::ret32();                                          // full EAX written
    }
}
__declspec(naked) void MV144() {                                               // __thiscall(ecx, 2 stack args), RET 8: HV144(ecx, eax, edx, a1, a2)
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push edx
        push eax
        push ecx
        call HV144
        add  esp, 20
        ret  8
    }
}
} // namespace

LAB_TEST(0x00475840, 62, ZItemTemplateWeapon_vf212) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00475840;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);        // __thiscall, 1 stack arg, pointer result (null or a mock object)
    cm.sites({0x00475853});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x110];
    alignas(16) uint8_t objA[0x80];
    alignas(16) uint8_t objB[0x80];
    alignas(16) uint8_t infoA[0x40];
    alignas(16) uint8_t infoB[0x40];
    lab::MockVT vtA, vtB;
    vtA.set(144, (void*)&MV144);
    vtB.set(144, (void*)&MV144);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objA, sizeof objA);
    sc.add(objB, sizeof objB);
    sc.add(infoA, sizeof infoA);
    sc.add(infoB, sizeof infoB);
    sys.declare(sc);
    lab::g_retPtrs.assign({(void*)nullptr, (void*)objA, (void*)objB, (void*)objA, (void*)objB});
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objB, sizeof objB);
        lab::fill(c.rng, infoA, sizeof infoA);
        lab::fill(c.rng, infoB, sizeof infoB);
        sys.fill(c.rng);
        lab::putp(objA, 0, vtA.slot);
        lab::putp(objB, 0, vtB.slot);
        lab::putp(objA, 0xC, infoA);
        lab::putp(objB, 0xC, infoB);
        const uint32_t fa = lab::get32(infoA, 0x23), fb = lab::get32(infoB, 0x23);
        switch (c.rng.below(4)) {                                              // flag bit set / clear (and the neighbouring bits stay random)
            case 0: lab::put32(infoA, 0x23, fa | 0x100000u); lab::put32(infoB, 0x23, fb | 0x100000u); break;
            case 1: lab::put32(infoA, 0x23, fa & ~0x100000u); lab::put32(infoB, 0x23, fb & ~0x100000u); break;
            case 2: lab::put32(infoA, 0x23, fa | 0x100000u); lab::put32(infoB, 0x23, fb & ~0x100000u); break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZItemTemplateWeapon_vf212(self, nullptr); });
    }
    lab::g_retPtrs.clear();
}
