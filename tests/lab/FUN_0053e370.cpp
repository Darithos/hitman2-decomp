// Differential test: FUN_0053e370 (0x0053E370, 111 bytes) against the original code. this (a 0x130-byte block) has bytes +0x123 / +0x122 drawn 0 / 1 /
// random, 16 object pointers at +0x7E + 0x18*i + {0, 4, 8, 0xC} (unaligned) to 16 distinct blocks sharing one mock vtable whose slot 151 (+0x25C) is
// MockVoid (no argument: frame evidence in the source header; it logs ECX, so the call order and receivers are compared), and its own vtable at +0 whose
// slot 48 (+0xC0) is a NAKED mock (`ret 4`) that logs ECX, its entry EAX (= the vtable pointer) and the argument and returns the entry EAX / AL-patched /
// random (callee-EAX rule (ao)). Each call is entered with ECX = this and EAX = EDX = a random K (entryEax: the original ignores EDX); EAX compared in full.
// Size 111 checked against the exe bytes with capstone: the last instruction `ret` (1 byte) at 0x0053E3DE ends at 0x0053E3DF; the byte after it is padding.
#include "lab.h"
#include "../../src/engine/FUN_0053e370.cpp"

namespace {
uint32_t F53E370T_res(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl F53E370T_H48(uint32_t eaxIn, uint32_t ecxIn, uint32_t a1) {
    lab::rec(48, (void*)(uintptr_t)ecxIn, a1, eaxIn);
    return F53E370T_res(eaxIn);
}
__declspec(naked) void F53E370T_M48() { __asm { push dword ptr [esp + 4]
                                               push ecx
                                               push eax
                                               call F53E370T_H48
                                               add  esp, 12
                                               ret  4 } }
__declspec(noinline) uint32_t F53E370T_Drive(void* fn, uint32_t ecxv, uint32_t k) {
    uint32_t r;
    __asm {
        push ebx
        mov  ebx, fn
        mov  ecx, ecxv
        mov  edx, k
        mov  eax, k
        call ebx
        pop  ebx
        mov  r, eax
    }
    return r;
}
uint8_t F53E370T_flag(lab::Ctx& c) {
    switch (c.rng.below(3)) {
        case 0: return 0;
        case 1: return 1;
        default: return (uint8_t)c.rng.u32();
    }
}
} // namespace

LAB_TEST(0x0053E370, 111, FUN_0053e370) {
    lab::MockVT vtS, vtO;
    vtS.set(48, (void*)&F53E370T_M48);
    vtO.set(151, (void*)&lab::MockVoid<151>::fn);
    alignas(16) uint8_t self[0x130];
    alignas(16) uint8_t objs[16][0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objs, sizeof objs);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objs, sizeof objs);
        lab::putp(self, 0, vtS.slot);
        for (int r = 0; r < 4; ++r)
            for (int k = 0; k < 4; ++k) {
                uint8_t* o = objs[(r * 4 + k + i) & 15];                // the assignment of blocks to slots varies per case
                lab::putp(o, 0, vtO.slot);
                lab::putp(self, 0x7E + 0x18 * r + 4 * k, o);
            }
        self[0x123] = F53E370T_flag(c);
        self[0x122] = (c.rng.below(2) == 0) ? 0 : F53E370T_flag(c);
        const uint32_t ecxv = (uint32_t)(uintptr_t)self, k = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return F53E370T_Drive((void*)0x0053E370, ecxv, k); },
                  [&] { return F53E370T_Drive((void*)&h2::impl::FUN_0053e370, ecxv, k); });
    }
}
