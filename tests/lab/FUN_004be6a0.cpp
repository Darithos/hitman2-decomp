// Differential test: FUN_004be6a0 (0x004BE6A0, __thiscall, RET 8) against the original code. Virtual slot 34 (one stack argument, RET 4) is a NAKED mock that logs ECX, the entry EAX and the
// argument and returns a scripted value (sometimes its entry EAX, so AL is the vtable pointer's low byte; sometimes with AL = 0, sometimes non-zero). The first argument's low word is 0x8000
// about half of the time (and the high word is random, so a compare of the whole dword is caught). EAX (= 0) and the byte written at a2+0x10 are compared.
#include "lab.h"
#include "../../src/engine/FUN_004be6a0.cpp"

namespace {
uint32_t __cdecl H34(void* ecxv, uint32_t eaxIn, void* a) {
    lab::rec(34, ecxv, a, eaxIn);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return eaxIn;
        case 1: return (r & 0xFFFFFF00u);                          // AL = 0
        case 2: return (eaxIn & 0xFFFFFF00u) | 1u;                 // AL non-zero
        default: return lab::ret32();
    }
}
__declspec(naked) void M34() {                  // __thiscall, one stack argument, RET 4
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

LAB_TEST(0x004BE6A0, 37, FUN_004be6a0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x004BE6A0;
    lab::MockVT vt;
    vt.set(34, (void*)&M34);
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t msg[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(msg, sizeof msg);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, msg, sizeof msg);
        lab::putp(self, 0, vt.slot);
        if (c.rng.coin()) msg[0x10] = 0;
        uint32_t a1 = c.rng.u32();
        if (c.rng.below(4) != 0) a1 = (a1 & 0xFFFF0000u) | 0x8000u;
        else if (c.rng.coin()) a1 = (a1 & 0xFFFF0000u) | 0x8001u;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, msg); }, [&] { return h2::impl::FUN_004be6a0(self, nullptr, a1, msg); });
    }
}
