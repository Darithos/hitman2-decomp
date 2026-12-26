// Differential test: FUN_00614ce0 (0x00614CE0) against the original code: `ecx=[this+0x17F]; push a0; push a1; call [0x00664474]; ret 8`. The .rdata dword 0x00664474 (holds 0x004DF4C0,
// a constant function pointer) is patched in the lab's private image with a NAKED thiscall mock (RET 8, two stack arguments, the arity of 0x004DF4C0's own `ret 8`) that logs ECX, both arguments
// (so the push order a1 first / a0 second is checked) and its entry EAX, and returns that EAX unchanged / with only AL replaced / random (so a missing EAX preload thunk shows). The
// slot is restored afterwards.
//   LIMIT: the real 0x004DF4C0 never runs here; only the dispatch (slot read, ECX, argument order and arity, EAX at the call, EAX returned) is compared.
#include "lab.h"
#include "../../src/engine/FUN_00614ce0.cpp"

namespace {
struct SlotPatch {
    uintptr_t slot; uint32_t old;
    SlotPatch(uintptr_t s, void* fn) : slot(s) {
        DWORD prot;
        VirtualProtect((void*)slot, 4, PAGE_EXECUTE_READWRITE, &prot);
        memcpy(&old, (void*)slot, 4);
        const uint32_t v = (uint32_t)(uintptr_t)fn;
        memcpy((void*)slot, &v, 4);
    }
    ~SlotPatch() { memcpy((void*)slot, &old, 4); }
};
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl H(uint32_t ecx, uint32_t eaxIn, uint32_t a, uint32_t b) {
    lab::rec(0x004DF4C0, (void*)ecx, a, b, eaxIn);
    return Leak(eaxIn);
}
__declspec(naked) void M() {        // __thiscall, two stack arguments, RET 8
    __asm {
        push dword ptr [esp + 8]    // b
        push dword ptr [esp + 8]    // a
        push eax
        push ecx
        call H
        add  esp, 16
        ret  8
    }
}
} // namespace

LAB_TEST(0x00614CE0, 25, FUN_00614ce0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00614CE0;
    SlotPatch patch(0x00664474, (void*)&M);
    alignas(16) uint8_t self[0x200], sub[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(sub, sizeof sub);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, sub, sizeof sub);
        lab::putp(self, 0x17F, sub);
        const uint32_t a0 = c.rng.u32(), a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a0, a1); }, [&] { return h2::impl::FUN_00614ce0(self, nullptr, a0, a1); });
    }
}
