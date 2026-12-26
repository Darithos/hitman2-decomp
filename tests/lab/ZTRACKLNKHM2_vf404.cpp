// Differential test: ZTRACKLNKHM2_vf404 (0x0050BFA0) against the original code, called through lab::EaxThunk (entry EAX = K). EAX is compared in full on every path:
//   flag 0x10 already set       : (K & ~0xFF) | (arg & 0xFF)   (or the vf375 result when the arg byte is 0)
//   flag clear (first call)     : (result of 0x004FE9F0 & ~0xFF) | (arg & 0xFF)   (or vf375's)
// Global fixture: 0x006A8C64 (lab::SysIf) whose engine object holds at +0xAE0 a mock object; its vtable slot 0 (RET 8) is a naked EAX pass-through that sometimes returns its entry EAX and
// sometimes swaps the vtable pointer of the object for a second table (the second slot-0 call reads the vtable pointer again). 0x004FE9F0 (ECX = this, EDX = id r2, six stack args, RET 0x18) is
// mocked and logs ECX, EDX and all six arguments. Slot 375 of this (RET 4) is a naked EAX pass-through.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "sysif.h"
#include "../../src/engine/ZTRACKLNKHM2_vf404.cpp"

namespace {
void* g_alt = nullptr;
uint32_t Out(uint32_t eaxIn) {
    switch (lab::ret32() % 5) {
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
uint32_t __cdecl HV2(void* ecxv, uint32_t eaxIn, uint32_t /*edxIn*/, uint32_t id, uint32_t a, uint32_t b) {
    lab::rec(id, ecxv, a, b);
    if (id == 1000 && lab::ret32() % 3 == 0) lab::putp(ecxv, 0, g_alt);
    return Out(eaxIn);
}
__declspec(naked) void M375() { __asm { push dword ptr [esp + 4]
                                       push 375
                                       push edx
                                       push eax
                                       push ecx
                                       call HV1
                                       add  esp, 20
                                       ret  4 } }
__declspec(naked) void M0a() { __asm { push dword ptr [esp + 8]
                                      push dword ptr [esp + 8]
                                      push 1000
                                      push edx
                                      push eax
                                      push ecx
                                      call HV2
                                      add  esp, 24
                                      ret  8 } }
__declspec(naked) void M0b() { __asm { push dword ptr [esp + 8]
                                      push dword ptr [esp + 8]
                                      push 2000
                                      push edx
                                      push eax
                                      push ecx
                                      call HV2
                                      add  esp, 24
                                      ret  8 } }
uint32_t __fastcall M4FE9F0(void* self, uint32_t edx, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f) {
    lab::rec(0x004FE9F0, self, edx, a, b, c, d, e, f);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0050BFA0, 133, ZTRACKLNKHM2_vf404) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x0050BFA0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x004FE9F0, (void*)&M4FE9F0);
    cm.sites({0x0050C006});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x800];
    alignas(16) uint8_t objE[0x40];
    lab::MockVT vtS, vtA, vtB;
    vtS.set(375, (void*)&M375);
    vtA.set(0, (void*)&M0a);
    vtB.set(0, (void*)&M0b);
    g_alt = vtB.slot;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objE, sizeof objE);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objE, sizeof objE);
        sys.fill(c.rng);
        lab::putp(self, 0, vtS.slot);
        lab::putp(objE, 0, vtA.slot);
        lab::putp(sys.engine, 0xAE0, objE);
        self[0x7A3] = (self[0x7A3] & 0xEF) | (c.rng.coin() ? 0x10 : 0x00);             // flag 0x10: already registered?
        uint32_t flag = c.rng.u32();
        switch (c.rng.below(4)) {
            case 0: flag = 0; break;                                                   // vf375(0) is called
            case 1: flag &= 0xFFFFFF00u; break;                                        // only the low byte decides (upper bytes non-zero)
            default: break;
        }
        const uint32_t k = c.rng.u32();                                                // the caller's EAX on entry
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flag); }, [&] { return h2::impl::ZTRACKLNKHM2_vf404(self, k, flag); });
    }
}
