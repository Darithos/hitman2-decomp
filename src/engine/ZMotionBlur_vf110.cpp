// ZMotionBlur vtable slot 110 -- 0x0042EE70 -- read the object's properties from a property stream: base read, then 16 values into this+0x470, then skip to the next record.
//
//   uint32_t __thiscall ZMotionBlur_vf110(ZMotionBlur* this, void* stream);                // RET 4; EAX = the result of the last call (0x005BF900), see below
//
// 0x0047E340(this, stream)                          (__thiscall, one stack arg, RET 4 (a bare `ret 4` stub); result ignored)
// r = 0x005C0240(stream, this + 0x470, 0x10)        (__thiscall on the stream (count = 0x10 ints into this+0x470; a `jmp 0x005C0460`); its result is the EAX of the next call)
// return 0x005BF900(stream)                         (__thiscall, no stack args; its EAX stays in EAX at the RET and callers may read it)
//
// EAX AT THE RET: 0x005BF900 does not always write EAX. When the current record byte is 0xFF it returns early with `mov al,[edx]` as the
// only write, i.e. EAX = (EAX AT ITS ENTRY & 0xFFFFFF00) | 0xFF. The EAX at its entry is, in the original, the result of the 0x005C0240 call (only `mov ecx,edi` sits between
// them; 0x005C0460 always ends with a full `movzx eax, al` write, so the chain does not reach back to the caller's EAX; 0x0047E340 is a bare `ret 4` and its EAX is overwritten).
// A C++ call cannot choose EAX, so 0x005BF900 is called through a small naked thunk that loads ECX and EAX first (ZMotionBlur_vf110_CallEax0).
//
// Verified in the function lab (tests/lab/ZMotionBlur_vf110.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZMotionBlur_vf110_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZMotionBlur_vf110(void* self, void* /*edx*/, void* stream) {
    h2::callThis<void>(0x0047E340, self, stream);
    const uint32_t r = h2::callThis<uint32_t>(0x005C0240, stream, static_cast<uint8_t*>(self) + 0x470, 0x10u);
    return ZMotionBlur_vf110_CallEax0(h2::resolveCall(0x005BF900), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream)), r);
}

} // namespace h2::impl
