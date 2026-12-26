// ZIKLNKOBJ::vf237 -- 0x00471550 -- vf236(0, 0, 0, 0, -1), then flag byte this->0x136 = 1.
//
//   uint32_t __thiscall ZIKLNKOBJ_vf237(ZIKLNKOBJ* this);                                             // RET; EAX = the result of vf236 (full register), see below
//
// r = this.vf236(0, 0, 0, 0, 0xFFFFFFFF);  this->0x136 = 1;  return r;
// (The original builds the five arguments with SUB ESP,0x10 + stores + one PUSH; the callee pops all 20 bytes.)
//
// EAX AT THE RET (it was declared void until 2026-10-11): the result of vf236 is still in EAX at the RET (only POPs and the byte store follow), so it is the result of this function.
// vf236 (0x004712E0, the only implementation) can return WITHOUT writing all of EAX: when this->0x136 is already non-zero it does `MOV AL,[ESI+0x136]` and leaves at once, i.e.
// EAX = (EAX AT ITS ENTRY & 0xFFFFFF00) | this->0x136. The EAX at its entry is, in the original, 0 (`XOR EAX,EAX` sits before the argument stores and nothing changes it before
// the CALL). A C++ call cannot choose EAX, so the call goes through a small naked thunk that pushes the five arguments, clears EAX and calls the slot (Call236).
// Verified in the function lab (tests/lab/ZIKLNKOBJ_vf237.cpp, full EAX compared, mock of slot 236 sometimes returns only AL like the real callee). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, self ; push -1, 0, 0, 0, 0 ; xor eax, eax ; call fn   -- __thiscall original with five stack arguments (0, 0, 0, 0, 0xFFFFFFFF), entered with EAX = 0
// (the callee pops the five arguments).
__declspec(naked) uint32_t __stdcall ZIKLNKOBJ_vf237_Call236(uintptr_t fn, void* self) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        push -1
        push 0
        push 0
        push 0
        push 0
        xor  eax, eax
        call edx
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZIKLNKOBJ_vf237(void* self, void* /*edx*/) {
    void** const vt = reinterpret_cast<void**>(static_cast<uintptr_t>(rd<uint32_t>(self, 0)));
    const uint32_t r = ZIKLNKOBJ_vf237_Call236(reinterpret_cast<uintptr_t>(vt[236]), self);
    wr<uint8_t>(self, 0x136, 1);
    return r;
}

} // namespace h2::impl
