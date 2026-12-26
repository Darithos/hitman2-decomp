// Z2DOBJ vtable slot 110 -- 0x0042C8C0 -- read one int from a property stream into a local; the byte at +0x18 becomes 1 when it was exactly 1, else 0; then skip the stream record.
//
//   uint32_t __thiscall Z2DOBJ_vf110(Z2DOBJ* this, void* stream);     // RET 4; EAX = the result of the last call (0x005BF900), see below
//
// 0x0047E340(stream)                       (__stdcall, one stack argument, a bare `ret 4`: it does nothing; result ignored)
// slot = (uint32_t)stream                  -- the original reuses the CALLER-PUSHED ARGUMENT SLOT as the buffer: `push 1; lea eax,[esp+0x10]; push eax` is the address of its own
//                                             stack argument, whose value (the stream pointer, kept in EDI) is dead by then. So the buffer is ONE dword that STARTS as the stream pointer
//                                             and keeps it when the callee does not write it (the stream's record is not an int: 0x005C0460 reports an error and writes nothing).
// 0x005C0240(stream, &slot, 1)             (__thiscall on the stream, RET 8: a `jmp 0x005C0460`; it writes at most ONE dword per element, one element here; result ignored)
// v = slot                                 (RE-READ after the call: `mov eax,[esp+0xc]`; EAX = v from here on)
// this->0x18 = (v == 1)                    (BYTE store: v == 0 -> `setnz cl` = 0; v == 1 -> 1; any other v -> `mov byte ptr [esi+0x18],0`; all three before the call below)
// return 0x005BF900(stream)                (__thiscall, ECX = stream, no stack args, plain RET; its EAX stays in EAX at the RET and callers may read it)
//
// EAX AT THE RET: 0x005BF900 does not always write EAX. When the current record byte is 0xFF it returns straight away with `mov al,[edx]` as the only write, i.e. EAX = (EAX AT ITS
// ENTRY & 0xFFFFFF00) | 0xFF. The EAX at its entry is, on every path of the original, v (`mov eax,[esp+0xc]; test eax,eax` is the last thing that touches EAX, `setnz cl` / `mov ecx,edi`
// do not). A C++ call cannot choose EAX, so the call goes through a naked thunk that loads ECX and EAX first (Z2DOBJ_vf110_CallEax0).
// Verified in the function lab (tests/lab/Z2DOBJ_vf110.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall Z2DOBJ_vf110_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall Z2DOBJ_vf110(void* self, void* /*edx*/, void* stream) {
    uint32_t slot = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream));
    h2::callStd<void>(0x0047E340, stream);
    h2::callThis<uint32_t>(0x005C0240, stream, &slot, 1u);
    const uint32_t v = slot;
    wr<uint8_t>(self, 0x18, v == 1u ? 1 : 0);
    return Z2DOBJ_vf110_CallEax0(h2::resolveCall(0x005BF900), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream)), v);
}

} // namespace h2::impl
