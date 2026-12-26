// Differential test: FUN_0040c940 (0x0040C940) against the original code. thiscall, no stack arguments; deletes the object at this+0xC through its slot 0 (one stack argument, RET 4) and clears the field.
// The original is entered through lab::EaxThunk (random entry EAX) and the full EAX is compared. The slot-0 mock is a NAKED pass-through (it sees the entry EAX = the vtable pointer
// the original loads before the call): a third of the time it returns that EAX unchanged, a third it writes only AL, a third a full EAX: only a reimplementation that preloads EAX
// (and that returns the entry EAX on the null path) passes.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_0040c940.cpp"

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

LAB_TEST(0x0040C940, 25, FUN_0040c940) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x0040C940);
    const Fn original = th.as<Fn>();
    lab::MockVT vt;
    vt.set(0, (void*)&MDel);
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t obj[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vt.slot);
        if (c.rng.coin()) lab::putp(self, 0x0C, obj); else lab::put32(self, 0x0C, 0);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0040c940(self, k); });
    }
}
