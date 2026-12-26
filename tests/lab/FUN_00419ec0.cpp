// Differential test: FUN_00419ec0 (0x00419EC0) against the original code (__thiscall, 3 stack args, RET 0xC).
// Mock: slot 94 (+0x178) of this's vtable: NAKED, 5 stack args, RET 0x14; logs ECX, the dword the pointer argument points at (a1's value: the pointer itself is a
// stack address that differs between the two runs, so it is checked by value and by its effect), the other 4 args, the entry EAX (the vtable pointer) and the
// entry EDX (a2); writes 4 scripted bytes through the pointer half of the time (the post-state then shows this+0x1948 = the rewritten slot); returns the entry
// EAX unchanged / only AL written / random.
// Size 46 checked against the exe bytes with capstone: the last instruction is `ret 0xC` at 0x00419EEB (3 bytes); 0x00419EEE/EF are nops, 0x00419EF0 is the next
// function (`push ecx`).
#include "lab.h"
#include "../../src/engine/FUN_00419ec0.cpp"

namespace {
uint32_t __cdecl t419ec0_H94(const uint32_t* a, uint32_t edxIn, uint32_t eaxIn, void* self) {
    uint32_t* const p = reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(a[0]));
    lab::rec(94, self, *p, a[1], a[2], a[3], a[4], eaxIn, edxIn);
    if (lab::ret32() & 1) *p = lab::ret32();
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void t419ec0_M94() {
    __asm {
        push ecx
        push eax
        push edx
        lea  eax, [esp + 16]
        push eax
        call t419ec0_H94
        add  esp, 16
        ret  20
    }
}
}

LAB_TEST(0x00419EC0, 46, FUN_00419ec0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00419EC0;
    lab::MockVT vt;
    vt.set(94, (void*)&t419ec0_M94);
    alignas(16) uint8_t self[0x1950];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::FUN_00419ec0(self, nullptr, a1, a2, a3); });
    }
}
