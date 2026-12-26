// ZActor::vf371 -- 0x00469990 -- forward the argument, with the 16-bit value at this+0x521 (unaligned, zero-extended), to vf70.
//
//   uint32_t __thiscall ZActor_vf371(ZActor* this, uint32_t a);                                  // RET 4; RETURNS EAX = what vf70 returned (callers read it)
//
// return this.vf70((uint16_t)this->0x521, a, 0);
//
// It was `void` until 2026-10-11: the original ends `CALL [EAX+0x118] ; RET 4` with nothing between, so EAX = the result of the vf70 call, whatever it is (callers read it).
// A vf70 that returned without writing EAX would hand back the vtable pointer the original loaded into EAX just before the call (no preload thunk here); in the vtables of
// ZActor and ZTRACKLNKHM2 (data/vtables_raw.json: the only classes with ZActor as an ancestor) vf70 is ZGEOM_vf070 (0x0043E4A0), which ends `mov eax,[esp+0x18] ... call vf67 ; ret 0xC`:
// EAX = the vf67 result or, when that returns without writing EAX, its own third argument - independent of EAX on entry, so a plain call is enough.
// Verified in the function lab (tests/lab/ZActor_vf371.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZActor_vf371(void* self, void* /*edx*/, uint32_t a) {
    return h2::vcall<uint32_t>(self, 70, static_cast<uint32_t>(rd<uint16_t>(self, 0x521)), a, 0u);
}

} // namespace h2::impl
