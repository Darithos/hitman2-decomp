// ZHM2OverlayCamera vtable slot 110 -- 0x004EF550 -- read the overlay's saved properties from a stream, then call 0x005BF900 on the stream.
//
//   uint32_t __thiscall ZHM2OverlayCamera_vf110(ZHM2OverlayCamera* this, void* stream);   // RET 4; EAX = the result of the LAST call (0x005BF900 on the stream), see below
//
// this->0x0C = 0x006AEEF4                                  (ClassInfo of ZHM2OverlayCamera; stored BEFORE the base call)
// 0x004300F0(this, stream)                                 -- __thiscall, 1 stack argument (RET 4); result ignored (EAX is overwritten by the next argument setup)
// 0x005C0240(stream, this + 0x192, 1)                      -- `jmp 0x005C0460` (RET 8): read 1 dword into this+0x192; result ignored
// r = 0x005C0150(stream, this + 0x196, 1)                  -- __thiscall on the stream, RET 8: read 1 float into this+0x196; result kept: it is EAX when 0x005BF900 is called
// return 0x005BF900(stream)                                -- __thiscall on the stream, no stack args
//
// EAX AT THE RET: 0x005BF900 does not always write EAX. When its first record byte is 0xFF it returns straight away with `mov al,[edx]` as the only write, i.e. EAX = (EAX AT ITS
// ENTRY & 0xFFFFFF00) | 0xFF. The EAX at its entry is, in the original, the result of the 0x005C0150 call (only `mov ecx,edi` sits between them). A C++ call cannot choose EAX,
// so the call goes through a small naked thunk that loads ECX and EAX first (ZHM2OverlayCamera_vf110_CallEax0). 0x005C0150 writes ALL of EAX on every path to its RET (`movzx eax,..`,
// `xor eax,eax`; read in decomp/lab/005C0150.asm), so its result is a plain value.
//
// Verified in the function lab (tests/lab/ZHM2OverlayCamera_vf110.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZHM2OverlayCamera_vf110_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZHM2OverlayCamera_vf110(void* self, void* /*edx*/, void* stream) {
    wr<uint32_t>(self, 0x0C, 0x006AEEF4u);
    h2::callThis<uint32_t>(0x004300F0, self, stream);
    uint8_t* const base = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x005C0240, stream, base + 0x192, 1u);
    const uint32_t r = h2::callThis<uint32_t>(0x005C0150, stream, base + 0x196, 1u);
    return ZHM2OverlayCamera_vf110_CallEax0(h2::resolveCall(0x005BF900), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream)), r);
}

} // namespace h2::impl
