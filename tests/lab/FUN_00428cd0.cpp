// Differential test: FUN_00428cd0 (0x00428CD0) against the original code (__thiscall, no stack argument, plain RET). The cached dword at this + [this+0x5A] - 4 is zero
// half of the time (then slot 50 of the object in the global 0x006A8C58 is called with `this` and its result stored); the re-read dword is EAX (full EAX compared).
// Slot 50 is a NAKED mock (1 stack argument, RET 4: the frame evidence, see the source header) that logs ECX, the argument, the entry EAX and the entry EDX and,
// like a real callee may, sometimes returns WITHOUT writing EAX (then the stored value is the entry EAX = this), sometimes only AL, sometimes all of EAX (zero included).
// The global is declared with Scene.globalPtr (a mock object with the mock vtable at dword 0). The offset [this+0x5A] is driven over 4..0x100 (slots inside the block),
// except 0x5B..0x61 where the cached slot would overlap the offset field itself.
// Size 36 checked against the exe bytes with capstone: the last instruction is `ret` at 0x00428CF3 (1 byte), 0x00428CF4.. is nop padding.
#include "lab.h"
#include "../../src/engine/FUN_00428cd0.cpp"

namespace {
uint32_t t428cd0_Res(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;                                                                   // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);                          // only AL written
        default: { const uint32_t x = lab::ret32(); return (x % 4 == 0) ? 0u : x; }             // all of EAX
    }
}
uint32_t __cdecl t428cd0_H50(uint32_t eaxIn, uint32_t edxIn, void* self, uint32_t a) {
    lab::rec(0xBA000032u, self, a, eaxIn, edxIn);
    return t428cd0_Res(eaxIn);
}
__declspec(naked) void t428cd0_M50() {
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push edx
        push eax
        call t428cd0_H50
        add  esp, 16
        ret  4
    }
}
} // namespace

LAB_TEST(0x00428CD0, 36, FUN_00428cd0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00428CD0;
    lab::MockVT vt;
    vt.set(50, (void*)&t428cd0_M50);
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t obj[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.globalPtr(0x006A8C58, obj, sizeof obj);
    for (int k = 0; k < 4000; ++k) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vt.slot);
        sc.randomizeGlobals(c.rng);
        uint32_t off;
        do { off = 4u + c.rng.below(0xFD); } while (off >= 0x5Bu && off <= 0x61u);
        lab::put32(self, 0x5A, off);
        if (c.rng.below(2) == 0) lab::put32(self, off - 4u, 0u);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00428cd0(self, nullptr); });
    }
}
