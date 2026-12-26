// FUN_0053e370 -- 0x0053E370 (111 bytes) -- infodisplay.cpp: a virtual method of an info-display class (slots of the tables 0x0065ACA0 and 0x0065AD60, and the
// .data dword 0x0065AE2C; no direct caller): once, when byte +0x123 is set and byte +0x122 is still clear, calls slot 151 (+0x25C) of each of the 16 objects
// whose pointers sit in 4 rows of 0x18 bytes from +0x7E (in the order +0x7E, +0x86, +0x82, +0x8A of each row), then this->vf48(0x00691878) and sets +0x122.
//
//   uint32_t __thiscall FUN_0053e370(void* this);                // plain RET, no stack argument
//   EAX: (entry EAX & ~0xFF) | 0 when byte +0x123 == 0; (entry EAX & ~0xFF) | byte +0x122 when that byte != 0 (both `mov al,..` only: entryEax);
//        else the result of this->vf48 (entered with EAX = this's vtable pointer, as in the original: naked preload thunk, callee-EAX rule (ao)).
//
// Convention from the bytes: `mov ebx,ecx` (ECX = this, read before written), no stack argument read, plain RET (a thiscall method without arguments).
// Pop counts, frame evidence: 16 calls of slot 151 with no push and one call of slot 48 after one push, then `pop edi ; pop esi ; pop ebx ; ret`: the saved
// registers come back only if the pops of all 17 calls add up to 1 dword; the 16 slot-151 calls are the same slot (same receiver family), so slot 151
// pops 0 and slot 48 pops 1. Receivers: the 16 objects' class is not given by the code (any class: their slot 151 result is not used); slot 48 of this.
// No globals read (0x00691878 is passed as an address). No SEH frame, no x87.
// Verified in the function lab (tests/lab/FUN_0053e370.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {
namespace {
// __fastcall(self, edx, a): EAX = [self] (this's vtable pointer, what the original has in EAX at the call), then a tail jump into slot 48 (+0xC0), which
// pops its one argument and returns to our caller.
__declspec(naked) uint32_t __fastcall F53E370_Vf48(void* /*self*/, void* /*edx*/, uint32_t /*a*/) {
    __asm {
        mov  eax, dword ptr [ecx]
        jmp  dword ptr [eax + 0xC0]
    }
}
} // namespace

uint32_t __fastcall FUN_0053e370(void* self, uint32_t entryEax) {
    if (h2::rd<uint8_t>(self, 0x123) == 0) return entryEax & 0xFFFFFF00u;
    const uint8_t done = h2::rd<uint8_t>(self, 0x122);
    if (done != 0) return (entryEax & 0xFFFFFF00u) | done;
    uint8_t* row = static_cast<uint8_t*>(self) + 0x86;
    for (int i = 0; i < 4; ++i, row += 0x18) {
        h2::vcall<void>(h2::rdp(row - 8, 0), 151);
        h2::vcall<void>(h2::rdp(row, 0), 151);
        h2::vcall<void>(h2::rdp(row - 4, 0), 151);
        h2::vcall<void>(h2::rdp(row + 4, 0), 151);
    }
    const uint32_t r = F53E370_Vf48(self, nullptr, 0x00691878u);
    h2::wr<uint8_t>(self, 0x122, 1);
    return r;
}

} // namespace h2::impl
