// Differential test: ZLIST_vf131 (0x00445300) against the original code, with mock vtables for this and the helper at this->0x18.
//
// EAX at the calls (review fix, eax audit): the original calls this.vf134(value, 0) with EAX = this's vtable pointer and then helper.vf15(value) with EAX = the vf134 RESULT (nothing
// writes EAX in between), and returns vf15's EAX. Real methods of both slots can return without writing EAX (a bare `ret`, `xor al,al` ...), which hands the caller's EAX back. Both
// slot mocks are NAKED pass-through stubs (the EAX at the call is handed to a handler): about one call in four they return WITHOUT touching EAX, one in four write only AL, the rest
// return a full scripted EAX. The full 32-bit EAX is compared, so a plain C++ call (EAX = whatever the compiler held) is detected, and so is a wrong EAX hand-over between the calls.
// The slot-134 mock also sometimes repoints this->0x18 at a second helper (its slot 15 logs a different id): the original re-reads this->0x18 after the first call.
#include "lab.h"
#include "../../src/engine/ZLIST_vf131.cpp"

namespace {
uint8_t* g_self = nullptr;
uint8_t* g_helperB = nullptr;

// What a real method that may leave EAX alone returns: the caller's EAX (bare ret), the caller's EAX with only AL replaced, or a fully written value.
uint32_t leakOr(uint32_t eaxIn) {
    const uint32_t r = lab::ret32();
    switch (r & 3) {
    case 0: return eaxIn;
    case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
    default: return lab::ret32();
    }
}
uint32_t __cdecl H134(void* self, uint32_t eaxIn, const uint32_t* a) {
    lab::rec(134, self, a[0], a[1]);
    if (lab::ret32() & 1) lab::putp(g_self, 0x18, g_helperB);
    return leakOr(eaxIn);
}
uint32_t __cdecl H15(uint32_t slot, void* self, uint32_t eaxIn, const uint32_t* a) { lab::rec(slot, self, a[0]); return leakOr(eaxIn); }
__declspec(naked) void M134() {            // RET 8: (value, 0)
    __asm {
        lea  edx, [esp + 4]
        push edx
        push eax
        push ecx
        call H134
        add  esp, 12
        ret  8
    }
}
__declspec(naked) void M15A() {            // RET 4: (value)
    __asm {
        lea  edx, [esp + 4]
        push edx
        push eax
        push ecx
        push 15
        call H15
        add  esp, 16
        ret  4
    }
}
__declspec(naked) void M15B() {            // RET 4: (value)
    __asm {
        lea  edx, [esp + 4]
        push edx
        push eax
        push ecx
        push 0x10F
        call H15
        add  esp, 16
        ret  4
    }
}
} // namespace

LAB_TEST(0x00445300, 40, ZLIST_vf131) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);            // EAX = 0 without a helper, else the result of the helper's vf15
    const Fn original = (Fn)0x00445300;
    lab::MockVT vtThis, vtHelperA, vtHelperB;
    vtThis.set(134, (void*)&M134);
    vtHelperA.set(15, (void*)&M15A);
    vtHelperB.set(15, (void*)&M15B);
    alignas(16) uint8_t self[0x40], helperA[0x40], helperB[0x40];
    g_self = self;
    g_helperB = helperB;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(helperA, sizeof helperA);
    sc.add(helperB, sizeof helperB);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, helperA, sizeof helperA);
        lab::fill(c.rng, helperB, sizeof helperB);
        lab::putp(self, 0, vtThis.slot);
        lab::putp(helperA, 0, vtHelperA.slot);
        lab::putp(helperB, 0, vtHelperB.slot);
        lab::putp(self, 0x18, (c.rng.below(4) == 0) ? nullptr : helperA);
        const uint32_t v = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, v); }, [&] { return h2::impl::ZLIST_vf131(self, nullptr, v); });
    }
}
