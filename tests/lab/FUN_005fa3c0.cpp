// Differential test: FUN_005fa3c0 (0x005FA3C0) against the original code.
// this gets a mock vtable (slot 16, no args); fmt tags: bit 31 set or clear, low bits 0x11 (divisor zero or not), 0x1000 or random;
// the owner at this+8 holds the factory object at +0x8061 (slot 1, pops 4: logs all four, returns 0 a quarter of the time, else the
// decoder block) and a dword at +0x802D; the decoder's slot 2 (pops 1) is a naked pass-through mock that returns its entry EAX half of
// the time (bits 8..31 of the result then show whether the reimplementation entered it with the vtable pointer).
// The null-handler block 0x005FA534..0x005FA54A is unreachable (cov_waiver, see the source header).
#include "lab.h"
#include "../../src/engine/FUN_005fa3c0.cpp"

namespace {
uint8_t* FUN_005fa3c0_dec;
uint32_t __fastcall FUN_005fa3c0_MFactory(void* self, void*, uint32_t a, uint32_t b, uint32_t c2, uint32_t d) {
    lab::rec(1u, self, a, b, c2, d);
    const uint32_t r = lab::ret32();
    return (r & 3u) ? static_cast<uint32_t>(reinterpret_cast<uintptr_t>(FUN_005fa3c0_dec)) : 0u;
}
uint32_t __cdecl FUN_005fa3c0_H2(void* ecxv, uint32_t arg, uint32_t eaxIn) {
    lab::rec(2u, ecxv, arg);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;
    return lab::ret32();
}
__declspec(naked) void FUN_005fa3c0_M2() {   // __thiscall(arg), RET 4
    __asm {
        push eax
        push dword ptr [esp + 8]
        push ecx
        call FUN_005fa3c0_H2
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x005FA3C0, 403, FUN_005fa3c0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint8_t*, uint32_t);
    const Fn original = (Fn)0x005FA3C0;
    static uint8_t self[0x40A0];
    static uint8_t owner[0x8070];
    alignas(16) uint8_t fmt[0x30];
    alignas(16) uint8_t factory[0x10];
    alignas(16) uint8_t dec[0x50];
    FUN_005fa3c0_dec = dec;
    lab::MockVT svt;
    svt.set(16, (void*)&lab::MockU32<16>::fn);
    lab::MockVT fvt;
    fvt.set(1, (void*)&FUN_005fa3c0_MFactory);
    lab::MockVT dvt;
    dvt.set(2, (void*)&FUN_005fa3c0_M2);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(owner, sizeof owner);
    sc.add(fmt, sizeof fmt);
    sc.add(factory, sizeof factory);
    sc.add(dec, sizeof dec);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, owner, 0x100);
        lab::fill(c.rng, owner + 0x8000, 0x70);
        lab::fill(c.rng, fmt, sizeof fmt);
        lab::fill(c.rng, factory, sizeof factory);
        lab::fill(c.rng, dec, sizeof dec);
        lab::putp(self, 0, svt.slot);
        lab::putp(self, 8, owner);
        lab::putp(owner, 0x8061, factory);
        lab::putp(factory, 0, fvt.slot);
        lab::putp(dec, 0, dvt.slot);
        const uint32_t sel = c.rng.u32();
        uint32_t tag = c.rng.u32() & 0x7FFFFFFFu;
        switch ((sel >> 2) & 3) {
        case 0: tag = 0x11; break;
        case 1: tag = 0x1000; break;
        default: break;
        }
        if (sel & 1) tag |= 0x80000000u;
        lab::put32(fmt, 8, tag);
        if ((sel & 0x30) == 0) lab::put32(fmt, 0x28, 0u);
        const uint32_t src = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, fmt, src); },
                  [&] { return h2::impl::FUN_005fa3c0(self, nullptr, fmt, src); });
    }
}
