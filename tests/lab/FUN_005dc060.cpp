// Differential test: FUN_005dc060 (0x005DC060, __thiscall, one stack argument, RET 4) against the original code.
//  * (byte)a1 != 0 and the tag byte [this+4] == 4: vf10 of the object stored at [this] is called (no argument, ECX = obj, EAX = its vtable pointer). The slot is a NAKED mock that, like a real callee,
//    sometimes returns without writing EAX (the vtable pointer comes back), sometimes writes only AL, sometimes all of EAX; the entry EAX is logged, so a missing preload shows up.
//  * every path then stores 0 into the tag byte.
//  * without the call EAX = (entry EAX & 0xFFFFFF00) | (byte)a1: the original is entered through lab::EaxThunk with a random EAX, the same value is passed as `entryEax`; all 32 bits are compared.
// a1's HIGH bytes are random: only its low byte may matter.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005dc060.cpp"

namespace {
uint32_t __cdecl H10(void* self, uint32_t eaxIn) {
    lab::rec(10, self, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M10() { __asm { push eax
                                       push ecx
                                       call H10
                                       add  esp, 8
                                       ret } }
}

LAB_TEST(0x005DC060, 32, FUN_005dc060) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x005DC060);
    const Fn original = th.as<Fn>();
    lab::MockVT vt;
    vt.set(10, (void*)&M10);
    alignas(16) uint8_t self[0x10];
    alignas(16) uint8_t obj[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vt.slot);
        lab::putp(self, 0, obj);
        switch (c.rng.below(4)) {
            case 0: case 1: self[4] = 4; break;
            case 2: self[4] = (uint8_t)c.rng.below(4); break;
            default: self[4] = (uint8_t)c.rng.u32(); break;
        }
        uint32_t a1 = c.rng.u32();
        if (c.rng.below(3) == 0) a1 &= 0xFFFFFF00u;                 // low byte zero, high bytes junk
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_005dc060(self, k, a1); });
    }
}
