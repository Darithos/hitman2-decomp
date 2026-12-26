// Differential test: ZTRACKLNKHM2_vf432 (0x0050CB20) against the original code. Global fixture: 0x006A8C64 (lab::SysIf). 0x00424330 is mocked (always one of two mock objects: the original
// dereferences the result unchecked). The objects' vf115 (RET 4, AL tested) and vf131 (RET 8) are naked EAX pass-throughs that sometimes return their entry EAX unchanged / write only AL:
// the original returns the FULL vf115 result when its AL is 0 (EAX = obj when untouched) and the vf131 result otherwise (EAX = the vtable pointer when untouched).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZTRACKLNKHM2_vf432.cpp"

namespace {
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
uint32_t __cdecl HV2(void* ecxv, uint32_t eaxIn, uint32_t edxIn, uint32_t id, uint32_t a, uint32_t b) {
    lab::rec(id, ecxv, a, b, edxIn);                                                   // EDX = b at the call in the original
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
__declspec(naked) void M131() { __asm { push dword ptr [esp + 8]
                                       push dword ptr [esp + 8]
                                       push 131
                                       push edx
                                       push eax
                                       push ecx
                                       call HV2
                                       add  esp, 24
                                       ret  8 } }
} // namespace

LAB_TEST(0x0050CB20, 71, ZTRACKLNKHM2_vf432) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0050CB20;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);               // always a non-null mock object
    cm.sites({0x0050CB35});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t objA[0x80];
    alignas(16) uint8_t objB[0x80];
    lab::MockVT vt;
    vt.set(115, (void*)&M115);
    vt.set(131, (void*)&M131);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objA, sizeof objA);
    sc.add(objB, sizeof objB);
    sys.declare(sc);
    lab::g_retPtrs = {objA, objB};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objB, sizeof objB);
        sys.fill(c.rng);
        lab::putp(objA, 0, vt.slot);
        lab::putp(objB, 0, vt.slot);
        const uint32_t a = c.rng.below(5) == 0 ? 0u : c.rng.u32();
        const uint32_t b = c.rng.u32(), d = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b, d); }, [&] { return h2::impl::ZTRACKLNKHM2_vf432(self, nullptr, a, b, d); });
    }
    lab::g_retPtrs.clear();
}
