// ZOnScreenDisplay vtable slot 110 -- 0x005619F0 -- load: read the OSD settings (13 records) from a property stream into the object, then skip the rest of the record.
//
//   uint32_t __thiscall ZOnScreenDisplay_vf110(ZOnScreenDisplay* this, ZStream* stream);       // RET 4; EAX = the result of the LAST call (0x005BF900), see below
//
// callThis(0x0047E340, this, stream);                       // base load (a bare `ret 4` stub in this exe, still called; ECX = this)
// 23 x callThis(0x005C06F0, stream, &slot);                 // stream->SkipValue(&ptr): the original passes the address of its OWN ARGUMENT SLOT (`lea eax,[esp+0x10]`), a dword that the
//                                                           //   callee overwrites with a pointer; the slot starts out holding `stream` -> a local initialised to `stream` here
// 12 x callThis(0x005C0240, stream, this + OFF, 1)          // (0x005C0240 is a one-instruction `jmp 0x005C0460`) read 1 value into this+OFF, OFF in this order:
//                                                           //   0x61D, 0x625, 0x675, 0x679, 0x67D, 0x681, 0x62D, 0x685, 0x6A5, 0x6A9, 0x6B9, 0x6C5
// r = callThis(0x005C0460, stream, this + 0xC5, 0x45)       // read 69 values into this+0xC5 (276 bytes); the result is kept: it is EAX when 0x005BF900 is called
// return callThis(0x005BF900, stream);                      // stream->SkipRecord(); __thiscall, no stack args
//
// EAX AT THE RET: 0x005BF900 does not always write EAX. When the first record byte is 0xFF it returns straight away with `mov al,[edx]` as the only write, i.e. EAX =
// (EAX AT ITS ENTRY & 0xFFFFFF00) | 0xFF. The EAX at its entry is, in the original, the result of the 0x005C0460 call (only `mov ecx,esi` sits between them), so the call goes
// through a small naked thunk that loads ECX and EAX first (CallThisEax0). 0x005C0460 itself writes all of EAX on every path (the record tag byte is zero-extended into EAX
// before its single `ret`), so the entry EAX of this function never reaches the return value.
// The first callee (0x0047E340) and the 0x005C06F0 / 0x005C0240 results are overwritten before they could reach EAX. Stored fields are written by the callees in the original's order.
// Verified in the function lab (tests/lab/ZOnScreenDisplay_vf110.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZOnScreenDisplay_vf110_CallThisEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZOnScreenDisplay_vf110(void* self, void* /*edx*/, void* stream) {
    uint8_t* const obj = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x0047E340, self, stream);
    uint32_t slot = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream));   // the original's argument slot, whose address it hands out
    for (int i = 0; i < 23; ++i) h2::callThis<uint32_t>(0x005C06F0, stream, &slot);
    h2::callThis<uint32_t>(0x005C0240, stream, obj + 0x61D, 1u);
    h2::callThis<uint32_t>(0x005C0240, stream, obj + 0x625, 1u);
    h2::callThis<uint32_t>(0x005C0240, stream, obj + 0x675, 1u);
    h2::callThis<uint32_t>(0x005C0240, stream, obj + 0x679, 1u);
    h2::callThis<uint32_t>(0x005C0240, stream, obj + 0x67D, 1u);
    h2::callThis<uint32_t>(0x005C0240, stream, obj + 0x681, 1u);
    h2::callThis<uint32_t>(0x005C0240, stream, obj + 0x62D, 1u);
    h2::callThis<uint32_t>(0x005C0240, stream, obj + 0x685, 1u);
    h2::callThis<uint32_t>(0x005C0240, stream, obj + 0x6A5, 1u);
    h2::callThis<uint32_t>(0x005C0240, stream, obj + 0x6A9, 1u);
    h2::callThis<uint32_t>(0x005C0240, stream, obj + 0x6B9, 1u);
    h2::callThis<uint32_t>(0x005C0240, stream, obj + 0x6C5, 1u);
    const uint32_t r = h2::callThis<uint32_t>(0x005C0460, stream, obj + 0xC5, 0x45u);
    return ZOnScreenDisplay_vf110_CallThisEax0(h2::resolveCall(0x005BF900), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream)), r);
}

} // namespace h2::impl
