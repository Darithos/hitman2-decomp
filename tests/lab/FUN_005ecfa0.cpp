// Differential test: FUN_005ecfa0 (0x005ECFA0): for i in 0..count-1 (signed): r = this.vf34(arr[i]); EAX = r, or the CALLER's EAX when count <= 0 (never written on that path).
//  * slot 34 of `this` (the real targets are 0x0047E340 = `ret 4`) is a NAKED EAX pass-through mock with RET 4 that logs ECX, the entry EAX (the original enters with EAX = [this], the
//    vtable pointer) and the argument and returns its ENTRY EAX unchanged half of the time, a partial EAX or a random one otherwise: a reimplementation without the preload thunk fails;
//  * the original is entered through lab::EaxThunk with a random EAX (passed as `entryEax`); counts -2..6, so the empty path returns the entry EAX in full.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005ecfa0.cpp"

namespace {
uint32_t __cdecl H34(void* ecxv, uint32_t eaxIn, uint32_t a) {
    lab::rec(34, ecxv, eaxIn, a);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0:
        case 1: return eaxIn;
        case 2: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M34() {                  // __thiscall, one stack argument popped by the callee (RET 4)
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H34
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x005ECFA0, 47, FUN_005ecfa0) {
    typedef uint32_t(__thiscall * Fn)(void*, const uint32_t*, int32_t);
    lab::EaxThunk th(0x005ECFA0);
    const Fn original = th.as<Fn>();
    lab::MockVT vt;
    vt.set(34, (void*)&M34);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint32_t arr[8];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arr, sizeof arr);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        for (auto& v : arr) v = c.rng.u32();
        const int32_t n = (int32_t)c.rng.below(9) - 2;                                           // -2..6
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arr, n); }, [&] { return h2::impl::FUN_005ecfa0(self, k, arr, n); });
    }
}
