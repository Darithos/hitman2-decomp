// Differential test: ZItemWeapon_vf199 (0x00475BD0) against the original code, with mock vtables for the two virtual calls.
//
// The function returns a float in ST0, but the original also leaves a definite EAX (review fix, eax audit): EAX = the vtable pointer at the slot-203 call and EAX = ECX = p (the
// object slot 203 returned) at the slot-204 call, and the real callees leak it (the weapon template's slot 204 is `fld [ecx+0xC8] ; ret`, which never writes EAX). Both mocks are
// therefore NAKED pass-through stubs (the caller's EAX is handed to a handler): about one call in four they return WITHOUT touching EAX, (slot 204 only) one in four write only AL,
// the rest write a full scripted EAX; slot 204 always returns a scripted float in ST0. The original and ours are both called through a capture wrapper that stores the EAX they
// return with, and the full 32-bit EAX is compared in addition to the float. A leaked slot-203 result is the vtable pointer of `this`, which is then used as an object: slot 0 of
// that mock table holds the vtable of the second mock object, so the slot-204 call still lands on the mock (the chain is legal in both runs).
#include "lab.h"
#include "../../src/weapons/ZItemWeapon_vf199.cpp"

namespace {
uint32_t g_eaxCap = 0;
uint32_t g_e204 = 0;

// Calls fn (ecx = self, eax = k, no stack arguments, RET 0), stores the EAX it returns with, leaves the float in ST0.
__declspec(naked) float __stdcall CallCap(uintptr_t fn, void* self, uint32_t k) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        mov  g_eaxCap, eax
        ret  12
    }
}

// slot 203 (no stack arguments): returns a pointer to a mock object, or (one call in four) the caller's EAX = this's vtable pointer.
uint32_t __cdecl H203(void* self, uint32_t eaxIn) {
    lab::rec(203, self);
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) return eaxIn;
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(lab::retPtr()));
}
__declspec(naked) void M203() {
    __asm {
        push eax
        push ecx
        call H203
        add  esp, 8
        ret
    }
}
// slot 204 (no stack arguments): a float in ST0; EAX untouched / AL only / full.
float __cdecl H204(void* self, uint32_t eaxIn) {
    lab::rec(204, self);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
    case 0: g_e204 = eaxIn; break;
    case 1: g_e204 = (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu); break;
    default: g_e204 = lab::ret32(); break;
    }
    if (((r >> 2) & 7) == 0) {
        const uint32_t u = lab::specialF32q(lab::g_env.ret);
        float f;
        memcpy(&f, &u, 4);
        return f;
    }
    return lab::retF();
}
__declspec(naked) void M204() {
    __asm {
        push eax
        push ecx
        call H204
        add  esp, 8
        mov  eax, g_e204
        ret
    }
}
} // namespace

LAB_TEST(0x00475BD0, 29, ZItemWeapon_vf199) {
    const uintptr_t original = 0x00475BD0;
    const uintptr_t mine = reinterpret_cast<uintptr_t>(&h2::impl::ZItemWeapon_vf199);
    lab::MockVT vtSelf, vtOther;
    vtSelf.set(203, (void*)&M203);
    vtSelf.set(0, (void*)vtOther.slot);                           // used only when a leaked vtable pointer is treated as an object
    vtOther.set(204, (void*)&M204);
    alignas(16) uint8_t self[0x90], other[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(other, sizeof other);
    lab::g_retPtrs = {other};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, other, sizeof other);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(other, 0, vtOther.slot);
        if (c.rng.below(3) == 0) lab::put32(self, 0x82, lab::specialF32q(c.rng)); else lab::putF(self, 0x82, c.rng.f(-100.0f, 100.0f));
        lab::quietF32(self, 0x82);
        const uint32_t k = c.rng.u32();                           // the EAX both are entered with (neither may depend on it)
        uint32_t eaxO = 0, eaxM = 0;
        lab::Both(c, sc, c.rng.u32(),
                  [&] { const float r = CallCap(original, self, k); eaxO = g_eaxCap; return r; },
                  [&] { const float r = CallCap(mine, self, k); eaxM = g_eaxCap; return r; });
        c.eq32(eaxO, eaxM, "EAX at the RET");
    }
}
