// Differential test: ZGEOM_vf031 (0x0043D150) against the original code: `mov ecx,[ecx+8] ; jmp 0x005BC840` (a TAIL CALL, EAX untouched by the thunk).
// The callee (returns early without writing EAX when [this+0x50] is 0) is mocked by a NAKED
// pass-through that, like the real one, sometimes returns its ENTRY EAX unchanged: the original returns the caller's EAX then, so the function takes it as `entryEax`
// (the original is called through lab::EaxThunk with the same random K) and the full EAX is compared. A reimplementation that calls the callee with a plain call returns
// the compiler's EAX instead and fails. The mock logs `this` (= the dword at this+8) and the argument.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/ZGEOM_vf031.cpp"

namespace {
uint32_t __cdecl H(void* ecxv, uint32_t eaxIn, uint32_t a) {
    lab::rec(0x005BC840, ecxv, a);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;                                                         // returns without writing EAX
    if (r & 4) return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);                // writes AL only
    return lab::ret32();
}
__declspec(naked) void M() {          // __thiscall(ecx; a), RET 4: H(ecx, eax, a)
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x0043D150, 8, ZGEOM_vf031) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    lab::EaxThunk th(0x0043D150);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x005BC840, (void*)&M);
    cm.sites({0x0043D153});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t vec[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(vec, sizeof vec);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, vec, sizeof vec);
        const uint32_t pa = c.rng.u32();
        void* const arg = (void*)(uintptr_t)pa;
        const uint32_t k = c.rng.u32();                                                  // the caller's EAX on entry
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::ZGEOM_vf031(self, k, arg); });
    }
}
