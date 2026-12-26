// Differential test: ZActionArbiter_ActorAlive (0x004625C0, __thiscall with ECX unused, one stack argument, RET 4) against the original code. Every path writes only AL, so EAX bits
// 8..31 come from the caller (null actor: entry EAX, given through lab::EaxThunk and as `entryEax`) or from the last callee: vf115 (slot 115, one argument 0x2007D0, RET 4) and vf337
// (slot 337, no argument, plain RET) are NAKED EAX pass-through mocks that log the argument and their entry EAX and return it unchanged / with only AL replaced (zero about a third of the
// time) / random / exactly 0 / exactly 1. A missing preload in the reimplementation shows up in the call log. The full EAX is compared.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/player/ZActionArbiter_ActorAlive.cpp"

namespace {
uint32_t Pick(uint32_t eaxIn) {
    const uint32_t m = lab::ret32() % 6, x = lab::ret32();
    switch (m) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | ((x % 3 == 0) ? 0u : (x & 0xFFu));
        case 2: return (x % 3 == 0) ? (x & 0xFFFFFF00u) : x;
        case 3: return (x % 5 == 0) ? 0u : (x | 0x100u);
        case 4: return 0u;                                                          // exactly 0 / exactly 1: the `!= 0` boundary and a clean AL
        default: return 1u;
    }
}
uint32_t __cdecl H115(void* self, uint32_t eaxIn, uint32_t a) {
    lab::rec(115, self, a, eaxIn);
    return Pick(eaxIn);
}
uint32_t __cdecl H337(void* self, uint32_t eaxIn) {
    lab::rec(337, self, eaxIn);
    return Pick(eaxIn);
}
__declspec(naked) void M115() {                  // __thiscall, one stack argument, RET 4
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H115
        add  esp, 12
        ret  4
    }
}
__declspec(naked) void M337() {                  // __thiscall, no stack argument, plain RET
    __asm {
        push eax
        push ecx
        call H337
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x004625C0, 53, ZActionArbiter_ActorAlive) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    lab::EaxThunk th(0x004625C0);
    const Fn original = th.as<Fn>();
    lab::MockVT vt;
    vt.set(115, (void*)&M115);
    vt.set(337, (void*)&M337);
    alignas(16) uint8_t arbiter[0x20], actor[0x20];
    lab::Scene sc;
    sc.add(arbiter, sizeof arbiter);
    sc.add(actor, sizeof actor);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, arbiter, sizeof arbiter);
        lab::fill(c.rng, actor, sizeof actor);
        lab::putp(actor, 0, vt.slot);
        void* a = (c.rng.below(6) == 0) ? nullptr : actor;
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(arbiter, a); }, [&] { return h2::impl::ZActionArbiter_ActorAlive(arbiter, k, a); });
    }
}
