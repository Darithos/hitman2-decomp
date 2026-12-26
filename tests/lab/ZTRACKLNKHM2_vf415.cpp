// Differential test: ZTRACKLNKHM2_vf415 (0x0050B1F0) against the original code, called through lab::EaxThunk (entry EAX = K): when bit 3 of the byte at this+0x7A3 is clear the original
// returns K, otherwise the result of 0x0050A5F0. Global fixture: 0x006A8C64 (lab::SysIf), whose engine object holds at +0xAE0 a mock object. Its vtable slot 0 (RET 8, args = the addresses of
// two .data constants) is a naked EAX pass-through that sometimes returns its entry EAX (= the g_pSysInterface pointer), so the id passed to 0x0050A5F0 in EDX proves the preload.
// 0x0050A5F0 (a register-argument callee: ECX = this, EDX = id, plain RET) is mocked: it logs ECX and EDX and returns a random full EAX.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "sysif.h"
#include "../../src/engine/ZTRACKLNKHM2_vf415.cpp"

namespace {
uint32_t Out(uint32_t eaxIn) {
    switch (lab::ret32() % 5) {
        case 0: return eaxIn;
        case 1: return eaxIn & 0xFFFFFF00u;
        case 2: return (eaxIn & 0xFFFFFF00u) | (1u + lab::ret32() % 255u);
        case 3: return 0u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl HV2(void* ecxv, uint32_t eaxIn, uint32_t /*edxIn*/, uint32_t id, uint32_t a, uint32_t b) {
    lab::rec(id, ecxv, a, b);
    return Out(eaxIn);
}
__declspec(naked) void M0() { __asm { push dword ptr [esp + 8]
                                     push dword ptr [esp + 8]
                                     push 1000
                                     push edx
                                     push eax
                                     push ecx
                                     call HV2
                                     add  esp, 24
                                     ret  8 } }
uint32_t __fastcall M50A5F0(void* self, uint32_t edx) {                                  // ECX = this, EDX = the string id, no stack args
    lab::rec(0x0050A5F0, self, edx);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0050B1F0, 61, ZTRACKLNKHM2_vf415) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x0050B1F0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x0050A5F0, (void*)&M50A5F0);
    cm.sites({0x0050B21F});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x800];
    alignas(16) uint8_t objE[0x40];
    lab::MockVT vt;
    vt.set(0, (void*)&M0);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objE, sizeof objE);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objE, sizeof objE);
        sys.fill(c.rng);
        lab::putp(objE, 0, vt.slot);
        lab::putp(sys.engine, 0xAE0, objE);
        self[0x7A3] = (self[0x7A3] & 0xF7) | (c.rng.coin() ? 0x08 : 0x00);             // the flag the function tests
        const uint32_t k = c.rng.u32();                                                // the caller's EAX on entry
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZTRACKLNKHM2_vf415(self, k); });
    }
}
