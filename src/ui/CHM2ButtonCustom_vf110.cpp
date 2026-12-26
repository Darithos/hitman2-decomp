// CHM2ButtonCustom vtable slot 110 -- 0x00534700 -- load from a stream: the CHM2Button part, then five dwords (this+0xC4 .. this+0xD4) read one by one, then a skip.
//
//   uint32_t __thiscall CHM2ButtonCustom_vf110(CHM2ButtonCustom* this, ZStream* stream);     // RET 4; EAX = the result of the LAST call (0x005BF900), see below
//
// callThis(0x00534310, this, stream);                                    // CHM2Button_vf110 (RET 4); result ignored
// for off in {0xC4, 0xC8, 0xCC, 0xD0, 0xD4}: callThis(0x005C0240, stream, this + off, 1);   // stream->ReadValue(dst, 1): a `jmp 0x005C0460` thunk, RET 8; ECX = stream
// return callThis(0x005BF900, stream);                                   // stream->SkipRecord(), RET (no stack args)
//
// EAX AT THE RET: 0x005BF900 does not always write EAX. When its first record byte is 0xFF it returns straight away with `mov al,[edx]` as the only write, i.e.
// EAX = (EAX at ITS ENTRY & 0xFFFFFF00) | 0xFF, and the EAX at its entry is the result of the fifth 0x005C0240 call (nothing touches EAX between that call and
// the `call 0x005BF900`). A C++ call cannot choose EAX, so the call goes through a small naked thunk that loads EAX with that result first (CallThisEax0;
// same pattern as ZLNKOBJ_vf110). Every other callee result is ignored. Verified in the function lab (tests/lab/CHM2ButtonCustom_vf110.cpp). Not hooked into the game.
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

uint32_t __fastcall CHM2ButtonCustom_vf110(void* self, void* /*edx*/, void* stream) {
    uint8_t* const me = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x00534310, self, stream);
    h2::callThis<uint32_t>(0x005C0240, stream, me + 0xC4, 1u);
    h2::callThis<uint32_t>(0x005C0240, stream, me + 0xC8, 1u);
    h2::callThis<uint32_t>(0x005C0240, stream, me + 0xCC, 1u);
    h2::callThis<uint32_t>(0x005C0240, stream, me + 0xD0, 1u);
    const uint32_t r5 = h2::callThis<uint32_t>(0x005C0240, stream, me + 0xD4, 1u);
    return CallThisEax0(h2::resolveCall(0x005BF900), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream)), r5);
}

} // namespace h2::impl
