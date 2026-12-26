// Differential test: FUN_00571730 (0x00571730) against the original code (__thiscall, one unread stack argument, RET 4). EAX compared in full; all blocks compared.
// Objects: self (+0x1C -> o), o (vtable t571730_vt1: slot 311 = mock), r (vtable t571730_vt2: slot 171 = mock). t571730_vt1[0] = t571730_vt2, so when the slot-311 mock
// returns WITHOUT writing EAX (EAX = o's vtable pointer = t571730_vt1), the original's `mov edx,[eax]` finds a valid vtable there as well and calls slot 171 on it.
// Mocks (NAKED; they log ECX, the entry EAX, the entry EDX where the original defines it, and every popped argument):
//   slot 311: 0 stack arguments, plain RET (frame evidence); returns the entry EAX unchanged, 0, or r (an AL-only result is not driven: the original would
//     dereference the resulting junk pointer);
//   slot 171: 2 stack arguments, RET 8 (frame evidence); returns the entry EAX unchanged, only AL written, 0 or a random value.
// Size 32 checked against the exe bytes with capstone: the last instruction is `ret 4` at 0x0057174D (3 bytes); 0x00571750 starts the next function
// (`mov eax,[ecx+0x1C]`, no padding).
#include "lab.h"
#include "../../src/engine/FUN_00571730.cpp"

namespace {
void* t571730_vt1[320];
void* t571730_vt2[180];
uint32_t t571730_r;                                   // the address of the r block (set per case)
uint32_t __cdecl t571730_H311(uint32_t eaxIn, void* self) {
    lab::rec(0xBA000137u, self, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;                         // returns without writing EAX
        case 1: return 0u;
        default: return t571730_r;
    }
}
__declspec(naked) void t571730_M311() {
    __asm {
        push ecx
        push eax
        call t571730_H311
        add  esp, 8
        ret
    }
}
uint32_t __cdecl t571730_H171(uint32_t eaxIn, uint32_t edxIn, void* self, uint32_t a, uint32_t b) {
    lab::rec(0xBA0000ABu, self, a, b, eaxIn, edxIn);
    switch (lab::ret32() % 4) {
        case 0: return eaxIn;                                                     // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);            // only AL written
        case 2: return 0u;
        default: return lab::ret32();
    }
}
__declspec(naked) void t571730_M171() {
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push ecx
        push edx
        push eax
        call t571730_H171
        add  esp, 20
        ret  8
    }
}
} // namespace

LAB_TEST(0x00571730, 32, FUN_00571730) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00571730;
    t571730_vt1[0] = (void*)t571730_vt2;
    t571730_vt1[311] = (void*)&t571730_M311;
    t571730_vt2[171] = (void*)&t571730_M171;
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t o[0x20];
    alignas(16) uint8_t r[0x20];
    t571730_r = (uint32_t)(uintptr_t)r;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(o, sizeof o);
    sc.add(r, sizeof r);
    for (int k = 0; k < 4000; ++k) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, o, sizeof o);
        lab::fill(c.rng, r, sizeof r);
        lab::putp(self, 0x1C, o);
        lab::putp(o, 0, t571730_vt1);
        lab::putp(r, 0, t571730_vt2);
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_00571730(self, nullptr, a); });
    }
}
