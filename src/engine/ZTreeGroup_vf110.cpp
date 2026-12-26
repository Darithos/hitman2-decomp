// ZTreeGroup vtable slot 110 (ReadProps) -- 0x004555F0 -- read the group's base properties, then (if the next stream entry is of type 3) three optional
// flag values, and pass them to three virtual setters. Returns the result of the last call (0x005BF900).
//
//   uint32_t __thiscall ZTreeGroup_vf110(ZTreeGroup* this, void* stream);        // RET 4; EAX = the 0x005BF900(stream) result (the original is NOT void)
//
// 0x0043F860(this, stream)                                   (ZGROUP_vf110, __thiscall, RET 4; result ignored)
// if (AL(0x005BF8E0(stream)) == 3) {                         (__thiscall on the stream, no stack args; only AL is compared)
//     A = 0; ARG = 0; B = 0;                                 (three dword locals of the original: A at entry-ESP-8, B at entry-ESP-4, and ARG = the function's OWN
//                                                             INCOMING ARGUMENT SLOT at entry-ESP+4 -- the optimizer reused it; `stream` itself lives on in ESI)
//     0x005C0460(stream, &A, 1);                             (reader: __thiscall, RET 8; one int into the pointer for count 1)
//     if (AL(0x005BF8E0(stream)) == 3) 0x005C0460(stream, &ARG, 1);
//     if (AL(0x005BF8E0(stream)) == 3) 0x005C0460(stream, &B, 1);
//     if (AL(this.vf115(0x100021)))  ARG = 1;                (vtable +0x1CC; `test al,al`: only AL)
//     this.vf186(A   ); this.vf185(ARG); this.vf170(B);      (vtable +0x2E8, +0x2E4, +0x2A8; one stack argument each, see below)
// }
// return 0x005BF900(stream);                                 (both paths; the call is the last thing before the RET)
//
// The setter argument is the whole EAX the original pushes: `mov eax,[local]; test eax,eax; setnz al; push eax`, i.e. the local with its LOW BYTE replaced by
// (local != 0): (local & 0xFFFFFF00) | (local != 0). The setters presumably read a bool, but the bytes above AL are exactly what the original pushes, so they are
// reproduced. Each virtual call re-reads the vtable pointer at this+0 (mov edx,[edi]).
//
// EAX AT THE RET: 0x005BF900 does not always write EAX. When its first record byte is 0xFF it returns straight away with `mov al,[edx]` as the only write, i.e. EAX = (EAX AT ITS
// ENTRY & 0xFFFFFF00) | 0xFF. The EAX at its entry is, in the original, the result of the previous call (only `mov ecx,esi` and the `cmp al,3` flags in between): when the first type is
// not 3 it is the FIRST 0x005BF8E0's full result (the jump goes straight to the last call); when it is 3 it is the vf170 (+0x2A8) setter's full result (the last virtual call). The
// earlier calls' results are overwritten (`mov eax,[local]` before each push). A C++ call cannot choose EAX, so the call goes through a small naked thunk that loads ECX and EAX first.
// Verified in the function lab (tests/lab/ZTreeGroup_vf110.cpp), full EAX, call log (all arguments) and post-state compared; the vf170 and 0x005BF900 mocks return scripted EAX values
// (the latter a naked pass-through that sometimes keeps the entry EAX with only AL replaced). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZTreeGroup_vf110_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZTreeGroup_vf110(void* self, void* /*edx*/, void* stream) {
    h2::callThis<void>(0x0043F860, self, stream);
    uint32_t eax = h2::callThis<uint32_t>(0x005BF8E0, stream);          // the EAX the original carries into the last call when the type is not 3 ...
    if ((eax & 0xFFu) == 3u) {
        // A and B are adjacent dwords in the original's 8-byte frame; ARG is the (4-byte) incoming argument slot. The reader writes ONE dword per call (count = 1).
        uint32_t ab[2] = {0u, 0u};
        uint32_t& a = ab[0];
        uint32_t& b = ab[1];
        uint32_t arg = 0u;
        h2::callThis<void>(0x005C0460, stream, &a, 1u);
        if ((h2::callThis<uint32_t>(0x005BF8E0, stream) & 0xFFu) == 3u) h2::callThis<void>(0x005C0460, stream, &arg, 1u);
        if ((h2::callThis<uint32_t>(0x005BF8E0, stream) & 0xFFu) == 3u) h2::callThis<void>(0x005C0460, stream, &b, 1u);
        if ((h2::vcall<uint32_t>(self, 115, 0x100021u) & 0xFFu) != 0u) arg = 1u;
        h2::vcall<void>(self, 186, (a & 0xFFFFFF00u) | (a != 0u ? 1u : 0u));
        h2::vcall<void>(self, 185, (arg & 0xFFFFFF00u) | (arg != 0u ? 1u : 0u));
        eax = h2::vcall<uint32_t>(self, 170, (b & 0xFFFFFF00u) | (b != 0u ? 1u : 0u));     // ... else the result of this last setter call
    }
    return ZTreeGroup_vf110_CallEax0(h2::resolveCall(0x005BF900), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream)), eax);
}

} // namespace h2::impl
