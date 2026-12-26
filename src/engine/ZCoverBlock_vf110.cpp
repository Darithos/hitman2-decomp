// ZCoverBlock vtable slot 110 -- 0x0050F590 -- property-stream load: run the base (ZWaypointCover) load, then, when the next record is a float (type 2), read one float into this+0x21, then skip the record.
//
//   uint32_t __thiscall ZCoverBlock_vf110(ZCoverBlock* this, void* stream);     // RET 4; EAX = the result of the LAST call (0x005BF900), see below
//
// 0x0050ED50(this, stream)                            (__thiscall, 1 stack arg, RET 4: base load = ZWaypointCover_vf110; result ignored, the next call overwrites EAX)
// r = 0x005BF8E0(stream)                              (__thiscall on the stream, no stack args: type byte of the next property in AL; only AL is compared, EAX keeps junk above it)
// if (AL(r) == 2) r = 0x005C0150(stream, this + 0x21, 1);   (__thiscall, 2 stack args, RET 8: reads ONE float into the 4 bytes at this+0x21 (unaligned); its result becomes the new EAX)
// return 0x005BF900(stream);                          (__thiscall on the stream, no stack args: skips the record; its EAX stays in EAX at the RET and callers may read it)
//
// EAX AT THE RET: 0x005BF900 does not always write EAX. When its first record byte is 0xFF it returns straight away with `mov al,[edx]` as the only write, i.e. EAX =
// (EAX AT ITS ENTRY & 0xFFFFFF00) | 0xFF. The EAX at its entry is, in the original, the result of the last call before it (0x005C0150 when the type was 2, else 0x005BF8E0; only
// `mov ecx,esi` sits between). A C++ call cannot choose EAX, so the last call goes through a small naked thunk that loads ECX and EAX first (same thunk as ZDebugGeom_vf110).
// The two callees whose result can be that entry EAX were read in the asm: 0x005BF8E0 writes EAX completely on every path (`mov eax,[ecx+4]` / `mov eax,[ecx+8]` before the `mov al`/`or al`)
// and 0x005C0150 ends every path with `movzx eax,al ; dec eax` (plus a table lookup or `xor eax,eax`), so a plain call that keeps the result is exact for both.
// Verified in the function lab (tests/lab/ZCoverBlock_vf110.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZCoverBlock_vf110_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZCoverBlock_vf110(void* self, void* /*edx*/, void* stream) {
    h2::callThis<uint32_t>(0x0050ED50, self, stream);
    uint32_t r = h2::callThis<uint32_t>(0x005BF8E0, stream);
    if ((r & 0xFFu) == 2u)
        r = h2::callThis<uint32_t>(0x005C0150, stream, static_cast<uint8_t*>(self) + 0x21, 1u);
    return ZCoverBlock_vf110_CallEax0(h2::resolveCall(0x005BF900), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream)), r);
}

} // namespace h2::impl
