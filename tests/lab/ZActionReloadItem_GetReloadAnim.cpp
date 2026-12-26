// Differential test: ZActionReloadItem_GetReloadAnim (0x00485950, __thiscall, one stack argument, RET 4) against the original code. The template's slot 196 (`call [vtable+0x310]`, no
// stack argument, plain RET) is a NAKED EAX pass-through mock that logs ECX and the entry EAX (= the template's vtable pointer) and returns: the entry EAX unchanged, a small type
// 0..9 (covering every jump-table entry and the `ja` default), or a random value; so a missing preload shows up in the call log. The animation fields +0x10..+0x20 are random with
// zeros driven into +0x14/+0x18/+0x1C/+0x20 (the `test eax,eax` fallback). EAX is compared in full.
#include "lab.h"
#include "../../src/engine/ZActionReloadItem_GetReloadAnim.cpp"

namespace {
uint32_t __cdecl H196(void* self, uint32_t eaxIn) {
    lab::rec(196, self, eaxIn);
    switch (lab::ret32() & 3) {
        case 0: return eaxIn;
        case 1: return lab::ret32() % 10u;
        case 2: return lab::ret32() % 8u;
        default: return lab::ret32();
    }
}
__declspec(naked) void M196() {               // __thiscall, no stack argument, plain RET
    __asm {
        push edx
        push eax
        push ecx
        call H196
        add  esp, 8
        pop  edx
        ret
    }
}
} // namespace

LAB_TEST(0x00485950, 56, ZActionReloadItem_GetReloadAnim) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00485950;
    lab::MockVT vt;
    vt.set(196, (void*)&M196);
    alignas(16) uint8_t self[0x40], tmpl[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(tmpl, sizeof tmpl);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, tmpl, sizeof tmpl);
        lab::putp(tmpl, 0, vt.slot);
        for (unsigned off = 0x14; off <= 0x20; off += 4)
            if (c.rng.below(3) == 0) lab::put32(self, off, 0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, tmpl); }, [&] { return h2::impl::ZActionReloadItem_GetReloadAnim(self, nullptr, tmpl); });
    }
}
