// ZHITMAN2 vtable slot 110 -- 0x00513340 -- load: run the base load 0x0045BE50 on the stream, read one byte into this+0xC91 through the stream, skip the record.
//
//   uint32_t __thiscall ZHITMAN2_vf110(ZHITMAN2* this, ZStream* stream);   // RET 4; EAX = the result of the LAST call (0x005BF900), see below
//
// callThis(0x0045BE50, this, stream);                                      // base load, result discarded
// r = callThis(0x005C0240, stream, this + 0xC91, 1);                       // stream->Read(dst, count=1): __thiscall, RET 8 (the 5-byte `jmp 0x005C0460` thunk)
// return callThis(0x005BF900, stream);                                     // stream->SkipRecord(), the original's last call
//
// EAX AT THE RET: 0x005BF900 does not always write EAX. When its first record byte is 0xFF it returns straight away with `mov al,[edx]` as the only write, i.e. EAX = (EAX at
// ITS ENTRY & 0xFFFFFF00) | 0xFF, and the EAX at its entry is the result of the 0x005C0240 call (only `mov ecx,edi` sits in between). A C++ call cannot choose EAX, so the call
// goes through a small naked thunk that loads EAX with that result first (CallThisEax0, same helper as ZLNKOBJ_vf110).
// Verified in the function lab (tests/lab/ZHITMAN2_vf110.cpp). Not hooked into the game.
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

uint32_t __fastcall ZHITMAN2_vf110(void* self, void* /*edx*/, void* stream) {
    h2::callThis<uint32_t>(0x0045BE50, self, stream);
    const uint32_t r = h2::callThis<uint32_t>(0x005C0240, stream, static_cast<uint8_t*>(self) + 0xC91, 1u);
    return CallThisEax0(h2::resolveCall(0x005BF900), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream)), r);
}

} // namespace h2::impl
