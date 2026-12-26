// ZLightOverlay vtable slot 110 -- 0x0047AEF0 -- read the overlay's properties from a property stream: three floats, a seek back, then 19 dwords into this+0x24, then skip to the next record.
//
//   uint32_t __thiscall ZLightOverlay_vf110(ZLightOverlay* this, void* stream);     // RET 4; EAX = the result of the LAST call (0x005BF900), see below
//
// 0x0047E340(this, stream)                          (__thiscall, one stack arg, RET 4 (a bare `ret 4` stub); result ignored)
// 0x005C0150(stream, this + 0x18, 1)                (__thiscall on the stream, RET 8: read 1 value into the dest; result ignored)
// 0x005C0150(stream, this + 0x20, 1)
// 0x005C0150(stream, this + 0x1C, 1)
// 0x005BFDD0(stream, -1)                            (__thiscall on the stream, RET 4: seek back one record; result ignored)
// r = 0x005C0240(stream, this + 0x24, 0x13)         (__thiscall on the stream, RET 8: a `jmp 0x005C0460`; reads 0x13 = 19 ints into this+0x24..0x6F; its result is the EAX of the next call)
// return 0x005BF900(stream)                         (__thiscall, no stack args; its EAX stays in EAX at the RET and callers may read it)
//
// EAX AT THE RET: 0x005BF900 does not always write EAX. When the current record byte is 0xFF it returns straight away with `mov al,[edx]` as the only write, i.e. EAX = (EAX AT ITS
// ENTRY & 0xFFFFFF00) | 0xFF. The EAX at its entry is, in the original, the result of the 0x005C0240 call (only `mov ecx,esi` sits between them; 0x005C0460 always ends with a full
// `movzx eax, al` write, so the chain does not reach back to the caller's EAX; 0x0047E340 is a bare `ret 4` and its EAX is overwritten). A C++ call cannot choose EAX, so 0x005BF900
// is called through a small naked thunk that loads ECX and EAX first (ZLightOverlay_vf110_CallEax0).
// Verified in the function lab (tests/lab/ZLightOverlay_vf110.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZLightOverlay_vf110_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZLightOverlay_vf110(void* self, void* /*edx*/, void* stream) {
    h2::callThis<void>(0x0047E340, self, stream);
    h2::callThis<uint32_t>(0x005C0150, stream, static_cast<uint8_t*>(self) + 0x18, 1u);
    h2::callThis<uint32_t>(0x005C0150, stream, static_cast<uint8_t*>(self) + 0x20, 1u);
    h2::callThis<uint32_t>(0x005C0150, stream, static_cast<uint8_t*>(self) + 0x1C, 1u);
    h2::callThis<uint32_t>(0x005BFDD0, stream, 0xFFFFFFFFu);
    const uint32_t r = h2::callThis<uint32_t>(0x005C0240, stream, static_cast<uint8_t*>(self) + 0x24, 0x13u);
    return ZLightOverlay_vf110_CallEax0(h2::resolveCall(0x005BF900), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream)), r);
}

} // namespace h2::impl
