// ZBOXGATEGROUP vtable slot 110 -- 0x0042F6C0 -- read the object's properties from a property stream: 0x0043F860(this, stream), then 0x005BF900(stream) (skip the rest of the record).
//
//   uint32_t __thiscall ZBOXGATEGROUP_vf110(ZBOXGATEGROUP* this, void* stream);     // RET 4; EAX = the result of the last call (0x005BF900), see below
//
// r = 0x0043F860(this, stream)          (__thiscall, ECX = this passed straight through, one stack arg, RET 4; the result is kept: it is the EAX that 0x005BF900 is entered with)
// return 0x005BF900(stream)             (__thiscall, no stack args; its EAX stays in EAX at the RET and callers may read it)
//
// EAX AT THE RET: 0x005BF900 does not always write EAX. When the first record byte is 0xFF (or at one of its early exits) it returns with `mov al,[edx]` as the only write, i.e.
// EAX = (EAX AT ITS ENTRY & 0xFFFFFF00) | AL. In the original the EAX at its entry is the 0x0043F860 result (only `mov ecx,esi` sits between the two calls). A C++ call cannot choose
// EAX, so the 0x005BF900 call goes through a small naked thunk that loads ECX and EAX first (ZBOXGATEGROUP_vf110_CallEax0). 0x0043F860's own EAX does not depend on ITS entry EAX (its
// last call, 0x005BF900, is entered with the result of a 0x005BF8E0 / 0x005C0460 call, both of which write EAX in full), so a plain call result is exact for it.
//
// Verified in the function lab (tests/lab/ZBOXGATEGROUP_vf110.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZBOXGATEGROUP_vf110_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZBOXGATEGROUP_vf110(void* self, void* /*edx*/, void* stream) {
    const uint32_t r = h2::callThis<uint32_t>(0x0043F860, self, stream);
    return ZBOXGATEGROUP_vf110_CallEax0(h2::resolveCall(0x005BF900), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream)), r);
}

} // namespace h2::impl
