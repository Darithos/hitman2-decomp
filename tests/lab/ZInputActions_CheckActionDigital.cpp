// Differential test: ZInputActions_CheckActionDigital (0x00409200) against the original code, with mock vtable slots 14 (0x38, __thiscall RET 8, the real target 0x004092E0) and 31 (0x7C,
// __thiscall RET 4, the real target 0x00409470). Both are NAKED EAX pass-throughs (random AL, so the `test al,al` branch and the |value| > 0x40 compare are both driven, including the
// byte values 0x80 / 0x40 / 0x41 / 0xBF / 0xC0 which sit on the abs() boundary). The FULL EAX is compared.
#include "lab.h"
#include "../../src/engine/ZInputActions_CheckActionDigital.cpp"

namespace {
uint32_t g_forceAl = 0xFFFFFFFFu;                      // when not 0xFFFFFFFF: the AL slot 31 must return (boundary values)
uint32_t Leak(uint32_t eaxIn) {
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl H1(uint32_t id, void* self, uint32_t eaxIn, uint32_t a) {
    lab::rec(id, self, a);
    const uint32_t r = Leak(eaxIn);
    return (id == 31 && g_forceAl != 0xFFFFFFFFu) ? ((r & 0xFFFFFF00u) | g_forceAl) : r;
}
uint32_t __cdecl H2(uint32_t id, void* self, uint32_t eaxIn, uint32_t a, uint32_t b) {
    lab::rec(id, self, a, b);
    return Leak(eaxIn);
}
__declspec(naked) void M31() {          // __thiscall, one stack argument, RET 4
    __asm {
        push edx
        push dword ptr [esp + 8]
        push eax
        push ecx
        push 31
        call H1
        add  esp, 16
        pop  edx
        ret  4
    }
}
__declspec(naked) void M14() {          // __thiscall, two stack arguments, RET 8
    __asm {
        push edx
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push eax
        push ecx
        push 14
        call H2
        add  esp, 20
        pop  edx
        ret  8
    }
}
} // namespace

LAB_TEST(0x00409200, 57, ZInputActions_CheckActionDigital) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00409200;
    lab::MockVT vt;
    vt.set(14, (void*)&M14);
    vt.set(31, (void*)&M31);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    static const uint32_t kAl[] = {0x80, 0x7F, 0x40, 0x41, 0x3F, 0xBF, 0xC0, 0xC1, 0x00, 0x01, 0xFF};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        g_forceAl = c.rng.below(2) == 0 ? 0xFFFFFFFFu : kAl[c.rng.below(sizeof kAl / sizeof kAl[0])];
        const uint32_t a1 = c.rng.u32();
        const uint32_t a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::ZInputActions_CheckActionDigital(self, nullptr, (void*)(uintptr_t)a1, (void*)(uintptr_t)a2); });
    }
    g_forceAl = 0xFFFFFFFFu;
}
