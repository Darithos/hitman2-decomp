// FUN_005e6620 -- 0x005E6620 -- scriptvm.cpp: resets two arrays of {object pointer +0, tag byte +4} records (8 bytes each; base [this+0x36] / count [this+0x3E] and base [this+0x2A] / count [this+0x32]):
// walking backwards it calls virtual slot 10 (vtable offset 0x28, no stack argument) on the object of each record whose tag is 4 and clears the tag; with the flag [this+0x9B] & 0x80 set it only stores
// [this+0xA] = a. Otherwise [this+0x98] = 0 (word) and, when a != [this+0x5A], 0x005E85E0 (__thiscall on [this+0x84], four stack arguments (this, a, this+0x5A, this+0x1E), RET 0x10) runs;
// [this+0x94] = 0x005E7880(this, a) (__thiscall, one stack argument, RET 4) and that result is returned.
//
//   uint32_t __thiscall FUN_005e6620(void* this, uint32_t a);   // RET 4; EAX = a on the flag path, else 0x005E7880's EAX in full
//
// Loops: each pass decrements the count, STORES it (before the call), and re-reads it after the clear (`mov eax,[esi+0x3e] ; test ; ja`): the count is re-read from memory, so a mock that changed it
// would be seen. Callee-EAX rule: 0x005E7880 can leave EAX untouched, and the EAX it is entered with is path dependent (this+0x5A when 0x005E85E0 is skipped, else 0x005E85E0's own EAX, which can
// also be untouched, entered with this+0x5A): both calls go through the naked preload thunks below. Padding lea ebx,[ebx] at 0x005E666A (6 bytes, skipped: not reproduced). Receiver class of slot 10
// is unknown (the slot must pop 0: the original pushes nothing). Verified in the function lab (tests/lab/FUN_005e6620.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// __stdcall(fn, ecx, a, b, c, d, eax): enters `fn` (a __thiscall RET 0x10) with ECX = ecx, EAX = eax and the four stack arguments a, b, c, d (a pushed last).
__declspec(naked) uint32_t __stdcall FUN_005e6620_Call4Eax(uint32_t /*fn*/, uint32_t /*ecx*/, uint32_t /*a*/, uint32_t /*b*/, uint32_t /*c*/, uint32_t /*d*/, uint32_t /*eax*/) {
    __asm {
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        mov  ecx, dword ptr [esp + 24]
        mov  eax, dword ptr [esp + 44]
        call dword ptr [esp + 20]
        ret  28
    }
}
// __stdcall(fn, ecx, a, eax): enters `fn` (a __thiscall RET 4) with ECX = ecx, EAX = eax and one stack argument.
__declspec(naked) uint32_t __stdcall FUN_005e6620_Call1Eax(uint32_t /*fn*/, uint32_t /*ecx*/, uint32_t /*a*/, uint32_t /*eax*/) {
    __asm {
        push dword ptr [esp + 12]
        mov  ecx, dword ptr [esp + 12]
        mov  eax, dword ptr [esp + 20]
        call dword ptr [esp + 8]
        ret  16
    }
}

// one reverse pass over an array of 8-byte records: base at baseOff, count at cntOff
void FUN_005e6620_Reset(void* self, uint32_t baseOff, uint32_t cntOff) {
    uint32_t n = h2::rd<uint32_t>(self, cntOff);
    if (n == 0u) return;
    do {
        const uint32_t base = h2::rd<uint32_t>(self, baseOff);
        --n;
        uint8_t* const rec = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(base)) + n * 8u;
        h2::wr<uint32_t>(self, cntOff, n);
        if (h2::rd<uint8_t>(rec, 4) == 4) h2::vcall<uint32_t>(h2::rdp(rec, 0), 10);       // vtable offset 0x28
        h2::wr<uint8_t>(rec, 4, 0);
        n = h2::rd<uint32_t>(self, cntOff);
    } while (n > 0u);
}
} // namespace

uint32_t __fastcall FUN_005e6620(void* self, void* /*edx*/, uint32_t a) {
    if (h2::rd<uint8_t>(self, 0x9B) & 0x80u) {
        h2::wr<uint32_t>(self, 0xA, a);
        return a;
    }
    FUN_005e6620_Reset(self, 0x36, 0x3E);
    FUN_005e6620_Reset(self, 0x2A, 0x32);
    const uint32_t self32 = (uint32_t)(uintptr_t)self;
    const uint32_t cur = h2::rd<uint32_t>(self, 0x5A);
    h2::wr<uint16_t>(self, 0x98, 0);
    uint32_t eax = self32 + 0x5Au;                                                       // lea eax,[esi+0x5a]
    if (a != cur)
        eax = FUN_005e6620_Call4Eax(h2::resolveCall(0x005E85E0), h2::rd<uint32_t>(self, 0x84), self32, a, self32 + 0x5Au, self32 + 0x1Eu, eax);
    const uint32_t r = FUN_005e6620_Call1Eax(h2::resolveCall(0x005E7880), self32, a, eax);
    h2::wr<uint32_t>(self, 0x94, r);
    return r;
}

} // namespace h2::impl
