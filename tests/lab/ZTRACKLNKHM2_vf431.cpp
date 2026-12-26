// Differential test: ZTRACKLNKHM2_vf431 (0x0050CAC0) against the original code. Global fixture: 0x006A8C64 (lab::SysIf, read twice by the function). 0x00424330 is mocked: its FIRST call
// returns one of two mock objects (the original dereferences it unchecked), the SECOND returns 0, a mock object or a random value (it is only passed on). The objects' vf115 (RET 4,
// AL tested) and vf130 (RET 4) are naked EAX pass-throughs that sometimes return their entry EAX unchanged / write only AL, so the full EAX proves the preloads
// (slot 115: EAX = the vtable pointer; slot 130: EAX = the vf115 result).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZTRACKLNKHM2_vf431.cpp"

namespace {
void* g_obj[2] = {nullptr, nullptr};
uint32_t Out(uint32_t eaxIn) {
    switch (lab::ret32() % 6) {
        case 0: return eaxIn;
        case 1: return eaxIn & 0xFFFFFF00u;
        case 2: return (eaxIn & 0xFFFFFF00u) | (1u + lab::ret32() % 255u);
        case 3: return 0u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl HV1(void* ecxv, uint32_t eaxIn, uint32_t /*edxIn*/, uint32_t id, uint32_t a) {
    lab::rec(id, ecxv, a);
    return Out(eaxIn);
}
__declspec(naked) void M115() { __asm { push dword ptr [esp + 4]
                                       push 115
                                       push edx
                                       push eax
                                       push ecx
                                       call HV1
                                       add  esp, 20
                                       ret  4 } }
__declspec(naked) void M130() { __asm { push dword ptr [esp + 4]
                                       push 130
                                       push edx
                                       push eax
                                       push ecx
                                       call HV1
                                       add  esp, 20
                                       ret  4 } }
uint32_t __fastcall M424330(void* self, void*, uint32_t a) {
    const bool first = lab::g_env.log.empty();                                         // the first mock call of a run
    lab::rec(0x00424330, self, a);
    const uint32_t r = lab::ret32();
    if (first) return (uint32_t)(uintptr_t)g_obj[r & 1];
    switch (r % 4) {
        case 0: return 0u;
        case 1: return (uint32_t)(uintptr_t)g_obj[(r >> 8) & 1];
        default: return lab::ret32();
    }
}
} // namespace

LAB_TEST(0x0050CAC0, 95, ZTRACKLNKHM2_vf431) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0050CAC0;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&M424330);
    cm.sites({0x0050CAD6, 0x0050CAEE});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t objA[0x80];
    alignas(16) uint8_t objB[0x80];
    g_obj[0] = objA;
    g_obj[1] = objB;
    lab::MockVT vt;
    vt.set(115, (void*)&M115);
    vt.set(130, (void*)&M130);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objA, sizeof objA);
    sc.add(objB, sizeof objB);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objB, sizeof objB);
        sys.fill(c.rng);
        lab::putp(objA, 0, vt.slot);
        lab::putp(objB, 0, vt.slot);
        const uint32_t a = c.rng.below(5) == 0 ? 0u : c.rng.u32();
        const uint32_t b = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b); }, [&] { return h2::impl::ZTRACKLNKHM2_vf431(self, nullptr, a, b); });
    }
}
