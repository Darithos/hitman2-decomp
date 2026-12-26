// Differential test: FUN_00550d90 (0x00550D90) against the original code. The argument is 0 about half of the time (otherwise random, so bits 8..31 and the low byte vary). Slot 33 of
// the object is mocked (MockPtr: returns one of two child objects, never null: page 0 cannot be mapped) and slot 185 of the child is a naked EAX pass-through mock (no stack argument):
// half of the time it returns its ENTRY EAX unchanged (like a real target that returns without writing EAX: then EAX = the child pointer, which the reimplementation only gets right
// when it preloads EAX like the original), sometimes only AL, sometimes a full random EAX. The full 32-bit EAX is compared.
#include "lab.h"
#include "../../src/engine/FUN_00550d90.cpp"

namespace {
uint32_t __cdecl H185(void* self, uint32_t eaxIn) {
    lab::rec(185u, self);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M185() {              // __thiscall, no stack argument, RET 0
    __asm {
        push eax
        push ecx
        call H185
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x00550D90, 31, FUN_00550d90) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00550D90;
    lab::MockVT vtSelf, vtChild;
    vtSelf.set(33, (void*)&lab::MockPtr<33>::fn);
    vtChild.set(185, (void*)&M185);
    alignas(16) uint8_t self[0x40], childA[0x40], childB[0x40];
    lab::g_retPtrs = {childA, childB};
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(childA, sizeof childA);
    sc.add(childB, sizeof childB);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, childA, sizeof childA);
        lab::fill(c.rng, childB, sizeof childB);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(childA, 0, vtChild.slot);
        lab::putp(childB, 0, vtChild.slot);
        const uint32_t a1 = (c.rng.below(2) == 0) ? 0u : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_00550d90(self, nullptr, a1); });
    }
    lab::g_retPtrs.clear();
}
