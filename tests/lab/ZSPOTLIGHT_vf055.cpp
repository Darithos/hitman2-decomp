// Differential test: ZSPOTLIGHT_vf055 (0x00443040) against the original code. Global fixture: g_pSysInterface (sysif.h) -> +0x18A0 -> P -> +0x18 -> O (mock object, slot 23 = 0x5C,
// RET 8: fills the whole 0x40-byte frame with scripted random dwords and, on some iterations, rewrites this+0x14 (bits 1..31, bit 0 kept): the flags dword is RE-READ after the call).
// a1 is a mock object with slots 110 (0x1B8), 112 (0x1C0) and 111 (0x1BC, naked EAX pass-through, RET 0x10) so the full EAX proves the preload of ECX/EAX/EDX like the original.
// The early exit (this+0x14 bit 0 clear) returns the caller's EAX: the original is called through lab::EaxThunk with a random K, ours gets the same K as entryEax.
#include "lab.h"
#include "sysif.h"
#include "entry_eax.h"
#include "../../src/engine/ZSPOTLIGHT_vf055.cpp"

namespace {
uint8_t* g_self = nullptr;
bool g_rewrite = false;

uint32_t __fastcall M23(void* self, void*, uint32_t value, uint32_t frame) {          // __thiscall(value, frame), RET 8
    lab::rec(23, self, value);
    for (int i = 0; i < 16; ++i) reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(frame))[i] = lab::ret32();
    if (g_rewrite) lab::put32(g_self, 0x14, (lab::ret32() & 0xFFFFFFFEu) | 1u);
    return lab::ret32();
}
uint32_t __cdecl H111(void* self, uint32_t eaxIn, uint32_t edxIn, uint32_t a, uint32_t b, uint32_t c3, uint32_t d) {
    lab::rec(111, self, a, b, c3, d);
    lab::rec(0x1000 + 111, nullptr, edxIn);                                             // EDX = a1's vtable pointer in the original
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;                                                           // EAX untouched: the original returns frame[0x20]
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);                  // only AL written
        default: return lab::ret32();                                                   // full EAX
    }
}
__declspec(naked) void M111() {                                                         // __thiscall(a, b, c, d), RET 0x10: H111(ecx, eax, edx, a, b, c, d)
    __asm {
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push edx
        push eax
        push ecx
        call H111
        add  esp, 28
        ret  16
    }
}
} // namespace

LAB_TEST(0x00443040, 139, ZSPOTLIGHT_vf055) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t, uint32_t, uint32_t);      // RET 0x10
    lab::EaxThunk th(0x00443040);
    const Fn original = th.as<Fn>();
    lab::MockVT ovt, avt;
    ovt.set(0x5C / 4, (void*)&M23);
    avt.set(0x1B8 / 4, (void*)&lab::MockU32<0x1B8 / 4, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    avt.set(0x1C0 / 4, (void*)&lab::MockU32<0x1C0 / 4, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    avt.set(0x1BC / 4, (void*)&M111);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t X[0x80];                     // this->+8
    alignas(16) uint8_t P[0x40];                     // g_pSysInterface->+0x18A0
    alignas(16) uint8_t O[0x80];                     // P->+0x18
    alignas(16) uint8_t A[0x40];                     // the first argument (a1)
    g_self = self;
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
        const uint32_t fl = lab::get32(self, 0x14);
        switch (i % 4) {                              // bit 0 set / clear (early exit), with the other bits random or extreme
            case 0: lab::put32(self, 0x14, fl | 1u); break;
            case 1: lab::put32(self, 0x14, fl & ~1u); break;
            case 2: lab::put32(self, 0x14, 0xFFFFFFFFu); break;
            default: lab::put32(self, 0x14, (fl | 1u) & 0xFFFFFF01u); break;
        }
        g_rewrite = (i % 3) == 2;
        const uint32_t k = c.rng.u32();
        th.set(k);
        const uint32_t a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, A, a2, a3, a4); }, [&] { return h2::impl::ZSPOTLIGHT_vf055(self, k, A, a2, a3, a4); });
    }
}
