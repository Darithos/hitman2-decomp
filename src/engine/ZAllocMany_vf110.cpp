// ZAllocMany vtable slot 110 -- 0x0045FEF0 -- load the object from a property stream: the ZGROUP base load, then dword -> this+0x5C, word -> this+0x70,
// a dword whose "non-zero" becomes the byte this+0x72, dword -> this+0x73 (unaligned), and finally the stream's "skip to the next record" call.
//
//   uint32_t __thiscall ZAllocMany_vf110(ZAllocMany* this, void* stream);          // RET 4; EAX = the result of the LAST call (0x005BF900), see below
//
// 0x0043F860(this, stream)                          (__thiscall, RET 4: ZGROUP_vf110, the base load; result ignored)
// 0x005C0460(stream, this + 0x5C, 1)                (__thiscall on the stream, RET 8: read 1 dword;  result ignored)
// 0x005C0250(stream, this + 0x70, 1)                (jmp -> 0x005C0330, __thiscall on the stream, RET 8: read 1 word; result ignored)
// 0x005C0240(stream, &tmp, 1)                       (jmp -> 0x005C0460: read 1 dword into tmp; result ignored). In the original `tmp` is the function's own stack
//                                                   argument slot (lea edx,[esp+0x10]: the slot that held `stream`); a local dword is equivalent (the callee writes 4 bytes)
// this->0x72 = (tmp != 0)                           (mov edx,tmp ; test edx,edx ; setnz al ; mov [esi+0x72],al : the whole dword is tested, one byte is stored)
// r = 0x005C0240(stream, this + 0x73, 1)            (read 1 dword into this+0x73..+0x76; its result r is what is in EAX when the next call starts)
// return 0x005BF900(stream)                         (__thiscall, no stack args; the result is left in EAX at the RET and callers may read it)
//
// EAX AT THE RET: 0x005BF900 does not always write EAX. On its early-exit paths (first record byte 0xFF / next-record skipping) it returns with `mov al,[edx]` as the
// only write, i.e. EAX = (EAX AT ITS ENTRY & 0xFFFFFF00) | AL. The EAX at its entry is, in the original, the result of the preceding 0x005C0240 call (only `mov ecx,edi` sits
// between them). A C++ call cannot choose EAX, so the last call goes through a small naked thunk that loads ECX and EAX first (ZAllocMany_vf110_CallEax0), the same
// device as ZItemAmmo_vf110. The earlier callees (0x0043F860, 0x005C0460, 0x005C0330, 0x005C0460 via 0x005C0240) all write EAX before their RET, or their result is ignored.
//
// Verified in the function lab (tests/lab/ZAllocMany_vf110.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZAllocMany_vf110_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZAllocMany_vf110(void* self, void* /*edx*/, void* stream) {
    uint32_t tmp = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream));
    h2::callThis<void>(0x0043F860, self, stream);
    h2::callThis<void>(0x005C0460, stream, static_cast<uint8_t*>(self) + 0x5C, 1u);
    h2::callThis<void>(0x005C0250, stream, static_cast<uint8_t*>(self) + 0x70, 1u);
    h2::callThis<void>(0x005C0240, stream, &tmp, 1u);
    const uint32_t value = tmp;                                   // re-read after the call, like the original's `mov edx,[esp+0xc]`
    wr<uint8_t>(self, 0x72, value != 0 ? 1 : 0);
    const uint32_t r = h2::callThis<uint32_t>(0x005C0240, stream, static_cast<uint8_t*>(self) + 0x73, 1u);
    return ZAllocMany_vf110_CallEax0(h2::resolveCall(0x005BF900), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream)), r);
}

} // namespace h2::impl
