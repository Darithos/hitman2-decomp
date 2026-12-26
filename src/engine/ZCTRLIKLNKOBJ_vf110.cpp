// ZCTRLIKLNKOBJ vtable slot 110 -- 0x0046F810 -- property-stream reader: run 0x004704A0 on the stream, read one int from it (into a scratch slot), then 0x005BF900 on the stream.
//
//   uint32_t __thiscall ZCTRLIKLNKOBJ_vf110(ZCTRLIKLNKOBJ* this /*unused*/, void* stream);     // RET 4; EAX = the result of the last call (0x005BF900), see below
//
// 0x004704A0(stream)                                   (__stdcall: no ECX, RET 4; result ignored)
// 0x005C0460(stream, &dest, 1)                         (__thiscall on the stream, RET 8: read 1 int into *dest; result kept: it is EAX when 0x005BF900 is called)
// return 0x005BF900(stream)                            (__thiscall, no stack args; its EAX stays in EAX at the RET and callers may read it)
//
// `this` (ECX) is NOT used by this function: ESI = the stream argument. The int destination `&dest` is the address of the function's own stack ARGUMENT slot
// (`lea eax,[esp+0xc]` right after `push esi` / `call` / `push 1`, i.e. the slot that held `stream`); the value written there is never read again, so a local stands in for it.
// The callee 0x005C0460 writes exactly `count` = 1 dword there (loop count in EBP), so a local of one dword is enough; four are reserved.
//
// EAX AT THE RET: 0x005BF900 does not always write EAX. When its first record byte is 0xFF it returns straight away with `mov al,[edx]` as the only write, i.e. EAX = (EAX AT ITS
// ENTRY & 0xFFFFFF00) | 0xFF. The EAX at its entry is, in the original, the result of the 0x005C0460 call (only `mov ecx,esi` sits between them; 0x005C0460 itself writes all of EAX on
// every path, tools/audit_callee_eax.py). A C++ call cannot choose EAX, so the call goes through a small naked thunk that loads ECX and EAX first (ZCTRLIKLNKOBJ_vf110_CallEax0).
// 0x004704A0's result is dead (EAX is overwritten by the next `lea eax,[esp+0xc]`).
// Verified in the function lab (tests/lab/ZCTRLIKLNKOBJ_vf110.cpp), full EAX compared. Not hooked into the game.
// 2026-11-18: 0x004704A0 is __thiscall. The original leaves ECX = this for it (this function never writes ECX before the call, so `this` IS used: it is the receiver of 0x004704A0) and the callee uses it (0x0043E7D0 hands ECX on to 0x0043E820, which reads [ecx+0x10];
// 0x004704A0 hands it on to 0x0047C440). Read before as __stdcall without a receiver, with a mock that never looked at ECX (tools/audit_this_calls.py). Comments below that say
// `__stdcall` / `no ECX` for this callee are the old reading.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZCTRLIKLNKOBJ_vf110_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZCTRLIKLNKOBJ_vf110(void* self, void* /*edx*/, void* stream) {
    h2::callThis<uint32_t>(0x004704A0, self, stream);                          // ECX = this, passed through from our own entry
    uint32_t dest[4] = {static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream)), 0, 0, 0};   // the original's stack argument slot (held `stream`)
    const uint32_t r = h2::callThis<uint32_t>(0x005C0460, stream, dest, 1u);
    return ZCTRLIKLNKOBJ_vf110_CallEax0(h2::resolveCall(0x005BF900), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream)), r);
}

} // namespace h2::impl
