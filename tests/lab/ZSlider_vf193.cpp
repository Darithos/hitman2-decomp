// Differential test: ZSlider_vf193 (0x004C3470) against the original code, with a mock slot that logs the float step and sometimes moves this->0xB4 (no NaN inputs, see canonF); the helper at 0x00486160 runs as original code in both versions.
// The full EAX is compared. The original enters slot 210 with EAX = the raw dword [this+0xB4] (read before the call) and ends with the helper's `xor al,al`, so the result is
// (the EAX slot 210 leaves & 0xFFFFFF00). The real slot-210 method (0x004C3590) can return without writing all of EAX (its `x == 0` exit is `fnstsw ax ... ret 4`, bits 16..31 stay the caller's),
// so the slot-210 mock is a NAKED pass-through that logs the EAX it is entered with and then either returns with EAX untouched (a bare ret), writes only AL, writes only AX (like
// `fnstsw ax`) or writes all of EAX. A reimplementation that does not enter the slot with EAX = t fails both the call log and the full-EAX compare.
#include "lab.h"
#include "../../src/engine/ZSlider_vf193.cpp"

namespace {
float canonF(lab::Rng& r) {
    static const uint32_t k[] = {0x00000000, 0x80000000, 0x3F800000, 0xBF800000, 0x00000001, 0x7F7FFFFF, 0xFF7FFFFF, 0x7F800000, 0xFF800000, 0x40000000, 0x3F000000, 0x00800000};
    if (r.below(3) == 0) { float f; const uint32_t v = k[r.below(sizeof k / sizeof k[0])]; memcpy(&f, &v, 4); return f; }
    return r.f(-100.0f, 100.0f);
}
uint8_t* g_self = nullptr;
// slot 210 logs the float it gets (as raw bits) and the EAX it is entered with, and sometimes moves this->0xB4 (a finite float), so the second phase has to use the changed value;
// it then returns EAX the way the real method can (see the header).
uint32_t __cdecl H210(void* self, uint32_t eaxIn, uint32_t fbits) {
    lab::rec(210, self, fbits, eaxIn);
    if (lab::ret32() & 1) lab::putF(g_self, 0xB4, lab::retF());
    switch (lab::ret32() & 3) {
    case 0: return eaxIn;                                                      // returns without writing EAX
    case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);            // writes only AL
    case 2: return (eaxIn & 0xFFFF0000u) | (lab::ret32() & 0xFFFFu);          // writes only AX (fnstsw ax)
    default: return lab::ret32();                                              // writes all of EAX
    }
}
__declspec(naked) void Slot210() {          // __thiscall, one stack argument (a float), RET 4: calls H210(ecx, eax, argBits) and returns its result in EAX
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H210
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x004C3470, 87, ZSlider_vf193) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*);
    const Fn original = (Fn)0x004C3470;
    lab::MockVT vt;
    vt.set(210, (void*)&Slot210);
    alignas(16) uint8_t self[0x100], p[0x10];
    g_self = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(p, sizeof p);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, p, sizeof p);
        lab::putp(self, 0, vt.slot);
        const bool ordinary = c.rng.below(3) != 0;
        lab::putF(p, 0, ordinary ? c.rng.f(-100.0f, 100.0f) : canonF(c.rng));
        lab::putF(self, 0xE4, ordinary ? c.rng.f(-100.0f, 100.0f) : canonF(c.rng));
        lab::putF(self, 0xB4, ordinary ? c.rng.f(-100.0f, 100.0f) : canonF(c.rng));
        lab::putF(self, 0xB8, ordinary ? c.rng.f(0.5f, 10.0f) : canonF(c.rng));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, p); }, [&] { return h2::impl::ZSlider_vf193(self, nullptr, p); });
    }
}
