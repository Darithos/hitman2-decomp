// FUN_005b9410 -- 0x005B9410 -- is the value x inside one of the (start, end) ranges kept in this object? (zstdlib container helper)
//
//   uint32_t __thiscall FUN_005b9410(void* this, uint32_t x);        // RET 4; EAX = see below (only AL is defined; callers `test al,al`)
//
//   n = this->0x88;                                                   // number of 12-byte entries; the entries start at this+0x10: start at +0x10+12*i, end at +0x14+12*i
//   for (i = 0; i < n; ++i)                                           // `lea eax,[ecx+0x14]` ... `add eax,12`
//       if (!(start_i > x) && x < end_i) return true;                 // unsigned compares: `cmp [eax-4],ecx ; ja next ; cmp ecx,[eax] ; jc found`
//   return false;
//
// EAX AT THE RET: the original defines only AL (`mov al,1` / `xor al,al`) and leaves bits 8..31 as they are: EAX = this+0x14+12*i (the entry that was tested) when n != 0, i = the matching index
// (found) or n (not found), and the CALLER's EAX on entry when n == 0 (EAX is never written then). So the second parameter is `entryEax` (the hook stub copies the caller's EAX into EDX):
//   found     : ((this+0x14+12*i) & 0xFFFFFF00) | 1
//   not found : ((this+0x14+12*n) & 0xFFFFFF00)         (n == 0: (entryEax & 0xFFFFFF00))
// The only caller read so far (0x0041A6DC: `call ; test al,al`) uses AL; the full EAX is reproduced anyway (R1).
// Convention from the asm (ECX = this is used before it is written, `RET 4`) and that caller (`push arg ; call`, no `add esp`): __thiscall, one stack argument.
// Verified in the function lab (tests/lab/FUN_005b9410.cpp), full EAX compared (lab::EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b9410(void* self, uint32_t entryEax, uint32_t x) {
    const uint32_t n = h2::rd<uint32_t>(self, 0x88);
    uint32_t eax = entryEax;                                   // n == 0: EAX stays the caller's
    if (n != 0u) {
        eax = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + 0x14u;   // lea eax,[ecx+0x14]
        uint32_t i = 0u;
        do {
            const uint32_t start = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(eax - 4u)), 0);
            if (!(start > x)) {
                const uint32_t end = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(eax)), 0);
                if (x < end) return (eax & 0xFFFFFF00u) | 1u;
            }
            ++i;
            eax += 12u;
        } while (i != n);
    }
    return eax & 0xFFFFFF00u;
}

} // namespace h2::impl
