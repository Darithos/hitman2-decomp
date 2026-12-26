// ZFONT vtable slot 110 -- 0x004C05F0 -- load from a stream: the ZWINOBJ part (0x004B9410), then skip a record (0x005BF900).
//
//   uint32_t __thiscall ZFONT_vf110(ZFONT* this, ZStream* stream);               // RET 4; EAX = the result of the LAST call 0x005BF900 (see below)
//
// callThis(0x004B9410, this, stream);                                          // ZWINOBJ_vf110 (RET 4); its result is the EAX that the next callee is entered with
// return callThis(0x005BF900, stream);                                         // stream->SkipRecord() (RET 0), this = the stream argument
//
// EAX AT THE RET: 0x005BF900 does not always write EAX. When the current record byte is 0xFF it returns straight away with `mov al,[edx]` as the only write, i.e.
// EAX = (EAX at ITS ENTRY & 0xFFFFFF00) | 0xFF, and the EAX at its entry is the 0x004B9410 result (nothing touches EAX between `call 0x004b9410` and the next call:
// only `mov ecx,esi`). A C++ call cannot choose EAX, so the last call goes through a small naked thunk that loads ECX and EAX first (CallThisEax0).
// (0x004B9410 itself ends in a `call 0x005BF900` on every path, entered with a freshly loaded EAX, so this function's result does not depend on the caller's EAX at entry.)
// Verified in the function lab (tests/lab/ZFONT_vf110.cpp). Not hooked into the game.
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

uint32_t __fastcall ZFONT_vf110(void* self, void* /*edx*/, void* stream) {
    const uint32_t r = h2::callThis<uint32_t>(0x004B9410, self, stream);
    return CallThisEax0(h2::resolveCall(0x005BF900), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream)), r);
}

} // namespace h2::impl
