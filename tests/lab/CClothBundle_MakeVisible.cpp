// Differential test: CClothBundle_MakeVisible (0x004CBC00, __thiscall, no stack argument, plain RET) against the original code. Mocks:
//  * virtual slots of the geometry object [this+0x6E] (a MockVT): slot 12 (no argument) and slot 48 (one argument), scripted results;
//  * direct: 0x005BBD20 (site 4CBC14) and 0x005BEEF0 (4CBC21): __thiscall on [[this+0x6E]+8], one stack argument, RET 4; 0x005BBFA0 (4CBC3D): two stack arguments, RET 8;
//    0x00424310 (4CBC5B): __thiscall on the engine object, ONE stack argument (RET 4 through its tail jump), MockU32;
//    0x0049DB40 (4CBC70): ECX = geometry object, EDX = [this+0x7C], six stack arguments, RET 0x18: a NAKED pass-through that logs everything incl. the entry EAX (= the result of 0x00424310) and sometimes
//    returns without writing EAX / writes only AL / all of EAX. The full EAX of the function is compared.
// g_pSysInterface (0x006A8C64) comes from the ready-made fixture (sysif.h).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/CClothBundle_MakeVisible.cpp"

namespace {
uint32_t __cdecl stf_mv_H9DB40(uint32_t eaxIn, void* ecxv, uint32_t edxv, uint32_t s0, uint32_t s1, uint32_t s2, uint32_t s3, uint32_t s4, uint32_t s5) {
    lab::rec(0x0049DB40, ecxv, edxv, s0, s1, s2, s3, s4, s5, eaxIn);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void stf_mv_M9DB40() {         // ECX, EDX inputs + six stack arguments, RET 0x18
    __asm {
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push edx
        push ecx
        push eax
        call stf_mv_H9DB40
        add  esp, 36
        ret  24
    }
}
} // namespace

LAB_TEST(0x004CBC00, 120, CClothBundle_MakeVisible) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004CBC00;
    lab::CallMocks cm;
    cm.mock(0x005BBD20, (void*)&lab::MockU32<0x005BBD20, uint32_t>::fn);
    cm.mock(0x005BEEF0, (void*)&lab::MockU32<0x005BEEF0, uint32_t>::fn);
    cm.mock(0x005BBFA0, (void*)&lab::MockU32<0x005BBFA0, uint32_t, uint32_t>::fn);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.mock(0x0049DB40, (void*)&stf_mv_M9DB40);
    cm.sites({0x004CBC14, 0x004CBC21, 0x004CBC3D, 0x004CBC5B, 0x004CBC70});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(12, (void*)&lab::MockU32<12>::fn);
    vt.set(48, (void*)&lab::MockU32<48, uint32_t>::fn);
    lab::SysIf sys;
    alignas(16) uint8_t self[0x100], geom[0x40], inner[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(geom, sizeof geom);
    sc.add(inner, sizeof inner);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, geom, sizeof geom);
        lab::fill(c.rng, inner, sizeof inner);
        sys.fill(c.rng);
        lab::putp(geom, 0, vt.slot);
        lab::putp(geom, 8, inner);
        lab::putp(self, 0x6E, geom);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::CClothBundle_MakeVisible(self, nullptr); });
    }
}
