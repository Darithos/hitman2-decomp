// Differential test: FUN_004194b0 (0x004194B0, __thiscall, no stack argument, plain RET; 120 bytes) against the original.
// this = a 0x1FA8-byte block (random, the dwords the function zeroes included) with a MockVT at dword 0: slot 59 (+0xEC) is a NAKED mock (no stack argument,
// plain RET: the original's `pop ecx ; ret` right after the call) that logs ECX, EDX and its entry EAX (= the vtable pointer in the original) and returns its entry
// EAX / AL-patched / random (callee-EAX rule: its result is the function's EAX).
#include "lab.h"
#include "../../src/engine/FUN_004194b0.cpp"

namespace {
uint32_t __cdecl t419_V(uint32_t eaxIn, void* ecxIn, uint32_t edxIn) {
    lab::rec(59, ecxIn, eaxIn, edxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void t419_M59() { __asm { push edx
                                            push ecx
                                            push eax
                                            call t419_V
                                            add  esp, 12
                                            ret } }
__declspec(noinline) uint32_t t419_Drive(void* fn, void* self, uint32_t edxv) {
    uint32_t r;
    __asm {
        push ebx
        mov  ebx, fn
        mov  ecx, self
        mov  edx, edxv
        call ebx
        pop  ebx
        mov  r, eax
    }
    return r;
}
} // namespace

LAB_TEST(0x004194B0, 120, FUN_004194b0) {
    lab::MockVT vt;
    vt.set(59, (void*)&t419_M59);
    alignas(16) static uint8_t self[0x1FA8];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, 0x60);
        for (int k = 0x1F90; k < 0x1FA8; k += 4) lab::put32(self, k, c.rng.u32());
        lab::putp(self, 0, vt.slot);
        const uint32_t edxv = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return t419_Drive((void*)0x004194B0, self, edxv); },
                  [&] { return t419_Drive((void*)&h2::impl::FUN_004194b0, self, edxv); });
    }
}
