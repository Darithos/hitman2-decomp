// Differential test: ZWINOBJSPRITEHOLDER_vf002 (0x005ADF40) against the original code (`r = vf11(a1); return r ? r + 4 : vf1(a1)`).
//  * slot 11 (+0x2C) and slot 1 (+4) of `this` are NAKED RET 4 pass-throughs that log ECX, the argument and their ENTRY EAX (slot 1 also EDX = the vtable): slot 11 returns 0 (a third
//    of the time: the fall-through), its entry EAX (= the vtable pointer, non-zero) or a random value, and sometimes overwrites this's vtable pointer with the other vtable: the original
//    re-reads the vtable before the slot-1 call; slot 1 returns its entry EAX (= 0 in the original) or a random value, so the full EAX only matches if EAX = 0 at that call;
//  * two vtables alternate; r + 4 wraps for r near 0xFFFFFFFC.
#include "lab.h"
#include "../../src/ui/ZWINOBJSPRITEHOLDER_vf002.cpp"

namespace {
uint8_t* g_self = nullptr;
void* g_vtA = nullptr;
void* g_vtB = nullptr;
uint32_t __cdecl H11(void* ecxv, uint32_t eaxIn, uint32_t a1) {
    lab::rec(11u, ecxv, a1, eaxIn);
    const uint32_t r = lab::ret32();
    if (r & 0x100) lab::putp(g_self, 0, (r & 0x200) ? g_vtA : g_vtB);
    switch (r & 3) {
        case 0: return 0;
        case 1: return eaxIn;
        default: { const uint32_t v = lab::ret32(); return (r & 4) ? 0xFFFFFFFCu + (v & 7u) : v; }
    }
}
__declspec(naked) void M11() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H11
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl H1(void* ecxv, uint32_t eaxIn, uint32_t edxv, uint32_t a1) {
    lab::rec(1u, ecxv, a1, eaxIn, edxv);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void M1() {
    __asm {
        push dword ptr [esp + 4]
        push edx
        push eax
        push ecx
        call H1
        add  esp, 16
        ret  4
    }
}
} // namespace

LAB_TEST(0x005ADF40, 39, ZWINOBJSPRITEHOLDER_vf002) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005ADF40;
    lab::MockVT vtA, vtB;
    vtA.set(11, (void*)&M11);
    vtA.set(1, (void*)&M1);
    vtB.set(11, (void*)&M11);
    vtB.set(1, (void*)&M1);
    g_vtA = vtA.slot;
    g_vtB = vtB.slot;
    alignas(16) uint8_t self[0x40];
    g_self = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, (i & 1) ? g_vtA : g_vtB);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::ZWINOBJSPRITEHOLDER_vf002(self, nullptr, a1); });
    }
}
