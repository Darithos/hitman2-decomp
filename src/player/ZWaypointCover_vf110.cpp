// ZWaypointCover vtable slot 110 -- 0x0050ED50 -- read the cover waypoint's properties from a property stream: an optional angle in degrees (converted to radians into this+0x1C)
// and an int/float into this+0x18, then skip the record.
//
//   uint32_t __thiscall ZWaypointCover_vf110(ZWaypointCover* this, void* stream);   // RET 4; EAX = the result of the LAST call (0x005BF900), see below
//
// 0x0047E340(this, stream)                              (a bare `ret 4` stub, ECX = this at the call; result ignored)
// if (AL(0x005BF8E0(stream)) == 2) {                    (__thiscall on the stream: type byte of the next property; only AL is compared)
//     float f = (float bits of the stream pointer);     0x005C0150(stream, &f, 1);            (__thiscall, 2 stack args, RET 8: reads one value into f; result ignored)
//     this->0x1C = f * 0.017453292f;                    (x87: fld f ; fmul [0x00640838] ; fstp [this+0x1c])
// }
// uint32_t g = (uint32_t)this;  r = 0x005C0460(stream, &g, 1);                                (__thiscall, 2 stack args, RET 8: reads one dword into g)
// this->0x18 = g;
// return 0x005BF900(stream);                            (__thiscall on the stream, no stack args: skips the record)
//
// THE TWO LOCALS ARE THE ORIGINAL'S OWN STACK SLOTS, WITH THEIR INITIAL CONTENT: f is the `stream` ARGUMENT slot (`lea eax,[esp+0x14]` after `push 1` is the address of [esp+4] at entry)
// and g is the dword created by `push ecx` at the entry, i.e. the entry ECX = `this`. When the callee does not write the slot (unsupported record type: it only calls the error handler)
// the original goes on with those values: f = the stream pointer reinterpreted as a float, this->0x18 = the `this` pointer. Each callee writes exactly 4 bytes here (count = 1).
// The stream pointer used for every call is kept in ESI and is never re-read from the slot.
//
// x87: the multiply is done in an __asm block (FLD m32 / FMUL m32 / FSTP m32), so signalling NaNs, denormals and the live precision control behave exactly as in the original.
//
// EAX AT THE RET: 0x005BF900 does not always write EAX. When its first record byte is 0xFF it returns straight away with `mov al,[edx]` as the only write, i.e. EAX =
// (EAX AT ITS ENTRY & 0xFFFFFF00) | 0xFF, and the EAX at its entry is, in the original, the result of the 0x005C0460 call (nothing touches EAX in between: `mov edx,[esp+8]; mov ecx,esi;
// mov [edi+0x18],edx`). A C++ call cannot choose EAX, so that last call goes through a small naked thunk that loads ECX and EAX first (same thunk as ZLNKOBJ_vf110).
// Verified in the function lab (tests/lab/ZWaypointCover_vf110.cpp), full EAX compared, at x87 precision control 24 / 53 / 64. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZWaypointCover_vf110_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZWaypointCover_vf110(void* self, void* /*edx*/, void* stream) {
    const uint32_t streamBits = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream));
    h2::callThis<uint32_t>(0x0047E340, self, stream);
    if ((h2::callThis<uint32_t>(0x005BF8E0, stream) & 0xFFu) == 2u) {
        uint32_t f = streamBits;                                                    // the argument slot the original reuses as the destination
        h2::callThis<uint32_t>(0x005C0150, stream, &f, 1u);
        __asm {
            mov   eax, self
            fld   dword ptr [f]
            fmul  dword ptr ds:[0x00640838]
            fstp  dword ptr [eax + 0x1C]
        }
    }
    uint32_t g = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));         // the `push ecx` slot: the entry ECX
    const uint32_t r = h2::callThis<uint32_t>(0x005C0460, stream, &g, 1u);
    wr<uint32_t>(self, 0x18, g);
    return ZWaypointCover_vf110_CallEax0(h2::resolveCall(0x005BF900), streamBits, r);
}

} // namespace h2::impl
