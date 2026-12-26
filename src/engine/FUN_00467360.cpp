// FUN_00467360 -- 0x00467360 -- zactor.cpp (x87), key search in a sorted table of 16-byte entries: moves the cursor this+0 DOWN while the key at the cursor is above the argument value, then
// UP while it is below / equal, and returns the cursor.
//
//   uint32_t __thiscall FUN_00467360(void* this, float x);     // RET 4; this[0] = cursor (int), this[8] = count (int), this[0xC] = table base; entry i = the float at base + 16*i
//
//   if (this[0] > 0)  do { if (st = cmp(table[this[0]], x); st & 0x41) break;  this[0] = this[0] - 1; } while (this[0] > 0);       // loop 1: leave when key <= x (C0|C3) or unordered
//   n1 = this[8] - 1;
//   if (this[0] < n1) do { if (parity-even(cmp(table[this[0]], x) & 0x41)) break;  this[0] = this[0] + 1; } while (this[0] < n1); // loop 2: `test ah,0x41 ; jp`: leave when x < key or unordered
//   return this[0];                                                // EAX = this[0] re-read (the `fnstsw ax` junk is overwritten by `mov eax,[ecx]`)
//
// The x87 compare (FLD key ; FCOMP x ; FNSTSW AX ; AH & 0x41) is kept in a naked helper so the live FPU status word decides exactly like the original (signalling NaN, equal, unordered). The
// float argument travels as raw bits. The table base is read once per loop (ESI / EDI in the original) and the cursor is re-read at every iteration. Alignment filler inside the size, NOT
// reproduced: pad 0x0046736A(6 bytes `lea ebx,[ebx]`, executed once at loop 1 entry) 0x0046739B(1 byte nop) 0x0046739C(4 bytes `lea esp,[esp]`), the last two sit before loop 2 and are executed
// once on entry. Callers: thiscall (ECX read first), RET 4. The original saves only ESI and EDI (`lea ebx,[ebx]` is a nop that does not change EBX). Size 101.
// Verified in the function lab (tests/lab/FUN_00467360.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// ECX = pointer to the key float, stack = the float x (raw 32 bits); returns the status word's AH & 0x41 (C0 = 1, C3 = 0x40).
__declspec(naked) uint32_t __fastcall FUN_00467360_Cmp(const void* /*key*/, void* /*edx, unused: keeps xbits on the stack*/, uint32_t /*xbits*/) {
    __asm {
        fld   dword ptr [ecx]
        fcomp dword ptr [esp + 4]
        fnstsw ax
        shr   eax, 8
        and   eax, 41h
        ret   4
    }
}
} // namespace

uint32_t __fastcall FUN_00467360(void* self, void* /*edx*/, uint32_t xbits) {
    if (h2::rd<int>(self, 0) > 0) {
        const uintptr_t base = h2::rd<uint32_t>(self, 0xC);
        for (;;) {
            const uint32_t cur = h2::rd<uint32_t>(self, 0);
            if (FUN_00467360_Cmp(reinterpret_cast<const void*>(base + (cur << 4)), nullptr, xbits) != 0) break;
            const int next = static_cast<int>(cur) - 1;
            h2::wr<int>(self, 0, next);
            if (!(next > 0)) break;
        }
    }
    const int limit = h2::rd<int>(self, 8) - 1;
    if (h2::rd<int>(self, 0) < limit) {
        const uintptr_t base = h2::rd<uint32_t>(self, 0xC);
        for (;;) {
            const uint32_t cur = h2::rd<uint32_t>(self, 0);
            const uint32_t st = FUN_00467360_Cmp(reinterpret_cast<const void*>(base + (cur << 4)), nullptr, xbits);
            if (st == 0 || st == 0x41) break;                    // `test ah,0x41 ; jp`: even parity
            const int next = static_cast<int>(cur) + 1;
            h2::wr<int>(self, 0, next);
            if (!(next < limit)) break;
        }
    }
    return h2::rd<uint32_t>(self, 0);
}

} // namespace h2::impl
