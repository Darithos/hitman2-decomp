// ZLNKWHANDS vtable slot 83 -- 0x00480710 -- run the ZIKLNKOBJ_vf083 base routine, then look a name up through the object's own vf059 and store the result at +0x40F.
//
//   uint32_t __thiscall ZLNKWHANDS_vf083(ZLNKWHANDS* this);                 // plain RET; EAX = the vf059 result (the value that was stored at +0x40F)
//
// 1. callThis(0x00471830, this)                 -- ZIKLNKOBJ_vf083 (__thiscall, no stack args, plain RET); result ignored (EAX is reloaded from [this] right away)
// 2. r = this.vf059(0x00687960)                 -- `mov eax,[esi]; push 0x687960; mov ecx,esi; call [eax+0xEC]`: slot 59, one stack argument (popped by the callee)
// 3. *(uint32_t*)(this + 0x40F) = r             -- unaligned dword store
// 4. return r                                   -- the vf059 result is still in EAX at the RET (callers may read it)
//
// EAX / callee: slot 59 is 0x0043DC10 (`mov eax,[ecx] ; jmp [eax+0xE8]`) for ZLNKWHANDS, ZPlayer and ZActor (and every class but ZWINOBJSPRITEHOLDER); slot 58 is 0x0043DB70 for all of
// them, RET 4, and its two exits are `xor eax,eax` and `mov eax,esi`: it writes ALL of EAX on every path, so a plain vcall result is exact (no entry-EAX preload needed).
// Verified in the function lab (tests/lab/ZLNKWHANDS_vf083.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLNKWHANDS_vf083(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x00471830, self);
    const uint32_t r = h2::vcall<uint32_t>(self, 59, 0x00687960u);
    wr<uint32_t>(self, 0x40F, r);
    return r;
}

} // namespace h2::impl
