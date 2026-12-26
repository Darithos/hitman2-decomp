// Differential test: FUN_005dcfc0 (0x005DCFC0, __thiscall, no stack argument, plain RET): pop the top 8-byte entry {value, tag} of a script-VM value stack; an entry with tag 4 releases the
// object in its value through vtable slot 10 (0x28, no stack argument). The slot is a NAKED EAX pass-through mock (EAX at the call = the new count, the original's `mov eax,edx`): it logs ECX and
// its entry EAX and returns the entry EAX unchanged / with only AL replaced / random, so a thunk that enters the slot with the wrong EAX (or a plain C++ call) fails on the full EAX compare.
// Without the call EAX = the new count. Tags 4, 0 and random bytes are driven; the object comes from a pool of mock objects that share one MockVT.
#include "lab.h"
#include "../../src/engine/FUN_005dcfc0.cpp"

namespace {
uint32_t PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl H10(void* self, uint32_t eaxIn) {
    lab::rec(10, self, eaxIn);
    return PartialEax(eaxIn);
}
__declspec(naked) void M10() {                     // __thiscall, no stack argument, plain RET; EAX at entry is passed on
    __asm {
        push eax
        push ecx
        call H10
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x005DCFC0, 34, FUN_005dcfc0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005DCFC0;
    lab::MockVT vt;
    vt.set(10, (void*)&M10);
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t arr[8 * 8];
    alignas(16) uint8_t objs[4][0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arr, sizeof arr);
    for (auto& o : objs) sc.add(o, sizeof o);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arr, sizeof arr);
        for (auto& o : objs) { lab::fill(c.rng, o, sizeof o); lab::putp(o, 0, vt.slot); }
        const uint32_t count = 1 + c.rng.below(8);
        lab::putp(self, 0, arr);
        lab::put32(self, 8, count);
        for (int k = 0; k < 8; ++k) {
            const uint32_t t = c.rng.below(5);
            arr[k * 8 + 4] = (t < 3) ? 4 : (t == 3 ? 0 : (uint8_t)c.rng.u32());
            if (arr[k * 8 + 4] == 4 || c.rng.coin()) lab::putp(arr, k * 8, objs[c.rng.below(4)]);
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005dcfc0(self, nullptr); });
    }
}
