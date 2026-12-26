// ZLINEOBJ vtable slot 110 -- 0x004C0BE0 -- load from a property stream: the ZCHAROBJ part, then one int into this+0x12C, then skip the record.
//
//   uint32_t __thiscall ZLINEOBJ_vf110(ZLINEOBJ* this, void* stream);                 // RET 4; EAX = the result of the last call (0x005BF900), see below
//
// callThis(0x004BB160, this, stream);                         // ZCHAROBJ_vf110 (the base read), __thiscall, RET 4; result ignored
// r = callThis(0x005C0460, stream, this + 0x12C, 1);          // __thiscall on the stream, RET 8: read 1 int into this+0x12C; its result is the EAX 0x005BF900 is entered with
// return 0x005BF900(stream);                                  // __thiscall, no stack args; its EAX stays in EAX at the RET and callers may read it
//
// EAX AT THE RET: 0x005BF900 does not always write EAX. When its first record byte is 0xFF it returns straight away with `mov al,[edx]` as the only write, i.e. EAX = (EAX AT ITS ENTRY &
// 0xFFFFFF00) | 0xFF. The EAX at its entry is, in the original, the result of the 0x005C0460 call (only `mov ecx,edi` sits between them). A C++ call cannot choose EAX, so the call goes
// through a small naked thunk that loads ECX and EAX first (ZLINEOBJ_vf110_CallEax0). 0x005C0460 itself writes EAX on every path (`movzx eax,..` / `lea` chains before its single RET) so its
// result does not depend on the EAX it is entered with. Same pattern as ZItemAmmo_vf110.
// Verified in the function lab (tests/lab/ZLINEOBJ_vf110.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZLINEOBJ_vf110_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZLINEOBJ_vf110(void* self, void* /*edx*/, void* stream) {
    h2::callThis<uint32_t>(0x004BB160, self, stream);
    const uint32_t r = h2::callThis<uint32_t>(0x005C0460, stream, static_cast<uint8_t*>(self) + 0x12C, 1u);
    return ZLINEOBJ_vf110_CallEax0(h2::resolveCall(0x005BF900), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream)), r);
}

} // namespace h2::impl
