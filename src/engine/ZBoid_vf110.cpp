// ZBoid vtable slot 110 -- 0x004F5730 -- read the object's properties from a property stream: the base read, five values (four floats and one int at +0x105, +0x10D, +0x115, +0x119,
// +0x11D), and, when the next record is of type 0xB, one more int at +0x121 (otherwise +0x121 is cleared), then skip the rest of the record.
//
//   uint32_t __thiscall ZBoid_vf110(ZBoid* this, void* stream);     // RET 4; EAX = the result of the last call (0x005BF900), see below
//
// 0x0047C440(this, stream)                        (__thiscall, RET 4: the base-class read; result unused)
// 0x005C0150(stream, this + 0x105, 1)             (__thiscall on the stream, RET 8: read 1 float; pushes 1 then the pointer, so the C args are (dest, 1); result unused)
// 0x005C0150(stream, this + 0x10D, 1);  0x005C0150(stream, this + 0x115, 1);  0x005C0150(stream, this + 0x119, 1)
// 0x005C0240(stream, this + 0x11D, 1)             (a `jmp 0x005C0460` stub, __thiscall, RET 8: read 1 int; result unused)
// t = 0x005BF8E0(stream)                          (__thiscall, no stack args: the type byte of the next record in AL; EAX is fully written)
// if (AL(t) == 0x0B) { r = 0x005C0240(stream, this + 0x121, 1);  return 0x005BF900(stream) with EAX = r }
// else               { *(uint32_t*)(this + 0x121) = 0;           return 0x005BF900(stream) with EAX = t }       (the store comes BEFORE the call)
//
// EAX AT THE RET: 0x005BF900 does not always write EAX. When the first record byte is 0xFF (or at one of its early exits) it returns with `mov al,[edx]` as the only write, i.e.
// EAX = (EAX AT ITS ENTRY & 0xFFFFFF00) | AL. The EAX at its entry in the original is, on the 0x0B path, the result of the 0x005C0240 call (0x005C0460 writes EAX fully on every path:
// `movzx eax,al` at 0x005C0535) and, on the other path, the result of the 0x005BF8E0 call (`mov eax,[ecx+4]` first on every path; `cmp al,0xb ; jnz` does not touch EAX); only
// `mov ecx,edi` (and the store on the other path) sit between them. So both calls go through a small naked thunk that loads ECX and EAX first (ZBoid_vf110_CallEax0). The other callees need
// nothing: their results are overwritten before the next use. The function never returns the caller's entry EAX: no entryEax parameter.
//
// Verified in the function lab (tests/lab/ZBoid_vf110.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZBoid_vf110_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZBoid_vf110(void* self, void* /*edx*/, void* stream) {
    uint8_t* const b = static_cast<uint8_t*>(self);
    const uint32_t st = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream));
    h2::callThis<uint32_t>(0x0047C440, self, stream);
    h2::callThis<uint32_t>(0x005C0150, stream, b + 0x105, 1u);
    h2::callThis<uint32_t>(0x005C0150, stream, b + 0x10D, 1u);
    h2::callThis<uint32_t>(0x005C0150, stream, b + 0x115, 1u);
    h2::callThis<uint32_t>(0x005C0150, stream, b + 0x119, 1u);
    h2::callThis<uint32_t>(0x005C0240, stream, b + 0x11D, 1u);
    const uint32_t t = h2::callThis<uint32_t>(0x005BF8E0, stream);
    if ((t & 0xFFu) == 0x0Bu) {
        const uint32_t r = h2::callThis<uint32_t>(0x005C0240, stream, b + 0x121, 1u);
        return ZBoid_vf110_CallEax0(h2::resolveCall(0x005BF900), st, r);
    }
    wr<uint32_t>(self, 0x121, 0u);
    return ZBoid_vf110_CallEax0(h2::resolveCall(0x005BF900), st, t);
}

} // namespace h2::impl
