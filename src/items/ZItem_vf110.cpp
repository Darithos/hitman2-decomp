// ZItem vtable slot 110 -- 0x00473580 -- base-class part, then two calls on the argument object. Returns the last call's result.
//
//   uint32_t __thiscall ZItem_vf110(ZItem* this, ZObj* obj);      // RET 4; EAX = the 0x005BF900 result, see below
//
// 1. 0x0043F860 (thiscall, ECX = this) with (obj)                          (result ignored)
// 2. 0x005C0240 (thiscall, ECX = obj; a jmp thunk to 0x005C0460) with (this + 0x60, 1)     (callee pops 8; result kept: it is EAX at step 3)
// 3. return 0x005BF900 (thiscall, ECX = obj, no arguments)                   <- EAX = its result (the original is not void)
//
// EAX AT THE RET: 0x005BF900 does not always write EAX. When its first record byte is 0xFF it returns straight away with `mov al,[edx]` as the only write, i.e. EAX = (EAX AT ITS
// ENTRY & 0xFFFFFF00) | 0xFF. The EAX at its entry is, in the original, the result of the 0x005C0240 call (only `mov ecx,edi` sits between them). A C++ call cannot choose EAX,
// so the call goes through a small naked thunk that loads ECX and EAX first (ZItem_vf110_CallEax0).
//
// Verified in the function lab (tests/lab/ZItem_vf110.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZItem_vf110_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZItem_vf110(void* self, void* /*edx*/, void* obj) {
    h2::callThis<uint32_t>(0x0043F860, self, obj);
    const uint32_t r = h2::callThis<uint32_t>(0x005C0240, obj, static_cast<void*>(static_cast<uint8_t*>(self) + 0x60), 1u);
    return ZItem_vf110_CallEax0(h2::resolveCall(0x005BF900), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(obj)), r);
}

} // namespace h2::impl
