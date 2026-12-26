// ZInstance vtable slot 110 -- 0x00442340 -- forward the argument object to the ZGROUP base method, then hand it the address of this+0x5C and finish with a call on it.
//
//   uint32_t __thiscall ZInstance_vf110(ZInstance* this, void* obj);                  // RET 4; EAX = the result of the LAST call, 0x005BF900(obj)
//
// 0x0043F860(this, obj)                  (__thiscall, one stack arg, RET 4; result ignored)
// r = 0x005C0240(obj, this + 0x5C, 1)    (a 5-byte jmp thunk to 0x005C0460: __thiscall on obj, two stack args, RET 8; its result IS used, see below)
// return 0x005BF900(obj)                 (__thiscall, no stack args, plain RET; the original is NOT void: its EAX is this call's result)
//
// EAX AT THE RET: 0x005BF900 does not always write EAX. When its first record byte is 0xFF it returns straight away with `mov al,[edx]` as the only write, i.e. EAX = (EAX AT ITS
// ENTRY & 0xFFFFFF00) | 0xFF, and the EAX at its entry is, in the original, the result of the 0x005C0240 call (only `mov ecx,edi` in between; 0x005C0460 always ends with `movzx eax,al`,
// so its result is a real full EAX). A C++ call cannot choose EAX, so the call goes through a small naked thunk that loads ECX and EAX first.
// Verified in the function lab (tests/lab/ZInstance_vf110.cpp): the 0x005BF900 mock is a naked pass-through that sometimes returns the entry EAX with only AL replaced; full EAX compared.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZInstance_vf110_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZInstance_vf110(void* self, void* /*edx*/, void* obj) {
    h2::callThis<void>(0x0043F860, self, obj);
    const uint32_t r = h2::callThis<uint32_t>(0x005C0240, obj, static_cast<uint8_t*>(self) + 0x5C, 1u);
    return ZInstance_vf110_CallEax0(h2::resolveCall(0x005BF900), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(obj)), r);
}

} // namespace h2::impl
