// Differential test: ZSNDOBJ_vf005 (0x00454C40) against the original code. Lab v2: the three direct callees are mocked (all __thiscall, RET 4 = one stack dword):
//   0x0043BBF0 (this = sound object, arg = stream): AL = 0 / 1 / other non-zero / AL = 0 with non-zero upper bits (only AL may be tested); random upper EAX bits
//   0x0042BDC0 (this = stream, arg = int)  and  0x0042BE00 (this = stream, arg = bool as a zero-extended byte): random full EAX.
// The mocks sometimes rewrite the sound object's +0x1C / +0x20 (via a global pointer) so the test shows that the fields are read AFTER the previous call, not before.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZSNDOBJ_vf005.cpp"

namespace {
uint8_t* g_snd_ZSNDOBJ_vf005 = nullptr;
uint32_t __fastcall ZSNDOBJ_vf005_M43BBF0(void* self, void*, uint32_t sg) {
    lab::rec(0x0043BBF0, self, sg);
    if (lab::ret32() & 1) lab::put32(g_snd_ZSNDOBJ_vf005, 0x1C, lab::ret32());    // the base write may change fields that are read afterwards
    if (lab::ret32() & 1) lab::put32(g_snd_ZSNDOBJ_vf005, 0x20, lab::ret32());
    const uint32_t r = lab::ret32();
    switch (lab::ret32() & 3) {
        case 0: return r & 0xFFFFFF00u;                      // AL = 0 (upper bits random, usually non-zero): the early exit returns exactly this
        case 1: return (r & 0xFFFFFF00u) | 1u;               // the real callee's value shape
        case 2: return r | 2u;                               // AL = other non-zero
        default: return (r & 0xFFFFFF00u) | (1u << 8);       // AL = 0, bits 8..31 non-zero: a full-EAX test would wrongly continue
    }
}
uint32_t __fastcall ZSNDOBJ_vf005_M42BDC0(void* self, void*, uint32_t v) {
    lab::rec(0x0042BDC0, self, v);
    if (lab::ret32() & 1) lab::put32(g_snd_ZSNDOBJ_vf005, 0x20, lab::ret32());    // the byte at +0x20 is read after this call
    return lab::ret32();                                                          // ignored by the original (overwritten by the next call)
}
uint32_t __fastcall ZSNDOBJ_vf005_M42BE00(void* self, void*, uint32_t v) {
    lab::rec(0x0042BE00, self, v);
    return lab::ret32();                                                          // full random EAX: the original keeps bits 8..31 and sets AL = 1
}
}

LAB_TEST(0x00454C40, 54, ZSNDOBJ_vf005) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                   // RET 4; EAX = the full register
    const Fn original = (Fn)0x00454C40;
    lab::CallMocks cm;
    cm.mock(0x0043BBF0, (void*)&ZSNDOBJ_vf005_M43BBF0);
    cm.mock(0x0042BDC0, (void*)&ZSNDOBJ_vf005_M42BDC0);
    cm.mock(0x0042BE00, (void*)&ZSNDOBJ_vf005_M42BE00);
    cm.sites({0x00454C49, 0x00454C5D, 0x00454C6A});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t snd[0x40];
    alignas(16) uint8_t sgb[2][0x20];                                  // two different stream objects: the pointer is only ever passed on as `this` of the mocks
    lab::Scene sc;
    sc.add(snd, sizeof snd);
    sc.add(sgb[0], sizeof sgb[0]);
    sc.add(sgb[1], sizeof sgb[1]);
    g_snd_ZSNDOBJ_vf005 = snd;
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, snd, sizeof snd);
        lab::fill(c.rng, sgb[0], sizeof sgb[0]);
        lab::fill(c.rng, sgb[1], sizeof sgb[1]);
        switch (i & 7) {                                               // the byte at +0x20 is zero-extended; the neighbouring bytes must not leak in
            case 0: lab::put32(snd, 0x20, 0xFFFFFF00u); break;
            case 1: lab::put32(snd, 0x20, 0x000000FFu); break;
            case 2: lab::put32(snd, 0x20, 0xFFFFFF80u); break;
            case 3: lab::put32(snd, 0x20, 0x00000001u); break;
            default: break;
        }
        void* const sg = sgb[c.rng.u32() & 1];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(snd, sg); }, [&] { return h2::impl::ZSNDOBJ_vf005(snd, nullptr, sg); });
    }
    g_snd_ZSNDOBJ_vf005 = nullptr;
}
