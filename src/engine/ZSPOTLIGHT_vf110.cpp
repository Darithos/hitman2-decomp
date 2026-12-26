// ZSPOTLIGHT vtable slot 110 -- 0x00442E70 -- read the light's properties from a property stream: the base (ZLIGHT) part, then (when the stream says so) three skipped values.
//
//   uint32_t __thiscall ZSPOTLIGHT_vf110(ZSPOTLIGHT* this, void* stream);          // RET 4; EAX = the result of the LAST call (0x005BF900), see below
//
// 0x00442B80(this, stream)                          (__thiscall, RET 4: the ZLIGHT base read; result ignored)
// r = 0x005BF8E0(stream)                            (__thiscall on the stream, no stack args; only AL is tested: AL == 1 means "a record follows")
// if (AL(r) == 1) {                                 (`cmp al,1 ; jnz`)
//     r = 0x005C0150(stream, &v0, 1); 0x005C0150(stream, &v1, 1); r = 0x005C0150(stream, &v2, 1);     (__thiscall, RET 8: read 1 value into the dest; the three values are
// }                                                  never used afterwards; the third call's result is the EAX at the next call)
// return 0x005BF900(stream)                         (__thiscall, no stack args; its EAX stays in EAX at the RET and callers may read it)
//
// EAX AT THE RET: 0x005BF900 does not always write EAX. When the record byte is 0xFF it returns straight away with `mov al,[edx]` as the only write, i.e. EAX = (EAX AT ITS ENTRY &
// 0xFFFFFF00) | 0xFF. The EAX at its entry is, in the original, the result of the previous call: 0x005BF8E0 when AL != 1 (the `jnz` goes straight to the call; `mov ecx,esi` only changes
// ECX), else the result of the third 0x005C0150. A C++ call cannot choose EAX, so the call goes through a small naked thunk that loads ECX and EAX first
// (ZSPOTLIGHT_vf110_CallEax0), and both candidate results are captured in full (0x005BF8E0 starts with `mov eax,[ecx+4]` and 0x005C0150 ends every path in a full `movzx eax,al`
// chain, so both always return a complete EAX of their own and do not need a thunk).
//
// LOCALS: the original passes the addresses of three dwords (its two 4-byte locals and, as MSVC reuses the dead argument slot, [esp+arg]); 0x005C0150 with count 1 writes exactly one
// dword to its dest (`fstp dword [ebx]` / `mov [ebx],edx`, ebp = 1 -> one pass), so three distinct dwords are all the room it needs.
// Verified in the function lab (tests/lab/ZSPOTLIGHT_vf110.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZSPOTLIGHT_vf110_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZSPOTLIGHT_vf110(void* self, void* /*edx*/, void* stream) {
    h2::callThis<uint32_t>(0x00442B80, self, stream);
    uint32_t r = h2::callThis<uint32_t>(0x005BF8E0, stream);
    uint32_t loc[3];
    if ((r & 0xFFu) == 1u) {
        h2::callThis<uint32_t>(0x005C0150, stream, &loc[0], 1u);
        h2::callThis<uint32_t>(0x005C0150, stream, &loc[1], 1u);
        r = h2::callThis<uint32_t>(0x005C0150, stream, &loc[2], 1u);
    }
    return ZSPOTLIGHT_vf110_CallEax0(h2::resolveCall(0x005BF900), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream)), r);
}

} // namespace h2::impl
