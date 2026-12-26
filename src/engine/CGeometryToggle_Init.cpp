// CGeometryToggle_Init -- 0x004D49B0 -- CGeometryToggle::Init(ZGEOM*, DBREAD&) (slot 32 of the vtable 0x006531C8 that CGeometryToggle's constructor 0x004D4790 stores into [this]; no direct caller):
// read the two reference tables of the object (this+0x72 and this+0x11E) from the DBREAD stream. The ZGEOM argument is not used.
//
//   uint32_t __thiscall CGeometryToggle_Init(void* this, void* geom, void* dbread);   // RET 8; EAX = the result of the second 0x005C10C0 call
//
//   0x005C10C0(dbread, this+0x72);              // DBREAD::GetRefTab: __thiscall, one stack argument (RET 4); its result is dead
//   return 0x005C10C0(dbread, this+0x11E);
//
// Callee-EAX: every exit of 0x005C10C0 passes through `xor eax,eax ; mov al,[edx] ; and eax,0x3F ; dec eax` (or a full `mov eax,..`), so all of EAX is written on every path: a plain call result is exact.
// Arity: both calls push one argument (the callee's RET 4); the stream is the SECOND stack argument (`mov edi,[esp+0x10]` after two pushes), `RET 8` matches the PS2 signature (this, ZGEOM*, DBREAD&).
// Verified in the function lab (tests/lab/CGeometryToggle_Init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CGeometryToggle_Init(void* self, void* /*edx*/, void* /*geom*/, void* dbread) {
    const uint32_t self32 = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    h2::callThis<uint32_t>(0x005C10C0, dbread, self32 + 0x72u);
    return h2::callThis<uint32_t>(0x005C10C0, dbread, self32 + 0x11Eu);
}

} // namespace h2::impl
