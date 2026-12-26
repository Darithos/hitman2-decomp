// FUN_005f8d60 -- 0x005F8D60 -- destructor body: delete the object at this+0 through its scalar deleting destructor, then free the blocks at this+4 and this+8.
//
//   uint32_t __thiscall FUN_005f8d60(void* this);                   // plain RET, no stack argument; EAX = the result of the last executed free call, else 0 (see below)
//
//   o = [this] ; if (o) o->vf0(1);                     // `mov eax,[ecx] ; push 1 ; call [eax]`: ECX = o, one stack argument (the slot pops it); result dead
//   r = [this+4] ; if (r) r = 0x005F4400(r);           // operator_delete, __cdecl (`push eax ; call ; add esp,4`); `mov eax,[esi+4]` makes EAX 0 when the block is null
//   s = [this+8] (re-read after the first free) ; if (s) r = 0x005F4400(s);
//   return r;
// EAX AT THE RET: nothing writes EAX after `mov eax,[esi+4]` except the result of 0x005F4400, so EAX = 0 (null at +4, nothing freed at +8), or the result of the first free (+8 null), or the
// result of the second free. 0x005F4400 writes all of EAX on every path (its first instruction is `mov eax,[0x006643CC]`), so a plain call returns the right value.
// Direct callers (`lea ecx,[esi+0x3e] ; call 0x005f8d60`): FUN_005ed8e0 at 0x005ED9BF and two SEH unwind funclets (0x006399FE, 0x00639A5E).
// Verified in the function lab (tests/lab/FUN_005f8d60.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005f8d60(void* self, void* /*edx*/) {
    void* const o = h2::rdp(self, 0);
    if (o) h2::vcall<uint32_t>(o, 0, 1u);
    uint32_t r = h2::rd<uint32_t>(self, 4);
    if (r) r = h2::callCdecl<uint32_t>(0x005F4400, r);
    const uint32_t s = h2::rd<uint32_t>(self, 8);
    if (s) r = h2::callCdecl<uint32_t>(0x005F4400, s);
    return r;
}

} // namespace h2::impl
