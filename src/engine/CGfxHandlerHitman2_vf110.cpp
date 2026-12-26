// CGfxHandlerHitman2 vtable slot 110 -- 0x00533BA0 -- load: the ZWinGfxHandler part first (0x004BC010), then the dword at +0xA0 and, when the next stream tag is 8, the dword at +0xA4.
//
//   uint32_t __thiscall CGfxHandlerHitman2_vf110(CGfxHandlerHitman2* this, ZStream* stream);   // RET 4; EAX = the result of the last call (0x005BF900), see below
//
// callThis(0x004BC010, this, stream)                      (ZWinGfxHandler_vf110, RET 4; result ignored)
// callThis(0x005C0240, stream, this+0xA0, 1)              (typed-value read: `jmp 0x005C0460` thunk, __thiscall(stream, uint32_t* dst, int n), RET 8; reads 1 dword into this+0xA0)
// r = callThis(0x005BF8E0, stream)                        (peek the next tag; __thiscall, no stack args, plain RET; only AL is compared)
// if (AL(r) == 8) r = callThis(0x005C0240, stream, this+0xA4, 1)
// return callThis(0x005BF900, stream)                     (skip to the next value; __thiscall, no stack args, plain RET)
//
// EAX AT THE RET: 0x005BF900 does not always write EAX. When its first record byte is 0xFF it returns straight away with `mov al,[edx]` as the only write, i.e. EAX = (EAX AT ITS
// ENTRY & 0xFFFFFF00) | 0xFF. The EAX at its entry is, in the original, the result of the last call before it (only `mov ecx,esi` sits between): the 0x005BF8E0 result when the tag was
// not 8, else the result of the second 0x005C0240 call. Both of those callees write EAX completely on every path (0x005BF8E0 starts with `mov eax,[ecx+4]`; 0x005C0460 ends with
// movzx eax,al), so `r` does not depend on the caller's EAX. A C++ call cannot choose EAX, so the last call goes through a small naked thunk that loads ECX and EAX first.
// Verified in the function lab (tests/lab/CGfxHandlerHitman2_vf110.cpp): the 0x005BF900 mock is a naked pass-through that sometimes returns the entry EAX with only AL replaced.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall CGfxHandlerHitman2_vf110_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall CGfxHandlerHitman2_vf110(void* self, void* /*edx*/, void* stream) {
    h2::callThis<uint32_t>(0x004BC010, self, stream);
    h2::callThis<uint32_t>(0x005C0240, stream, static_cast<uint8_t*>(self) + 0xA0, 1u);
    uint32_t r = h2::callThis<uint32_t>(0x005BF8E0, stream);                                   // cmp al,8
    if ((r & 0xFFu) == 8u) {
        r = h2::callThis<uint32_t>(0x005C0240, stream, static_cast<uint8_t*>(self) + 0xA4, 1u);
    }
    return CGfxHandlerHitman2_vf110_CallEax0(h2::resolveCall(0x005BF900), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream)), r);
}

} // namespace h2::impl
