// Differential test: FUN_004043e0 (0x004043E0, 110 bytes) against the original code. The collection at this+0x84 has a mock vtable: slot 18 (+0x48) takes
// the iterator address as the base of the case, logs the receiver and fills the 12 iterator bytes with scripted data; slots 17 (+0x44) and 21 (+0x54) log the
// receiver, the iterator address RELATIVE to that base (it must be the same buffer every time; the absolute address is a stack address of each side) and the
// 12 iterator bytes they receive, then rewrite them; slot 21 returns one of 4 element blocks or, one time in four, 0 (ends the loop). Each element's dword
// +0xAF (unaligned) is 0 or random. Direct callees (callmock.h): 0x004029D0 a __cdecl mock logging its argument (the real one loads ECX itself), 0x00403D70
// a MockVoid (__fastcall, logs ECX = the element). Each call is entered with ECX = this and EAX = EDX = a random K (entryEax; the original ignores EDX).
// The C == 0 path (this = 0xFFFFFF7C) cannot be driven; it has no instruction of its own (the je goes to the shared epilogue).
// Size 110 checked against the exe bytes with capstone: the last instruction `ret` (1 byte) at 0x0040444D ends at 0x0040444E; the bytes after it are padding.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004043e0.cpp"

namespace {
uint8_t* volatile F4043E0T_base = nullptr;
uint8_t* F4043E0T_el[4] = {};
void F4043E0T_fillIt(void* p) {
    for (int i = 0; i < 3; ++i) lab::put32(p, 4 * i, lab::ret32());
}
void F4043E0T_logIt(const void* p) {
    lab::g_env.log.push_back((uint32_t)((const uint8_t*)p - F4043E0T_base));
    for (int i = 0; i < 12; ++i) lab::g_env.log.push_back(static_cast<const uint8_t*>(p)[i]);
}
void __fastcall F4043E0T_M18(void* self, void*, void* p) {
    F4043E0T_base = (uint8_t*)p;
    lab::rec(18, self);
    F4043E0T_fillIt(p);
}
void __fastcall F4043E0T_M17(void* self, void*, void* p) {
    lab::rec(17, self);
    F4043E0T_logIt(p);
    F4043E0T_fillIt(p);
}
void* __fastcall F4043E0T_M21(void* self, void*, void* p) {
    lab::rec(21, self);
    F4043E0T_logIt(p);
    F4043E0T_fillIt(p);
    const uint32_t r = lab::ret32();
    return ((r & 3) == 0) ? nullptr : (void*)F4043E0T_el[(r >> 2) & 3];
}
void __cdecl F4043E0T_M4029D0(uint32_t a) { lab::rec(0x004029D0, nullptr, a); }
__declspec(noinline) uint32_t F4043E0T_Drive(void* fn, uint32_t ecxv, uint32_t k) {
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
} // namespace

LAB_TEST(0x004043E0, 110, FUN_004043e0) {
    lab::CallMocks cm;
    cm.mock(0x004029D0, (void*)&F4043E0T_M4029D0);
    cm.mock(0x00403D70, (void*)&lab::MockVoid<0x00403D70>::fn);
    cm.sites({0x0040441B, 0x00404425});
    lab::MockVT vt;
    vt.set(18, (void*)&F4043E0T_M18);
    vt.set(17, (void*)&F4043E0T_M17);
    vt.set(21, (void*)&F4043E0T_M21);
    alignas(16) uint8_t self[0xA0];
    alignas(16) uint8_t els[4][0xC0];
    for (int k = 0; k < 4; ++k) F4043E0T_el[k] = els[k];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(els, sizeof els);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (int k = 0; k < 4; ++k) {
            lab::fill(c.rng, els[k] + 0xA8, 0x18);
            lab::put32(els[k], 0xAF, c.rng.below(2) ? 0u : c.rng.u32());
        }
        lab::putp(self, 0x84, vt.slot);
        const uint32_t ecxv = (uint32_t)(uintptr_t)self, k = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return F4043E0T_Drive((void*)0x004043E0, ecxv, k); },
                  [&] { return F4043E0T_Drive((void*)&h2::impl::FUN_004043e0, ecxv, k); });
    }
}
