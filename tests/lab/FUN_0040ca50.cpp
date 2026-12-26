// Differential test: FUN_0040ca50 (0x0040CA50) against the original code. thiscall, no stack arguments; deletes the object at this+0x28 (slot 0, arg 1) then TAIL-JUMPS to FUN_0040c940
// (0x0040C940), which deletes the object at this+0xC. FUN_0040c940 runs for real (virtual calls and one field store only); the slot-0 mocks are NAKED pass-throughs that return the entry EAX
// (= the vtable pointer), only AL, or a full EAX, so the EAX that travels from the first call through the tail jump (and from the entry EAX on the null paths) is compared in full.
// Entered through lab::EaxThunk with a random entry EAX. All four combinations of null / non-null at this+0x28 and this+0xC are driven.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_0040ca50.cpp"

namespace {
uint32_t __cdecl HDel(void* self, uint32_t eaxIn, uint32_t a1) {
    lab::rec(0, self, a1);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void MDel() {    // thiscall, one stack argument (RET 4); EAX = entry EAX
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call HDel
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x0040CA50, 24, FUN_0040ca50) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x0040CA50);
    const Fn original = th.as<Fn>();
    lab::MockVT vt;
    vt.set(0, (void*)&MDel);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t objA[0x20];
    alignas(16) uint8_t objB[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objA, sizeof objA);
    sc.add(objB, sizeof objB);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objB, sizeof objB);
        lab::putp(objA, 0, vt.slot);
        lab::putp(objB, 0, vt.slot);
        if (i & 1) lab::putp(self, 0x28, objA); else lab::put32(self, 0x28, 0);
        if (i & 2) lab::putp(self, 0x0C, objB); else lab::put32(self, 0x0C, 0);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0040ca50(self, k); });
    }
}
