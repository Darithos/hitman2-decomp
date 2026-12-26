// Differential test: ZTRACKLNKHM2_vf412 (0x0050ABC0) against the original code. Global fixture: 0x006A8C64 (lab::SysIf). 0x00424330 is mocked (0 about half of the time).
// this has a mock vtable: slot 239 (RET 4) and slot 271 (RET 8) are naked EAX pass-throughs that, like real methods may, sometimes return their ENTRY EAX unchanged or only write AL, so the
// full EAX (upper bits kept, AL = 1) proves the preloads (EAX = the 0x00424330 result at slot 239, EAX = the vtable pointer at slot 271). Slot 239 sometimes swaps the vtable pointer of this
// for a second table whose slot 271 has another log id: the original reads the vtable pointer again before the second call and so must the reimplementation.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZTRACKLNKHM2_vf412.cpp"

namespace {
void* g_alt = nullptr;
uint32_t Out(uint32_t eaxIn, uint32_t special) {
    switch (lab::ret32() % 7) {
        case 0: return eaxIn;                                                        // returns without writing EAX
        case 1: return eaxIn & 0xFFFFFF00u;                                          // only AL written (0)
        case 2: return (eaxIn & 0xFFFFFF00u) | (1u + lab::ret32() % 255u);           // only AL written (non-zero)
        case 3: return lab::ret32();
        case 4: return 0u;
        default: return special;
    }
}
uint32_t __cdecl HV1(void* ecxv, uint32_t eaxIn, uint32_t /*edxIn*/, uint32_t id, uint32_t a) {
    lab::rec(id, ecxv, a);
    if (id == 239 && lab::ret32() % 3 == 0) lab::putp(ecxv, 0, g_alt);
    return Out(eaxIn, 0);
}
uint32_t __cdecl HV2(void* ecxv, uint32_t eaxIn, uint32_t /*edxIn*/, uint32_t id, uint32_t a, uint32_t b) {
    lab::rec(id, ecxv, a, b);
    return Out(eaxIn, 0);
}
__declspec(naked) void M239() { __asm { push dword ptr [esp + 4]
                                       push 239
                                       push edx
                                       push eax
                                       push ecx
                                       call HV1
                                       add  esp, 20
                                       ret  4 } }
__declspec(naked) void M271() { __asm { push dword ptr [esp + 8]
                                       push dword ptr [esp + 8]
                                       push 271
                                       push edx
                                       push eax
                                       push ecx
                                       call HV2
                                       add  esp, 24
                                       ret  8 } }
__declspec(naked) void M271b() { __asm { push dword ptr [esp + 8]
                                        push dword ptr [esp + 8]
                                        push 2271
                                        push edx
                                        push eax
                                        push ecx
                                        call HV2
                                        add  esp, 24
                                        ret  8 } }
} // namespace

LAB_TEST(0x0050ABC0, 72, ZTRACKLNKHM2_vf412) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0050ABC0;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockZ<0x00424330, uint32_t>::fn);                   // __thiscall, 1 stack arg; 0 half of the time
    cm.sites({0x0050ABD4});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::MockVT vt, vtAlt;
    vt.set(239, (void*)&M239);
    vt.set(271, (void*)&M271);
    vtAlt.set(239, (void*)&M239);
    vtAlt.set(271, (void*)&M271b);
    g_alt = vtAlt.slot;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        lab::putp(self, 0, vt.slot);
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::ZTRACKLNKHM2_vf412(self, nullptr, a); });
    }
}
