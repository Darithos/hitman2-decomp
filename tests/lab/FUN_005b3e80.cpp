// Differential test: FUN_005b3e80 (0x005B3E80) against the original code. [this+4] points at a mock object (own MockVT) whose slot 27 (+0x6C) is a NAKED RET 4 pass-through: it logs ECX
// (= the object), EDX (= the key), the stack argument (= the key) and its ENTRY EAX (= the object's vtable) and returns the entry EAX unchanged a third of the time (non-zero: the
// vtable pointer), zero a third of the time, else a random value, so the full EAX is only right when the reimplementation loads EAX/ECX/EDX like the original.
#include "lab.h"
#include "../../src/engine/FUN_005b3e80.cpp"

namespace {
uint32_t __cdecl H27(void* ecxv, uint32_t eaxIn, uint32_t edxv, uint32_t a1) {
    lab::rec(27u, ecxv, edxv, a1, eaxIn);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;
        case 1: return 0u;
        default: return lab::ret32() | 1u;
    }
}
__declspec(naked) void Mock27() {           // __thiscall, one stack argument (RET 4), EAX = entry EAX
    __asm {
        push dword ptr [esp + 4]
        push edx
        push eax
        push ecx
        call H27
        add  esp, 16
        ret  4
    }
}
} // namespace

LAB_TEST(0x005B3E80, 26, FUN_005b3e80) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005B3E80;
    lab::MockVT vtA, vtB;
    vtA.set(27, (void*)&Mock27);
    vtB.set(27, (void*)&Mock27);
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t obj[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, (i & 1) ? vtA.slot : vtB.slot);
        lab::putp(self, 4, obj);
        const uint32_t key = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, key); }, [&] { return h2::impl::FUN_005b3e80(self, nullptr, key); });
    }
}
