// ZWINDOW::vf110 -- 0x004C3FE0 -- load-from-stream handler: base handler 0x0042F6C0, read this+0x60, and when the stream's chunk type is 8 also this+0x64; then finish the chunk.
//
//   uint32_t __thiscall ZWINDOW_vf110(ZWINDOW* this, void* stream);          // RET 4; EAX = whatever 0x005BF900 left in EAX (the LAST call; callers may read it)
//
// 0x0042F6C0(this, stream)               (__thiscall, RET 4: forwards ECX to 0x0043F860 itself, so `this` matters; result ignored)
// 0x005C0240(stream, this+0x60, 1)       (__thiscall, RET 8; a `jmp 0x005C0460` thunk -- the stream reader that fills the address; result ignored: 0x005BF8E0 overwrites EAX)
// k = 0x005BF8E0(stream)                 (__thiscall, no stack args, plain RET; the chunk type is returned in AL only: only the low byte is compared)
// if (AL(k) == 8) k = 0x005C0240(stream, this+0x64, 1)
// return 0x005BF900(stream)              (__thiscall, no stack args, plain RET; the stream's end-of-chunk skip)
//
// EAX AT THE RET: 0x005BF900 does not always write EAX. When its first record byte is 0xFF it returns straight away with `mov al,[edx]` as the only write, i.e. EAX = (EAX AT ITS
// ENTRY & 0xFFFFFF00) | 0xFF. The EAX at its entry is, in the original, the result of the previous call (nothing touches EAX between them): the second 0x005C0240's (= 0x005C0460's)
// when AL(k) == 8, else the 0x005BF8E0 result k in FULL (both callees write all of EAX before their ret; so k is taken as a uint32_t, not as the uint8_t the compare needs). A C++
// call cannot choose EAX, so the call goes through a small naked thunk that loads ECX and EAX first.
// Verified in the function lab (tests/lab/ZWINDOW_vf110.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZWINDOW_vf110_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZWINDOW_vf110(void* self, void* /*edx*/, void* stream) {
    const uint32_t me = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    h2::callThis<void>(0x0042F6C0, self, stream);
    h2::callThis<void>(0x005C0240, stream, me + 0x60u, 1u);
    uint32_t k = h2::callThis<uint32_t>(0x005BF8E0, stream);                  // full EAX kept: it is the entry EAX of 0x005BF900 on the not-8 path
    if ((k & 0xFFu) == 8u) k = h2::callThis<uint32_t>(0x005C0240, stream, me + 0x64u, 1u);
    return ZWINDOW_vf110_CallEax0(h2::resolveCall(0x005BF900), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream)), k);
}

} // namespace h2::impl
