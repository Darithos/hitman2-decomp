// Differential test: ZWINDOWS_vf175 (0x004BD670) against the original code (per-frame key auto-repeat timers for 262 keys).
//  * g_pSysInterface (0x006A8C64) is the SysIf fixture: the 256 keyboard-state bytes at sys+0x808+5*i are random (bit 7 decides "pressed"); the input device at sys+0x1704 is a mock
//    object whose slot 14 (0x38, 2 stack args) is a NAKED mock that writes only AL (logs ECX, the entry EAX, the key code);
//  * the six key codes live in the .data table 0x0068ADF8 (6 dwords, stride 8), declared as a global (randomised, compared);
//  * the timers this->0x1D8[0..261] are drawn from the .rdata constants the code compares against (C1 = [0x63B7F0], C2 = [0x64FF3C]), values just above/below them, NaNs (quiet and
//    signalling), infinities and random floats, so equal / greater / less / unordered all happen; sys->0x2C (the step) is a random or special float;
//  * this->slot176 (0x2C0, four stack dwords: code, index, 0, this->0x64) is a logging mock; the final float values of all timers are compared as bytes.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/ui/ZWINDOWS_vf175.cpp"

namespace {
uint32_t __cdecl H14(void* ecxv, uint32_t eaxIn, uint32_t key, uint32_t zero) {
    lab::rec(14u, ecxv, eaxIn, key, zero);
    const uint32_t r = lab::ret32();
    return (eaxIn & 0xFFFFFF00u) | ((r & 3) == 0 ? 0u : ((r >> 8) | 1u) & 0xFFu);
}
__declspec(naked) void Mock14() {           // __thiscall, RET 8; writes only AL
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call H14
        add  esp, 16
        ret  8
    }
}
uint32_t pickF(lab::Rng& r, float c1, float c2) {
    uint32_t u;
    switch (r.below(14)) {
        case 0: case 1: case 2: memcpy(&u, &c1, 4); return u;
        case 3: case 4: memcpy(&u, &c2, 4); return u;
        case 5: { float f = c2 + (float)(r.below(100) + 1) * 0.001f; memcpy(&u, &f, 4); return u; }
        case 6: { float f = c2 - (float)(r.below(100) + 1) * 0.001f; memcpy(&u, &f, 4); return u; }
        case 7: return lab::specialF32(r);
        case 8: return 0x7FC00000u | r.below(0x1000);
        case 9: return 0x7F800001u + r.below(0x1000);
        case 10: return 0xFF800000u;
        case 11: { float f = c2 * 3.0f + 5.0f; memcpy(&u, &f, 4); return u; }
        default: return r.u32();
    }
}
} // namespace

LAB_TEST(0x004BD670, 339, ZWINDOWS_vf175) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004BD670;
    const float c1 = *(const float*)0x0063B7F0;
    const float c2 = *(const float*)0x0064FF3C;
    lab::MockVT selfVt, devVt;
    selfVt.set(176, (void*)&lab::MockU32<176, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    devVt.set(14, (void*)&Mock14);
    alignas(16) uint8_t self[0x600];
    alignas(16) uint8_t dev[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(dev, sizeof dev);
    sc.global(0x0068ADF8, 0x30);
    sys.declare(sc);
    for (int i = 0; i < 400; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, dev, sizeof dev);
        sys.fill(c.rng);
        sc.randomizeGlobals(c.rng);
        lab::putp(self, 0, selfVt.slot);
        lab::putp(dev, 0, devVt.slot);
        lab::putp(sys.blk, 0x1704, dev);
        for (int k = 0; k < 262; ++k) lab::put32(self, 0x1D8 + 4 * k, pickF(c.rng, c1, c2));
        lab::put32(sys.blk, 0x2C, c.rng.below(3) == 0 ? lab::specialF32(c.rng) : pickF(c.rng, c1, c2));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZWINDOWS_vf175(self, nullptr); });
    }
}
