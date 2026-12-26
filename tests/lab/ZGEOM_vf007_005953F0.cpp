// Differential test: ZGEOM_vf007_005953F0 (0x005953F0) against the original code: a bare `jmp 0x00561DB0` (TAIL CALL; ECX and EAX untouched, no stack arguments).
// The jmp site (the function's first byte) is rewired to a NAKED pass-through mock of the callee that sometimes returns its ENTRY EAX unchanged (the chain ends in
// 0x0043BC70, which can return without writing EAX): the original then returns the caller's EAX, so the function takes it as `entryEax` (original called through
// lab::EaxThunk with the same random K) and the full EAX is compared. The mock logs `this` (ECX must be passed through unchanged).
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/ZGEOM_vf007_005953F0.cpp"

namespace {
uint32_t __cdecl H(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x00561DB0, ecxv);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;                                                         // returns without writing EAX
    if (r & 2) return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);                // writes AL only
    return lab::ret32();
}
__declspec(naked) void M() {          // __thiscall(ecx), RET 0: H(ecx, eax)
    __asm {
        push eax
        push ecx
        call H
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x005953F0, 5, ZGEOM_vf007_005953F0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x005953F0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00561DB0, (void*)&M);
    cm.sites({0x005953F0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        void* const obj = (c.rng.below(4) == 0) ? (void*)self : (void*)(uintptr_t)c.rng.u32();    // `this` is never dereferenced: any value must be forwarded
        const uint32_t k = c.rng.u32();                                                  // the caller's EAX on entry
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(obj); }, [&] { return h2::impl::ZGEOM_vf007_005953F0(obj, k); });
    }
}
