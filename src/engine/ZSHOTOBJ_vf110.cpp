// ZSHOTOBJ vtable slot 110 -- 0x00486470 -- read the shot object from a property stream: base read, two values into +0x18 and +0x1C, stream post-step.
//
//   uint32_t __thiscall ZSHOTOBJ_vf110(ZSHOTOBJ* this, void* stream);     // RET 4; EAX = the result of the LAST call (0x005BF900), see below
//
// 0x0047E340(this, stream)               (__thiscall, 1 stack arg; the 3-byte stub `ret 4` = ZGEOM slot 4; result ignored)
// 0x005C0240(stream, this + 0x18, 1)     (= jmp 0x005C0460: __thiscall on the stream, 2 stack args (pointer, count), RET 8; reads one value into the pointer; result ignored here)
// dword [this + 0x1C] = 0                (AFTER the call above, BEFORE the next ones)
// r = 0x005BF8E0(stream)                 (__thiscall on the stream, no stack args; only AL is tested)
// if (AL(r) == 8)                        (`cmp al,8`: the upper bytes of r play no role)
//     r = 0x005C0240(stream, this + 0x1C, 1)       (the result REPLACES r: it is what is in EAX at the next call)
// return 0x005BF900(stream)              (__thiscall on the stream, no stack args; its EAX stays in EAX at the RET and callers may read it)
//
// EAX AT THE RET: 0x005BF900 does not always write EAX. When its first record byte is 0xFF it returns straight away with `mov al,[edx]` as the only write, i.e. EAX = (EAX AT ITS
// ENTRY & 0xFFFFFF00) | 0xFF. The EAX at its entry is, in the original, the result of the call before it (0x005BF8E0, or 0x005C0240 on the AL == 8 path; only `mov ecx,edi` sits between).
// A C++ call cannot choose EAX, so the call goes through a small naked thunk that loads ECX and EAX first (ZSHOTOBJ_vf110_CallEax0).
// Both predecessors write all of EAX on every path (0x005BF8E0 starts with `mov eax,[ecx+4]`; 0x005C0460 passes `movzx eax,al` before every `ret 8`), so r is a plain call result.
// Verified in the function lab (tests/lab/ZSHOTOBJ_vf110.cpp), full EAX compared; the mock of 0x005BF900 logs its entry EAX. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZSHOTOBJ_vf110_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
inline uint32_t u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZSHOTOBJ_vf110(void* self, void* /*edx*/, void* stream) {
    uint8_t* const o = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x0047E340, self, stream);
    h2::callThis<uint32_t>(0x005C0240, stream, u32(o + 0x18), 1u);
    wr<uint32_t>(self, 0x1C, 0u);
    uint32_t r = h2::callThis<uint32_t>(0x005BF8E0, stream);
    if ((r & 0xFFu) == 8u) r = h2::callThis<uint32_t>(0x005C0240, stream, u32(o + 0x1C), 1u);
    return ZSHOTOBJ_vf110_CallEax0(h2::resolveCall(0x005BF900), u32(stream), r);
}

} // namespace h2::impl
