// Differential test: ZActor_vf211 (0x004653B0) against the original code, including a source that overlaps the destination dwords.
//
// Both virtual callees are naked EAX pass-through mocks. The real targets can return WITHOUT writing all of EAX (slot 182 of the ZActor family is `mov al,[ecx+0x70] ; ret`),
// which hands the caller's EAX back; the full 32-bit EAX is compared. In the original:
//   slot 32  vf32(a1, src), RET 8:  EAX at the call = the vtable pointer (`mov eax,[esi]`)
//   slot 182 vf182(), plain RET:    EAX at the call = the result of the vf32 call
// and the function returns the vf182 EAX when AL != 0, so a mock result that kept the upper bytes of its entry EAX is visible in bits 8..31 of the return value. Each mock returns
// its entry EAX unchanged (no write) about a third of the time, writes only AL about a third of the time and writes all of EAX otherwise (AL = 0 about half of the time, so both
// branches of `test al,al` are taken after every kind of result). The reimplementation only agrees if it feeds EAX = vtable pointer to vf32 and EAX = vf32's result to vf182
// (naked thunks ZActor_vf211_CallEax2 / ZActor_vf211_CallEax0).
#include "lab.h"
#include "../../src/player/ZActor_vf211.cpp"

namespace {
uint32_t __cdecl H32(void* self, uint32_t eaxIn, uint32_t a1, const void* src) {
    lab::rec(32, self, a1, src);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;                                                                      // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | ((r & 4) ? (lab::ret32() & 0xFFu) : 0u);            // only AL written (zero about half of the time)
        default: { const uint32_t v = lab::ret32(); return (r & 4) ? v : (v & 0xFFFFFF00u); }      // full EAX written
    }
}
__declspec(naked) void M32() {              // __thiscall, two stack arguments (RET 8): calls H32(ecx, eax, a1, src) and returns its result in EAX
    __asm {
        push dword ptr [esp + 8]            // src
        push dword ptr [esp + 8]            // a1
        push eax
        push ecx
        call H32
        add  esp, 16
        ret  8
    }
}
uint32_t __cdecl H182(void* self, uint32_t eaxIn) {
    lab::rec(182, self);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;                                                                      // returns without writing EAX: AL = the low byte of the vf32 result
        case 1: return (eaxIn & 0xFFFFFF00u) | lab::retBool();                                     // `mov al,x`: upper bytes of the entry EAX survive
        default: { const uint32_t v = lab::ret32(); return (r & 4) ? v : (v & 0xFFFFFF00u); }      // full EAX written
    }
}
__declspec(naked) void M182() {             // __thiscall, no stack arguments (RET): calls H182(ecx, eax) and returns its result in EAX
    __asm {
        push eax
        push ecx
        call H182
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x004653B0, 69, ZActor_vf211) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, const void*);     // EAX = vf182's EAX (AL != 0) or src[0]
    const Fn original = (Fn)0x004653B0;
    lab::MockVT vt;
    vt.set(32, (void*)&M32);
    vt.set(182, (void*)&M182);
    alignas(16) uint8_t self[0x5C0], src[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(src, sizeof src);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, src, sizeof src);
        lab::putp(self, 0, vt.slot);
        const uint8_t* s = src;                                    // a separate source, or one overlapping the destination dwords (the copy is interleaved)
        if (c.rng.below(3) == 0) s = self + 0x57C + 4 * (int)c.rng.below(5) - 8;
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, s); }, [&] { return h2::impl::ZActor_vf211(self, nullptr, a1, s); });
    }
}
