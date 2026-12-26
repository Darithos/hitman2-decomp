// Differential test: ZSPOTLIGHTSQUARE_vf055 (0x00443470) against the original code. Global fixture: g_pSysInterface (sysif.h) -> +0x18A0 -> P -> +0x18 -> O (mock object, slot 24 = 0x60,
// RET 8: fills the whole 0x44-byte frame with scripted dwords; frame[0x20] and frame[0x30] (the two floats the original moves with FLD/FSTP) get special float patterns: zeros, denormal,
// infinities, quiet and SIGNALLING NaNs, so the quieting of an SNaN by FLD/FSTP is compared bit for bit). a1 is a mock object with slot 113 (0x1C4, RET 0x14, logs its five arguments)
// and slot 114 (0x1C8, naked EAX pass-through, RET 0x14) so the full EAX proves the preload of ECX/EAX/EDX like the original. The early exit (this+0x14 bit 0 clear) returns the caller's
// EAX with AL replaced by the byte: the original is called through lab::EaxThunk with a random K, ours gets the same K as entryEax.
#include "lab.h"
#include "sysif.h"
#include "entry_eax.h"
#include "../../src/engine/ZSPOTLIGHTSQUARE_vf055.cpp"

namespace {
uint32_t __fastcall M24(void* self, void*, uint32_t value, uint32_t frame) {          // __thiscall(value, frame), RET 8
    lab::rec(24, self, value);
    uint32_t* f = reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(frame));
    for (int i = 0; i < 17; ++i) f[i] = lab::ret32();                                   // all 0x44 bytes of the callee's frame room
    f[0x20 / 4] = lab::specialF32(lab::g_env.ret);
    f[0x30 / 4] = lab::specialF32(lab::g_env.ret);
    return lab::ret32();
}
uint32_t __cdecl H114(void* self, uint32_t eaxIn, uint32_t edxIn, uint32_t a, uint32_t b, uint32_t c3, uint32_t d, uint32_t e) {
    lab::rec(114, self, a, b, c3, d, e);
    lab::rec(0x1000 + 114, nullptr, edxIn);                                             // EDX = a1's vtable pointer in the original
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;                                                           // EAX untouched: the original returns frame[0x2C]
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);                  // only AL written
        default: return lab::ret32();                                                   // full EAX
    }
}
__declspec(naked) void M114() {                                                         // __thiscall(a..e), RET 0x14: H114(ecx, eax, edx, a, b, c, d, e)
    __asm {
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push edx
        push eax
        push ecx
        call H114
        add  esp, 32
        ret  20
    }
}
__declspec(noinline) void clearX87() { __asm { fnclex } }
} // namespace

LAB_TEST(0x00443470, 155, ZSPOTLIGHTSQUARE_vf055) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t, uint32_t, uint32_t);      // RET 0x10
    lab::EaxThunk th(0x00443470);
    const Fn original = th.as<Fn>();
    lab::MockVT ovt, avt;
    ovt.set(0x60 / 4, (void*)&M24);
    avt.set(0x1C4 / 4, (void*)&lab::MockU32<0x1C4 / 4, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    avt.set(0x1C8 / 4, (void*)&M114);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t X[0x80];                     // this->+8
    alignas(16) uint8_t P[0x40];                     // g_pSysInterface->+0x18A0
    alignas(16) uint8_t O[0x80];                     // P->+0x18
    alignas(16) uint8_t A[0x40];                     // the first argument (a1)
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(X, sizeof X);
    sc.add(P, sizeof P);
    sc.add(O, sizeof O);
    sc.add(A, sizeof A);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, X, sizeof X);
        lab::fill(c.rng, P, sizeof P);
        lab::fill(c.rng, O, sizeof O);
        lab::fill(c.rng, A, sizeof A);
        sys.fill(c.rng);
        lab::putp(self, 8, X);
        lab::putp(sys.blk, 0x18A0, P);
        lab::putp(P, 0x18, O);
        lab::putp(O, 0, ovt.slot);
        lab::putp(A, 0, avt.slot);
        switch (i % 3) {                              // bit 0 clear (early exit, AL = the byte) in a third of the cases, else set
            case 0: self[0x14] &= 0xFE; break;
            default: self[0x14] |= 1; break;
        }
        const uint32_t k = c.rng.u32();
        th.set(k);
        const uint32_t a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { clearX87(); return original(self, A, a2, a3, a4); }, [&] { clearX87(); return h2::impl::ZSPOTLIGHTSQUARE_vf055(self, k, A, a2, a3, a4); });
    }
}
