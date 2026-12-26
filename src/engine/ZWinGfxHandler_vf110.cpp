// ZWinGfxHandler vtable slot 110 -- 0x004BC010 -- load from a property stream: the base part (0x0042F6C0), then the dwords at +0x60..+0x9C.
//
//   uint32_t __thiscall ZWinGfxHandler_vf110(ZWinGfxHandler* this, ZStream* stream);     // RET 4; EAX = the result of the last call (0x005BF900), see below
//
// callThis(0x0042F6C0, this, stream)                     (base load, RET 4; result ignored)
// callThis(0x005C0240, stream, this+off, 1)              (typed-value read: `jmp 0x005C0460`, __thiscall(stream, uint32_t* dst, int n), RET 8) for off = 0x60, 0x64, 0x68, 0x6C
// r = callThis(0x005BF8E0, stream)                       (peek the next tag; __thiscall, no stack args, plain RET; only AL is compared with 8)
// if (AL(r) == 8) callThis(0x005C0240, stream, this+0x70, 1)  else  *(uint32_t*)(this+0x70) = 0
// callThis(0x005C0240, stream, this+off, 1)              for off = 0x74, 0x78, 0x7C, 0x80, 0x84, 0x88, 0x8C, 0x90, 0x94
// callThis(0x005C06F0, stream, this+0x98)                (read a pointer-style value: __thiscall(stream, uint32_t* dst), RET 4)
// r2 = callThis(0x005C06F0, stream, this+0x9C)
// return 0x005BF900(stream)                              (__thiscall, no stack args, plain RET; the result stays in EAX)
//
// EAX AT THE RET: 0x005BF900 does not always write EAX. When its first record byte is 0xFF it returns straight away with `mov al,[edx]` as the only write, i.e. EAX = (EAX AT ITS
// ENTRY & 0xFFFFFF00) | 0xFF. The EAX at its entry is, in the original, the result r2 of the second 0x005C06F0 call (only `mov ecx,esi` sits between). 0x005C06F0 writes EAX completely
// on every path (movzx eax,al / the table byte / xor eax,eax before each ret), so r2 does not depend on the caller's EAX. A C++ call cannot choose EAX, so the last call goes through a
// small naked thunk that loads ECX and EAX first (ZWinGfxHandler_vf110_CallEax0).
// Verified in the function lab (tests/lab/ZWinGfxHandler_vf110.cpp): the 0x005BF900 mock is a naked pass-through that sometimes returns the entry EAX with only AL replaced.
// Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZWinGfxHandler_vf110_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZWinGfxHandler_vf110(void* self, void* /*edx*/, void* stream) {
    uint8_t* const obj = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x0042F6C0, self, stream);
    h2::callThis<uint32_t>(0x005C0240, stream, obj + 0x60, 1u);
    h2::callThis<uint32_t>(0x005C0240, stream, obj + 0x64, 1u);
    h2::callThis<uint32_t>(0x005C0240, stream, obj + 0x68, 1u);
    h2::callThis<uint32_t>(0x005C0240, stream, obj + 0x6C, 1u);
    const uint32_t tag = h2::callThis<uint32_t>(0x005BF8E0, stream);
    if ((tag & 0xFFu) == 8u) {
        h2::callThis<uint32_t>(0x005C0240, stream, obj + 0x70, 1u);
    } else {
        wr<uint32_t>(self, 0x70, 0u);
    }
    h2::callThis<uint32_t>(0x005C0240, stream, obj + 0x74, 1u);
    h2::callThis<uint32_t>(0x005C0240, stream, obj + 0x78, 1u);
    h2::callThis<uint32_t>(0x005C0240, stream, obj + 0x7C, 1u);
    h2::callThis<uint32_t>(0x005C0240, stream, obj + 0x80, 1u);
    h2::callThis<uint32_t>(0x005C0240, stream, obj + 0x84, 1u);
    h2::callThis<uint32_t>(0x005C0240, stream, obj + 0x88, 1u);
    h2::callThis<uint32_t>(0x005C0240, stream, obj + 0x8C, 1u);
    h2::callThis<uint32_t>(0x005C0240, stream, obj + 0x90, 1u);
    h2::callThis<uint32_t>(0x005C0240, stream, obj + 0x94, 1u);
    h2::callThis<uint32_t>(0x005C06F0, stream, obj + 0x98);
    const uint32_t r2 = h2::callThis<uint32_t>(0x005C06F0, stream, obj + 0x9C);
    return ZWinGfxHandler_vf110_CallEax0(h2::resolveCall(0x005BF900), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream)), r2);
}

} // namespace h2::impl
