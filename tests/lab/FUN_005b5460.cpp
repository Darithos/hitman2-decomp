// Differential test: FUN_005b5460 (0x005B5460, __thiscall, no argument, plain RET). The original is entered through lab::EaxThunk with a random EAX (also passed as
// `entryEax`); the flag byte this+8 is 0 (only AL written: caller's EAX bits 8..31) or random non-zero. The unaligned dword this+0x15 points at an object whose slot 3 is a
// naked mock that pops 4 (RET 4, from the original's frame) and logs ECX, its entry EAX (the original: the object pointer), its entry EDX (the original: the vtable) and the
// argument (the unaligned dword this+0x11); it returns its entry EAX, a partial AL write over it or a random dword. Full EAX compared.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005b5460.cpp"

namespace {
uint32_t g_out_5b5460 = 0;
void __cdecl H3_5b5460(void* ecxIn, uint32_t eaxIn, uint32_t edxIn, uint32_t a1) {
    lab::rec(3, ecxIn, eaxIn, edxIn, a1);
    switch (lab::ret32() % 3) {
        case 0: g_out_5b5460 = eaxIn; break;
        case 1: g_out_5b5460 = (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu); break;
        default: g_out_5b5460 = lab::ret32(); break;
    }
}
__declspec(naked) void M3_5b5460() {   // __thiscall, one stack argument, RET 4; EAX pass-through
    __asm {
        push dword ptr [esp + 4]
        push edx
        push eax
        push ecx
        call H3_5b5460
        add  esp, 16
        mov  eax, dword ptr [g_out_5b5460]
        ret  4
    }
}
} // namespace

LAB_TEST(0x005B5460, 22, FUN_005b5460) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x005B5460);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t obj[0x40];
    lab::MockVT vt;
    vt.set(3, (void*)&M3_5b5460);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vt.slot);
        lab::putp(self, 0x15, obj);
        if (c.rng.below(3) == 0) self[8] = 0;
        else if (self[8] == 0) self[8] = (uint8_t)(1 + c.rng.below(255));
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005b5460(self, k); });
    }
}
