// ZMoveOnSpline::vf110 -- 0x00592530 -- load: base-class load (ZGROUP), then read three optional dword fields out of the stream.
//
//   uint32_t __thiscall ZMoveOnSpline_vf110(ZMoveOnSpline* this, Stream* stream);       // RET 4; EAX = the result of the final 0x005BF900 call, see below
//
// Stream = the object with the mode getter 0x005BF8E0 (__thiscall, no args; the mode is AL, only AL is compared) and the record skipper 0x005BF900 (__thiscall, no args).
//   0x0043F860(this, stream)                       (ZGROUP::vf110, __thiscall RET 4)
//   0x005C0240(stream, this+0xD2, 1)               (__thiscall RET 8 = 2 stack args; it is a 5-byte `jmp 0x005C0460` thunk that reads 1 dword into the pointer)
//   0x005C0240(stream, this+0xDA, 1)
//   mode = 0x005BF8E0(stream)
//   if ((uint8_t)mode == 0x0B) 0x005C0240(stream, this+0xEA, 1);  else this->0xEA = 0;
//   return 0x005BF900(stream)                      (__thiscall, no args)
//
// EAX AT THE RET: the result of the LAST call (0x005BF900). That callee does not always write EAX: when its first record byte is 0xFF it returns straight away with
// `mov al,[edx]` as the only write, i.e. EAX = (EAX AT ITS ENTRY & 0xFFFFFF00) | 0xFF. The EAX at its entry is the result of the previous call: 0x005C0240's on the mode==0x0B
// path, 0x005BF8E0's (the full EAX, not just AL) on the other path (the store of 0 to this->0xEA does not touch EAX). A C++ call cannot choose EAX, so the call goes through a small
// naked thunk that loads ECX and EAX first (CallThisEax0). The earlier results (0x0043F860, the first two 0x005C0240) are overwritten before anything reads EAX.
// Verified in the function lab (tests/lab/ZMoveOnSpline_vf110.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall CallThisEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZMoveOnSpline_vf110(void* self, void* /*edx*/, void* stream) {
    uint8_t* const p = static_cast<uint8_t*>(self);
    const uint32_t streamBits = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream));
    h2::callThis<uint32_t>(0x0043F860, self, stream);
    h2::callThis<uint32_t>(0x005C0240, stream, p + 0xD2, 1u);
    h2::callThis<uint32_t>(0x005C0240, stream, p + 0xDA, 1u);
    const uint32_t mode = h2::callThis<uint32_t>(0x005BF8E0, stream);          // full EAX kept: it is EAX at the final call on the "else" path
    if ((mode & 0xFFu) == 0x0Bu) {
        const uint32_t r = h2::callThis<uint32_t>(0x005C0240, stream, p + 0xEA, 1u);
        return CallThisEax0(h2::resolveCall(0x005BF900), streamBits, r);
    }
    wr<uint32_t>(self, 0xEA, 0u);
    return CallThisEax0(h2::resolveCall(0x005BF900), streamBits, mode);
}

} // namespace h2::impl
