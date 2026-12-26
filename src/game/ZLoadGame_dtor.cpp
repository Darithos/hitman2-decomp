// ZLoadGame destructor -- 0x0042B7D0 -- reset the vtable pointer to the ZLoadGame vtable, then TAIL-JUMP to FreeAll (0x0042B7E0).
//
//   uint32_t __thiscall ZLoadGame_dtor(ZLoadGame* this);                      // RET (the FreeAll's RET); callers read EAX: see below
//
// this->vtable = 0x0063B700;
// return ZLoadGame::FreeAll(this);        // `jmp 0x0042B7E0`: ECX = this, no stack arguments, FreeAll returns with a plain RET
//
// EAX AT THE RET: whatever FreeAll leaves. FreeAll (0x0042B7E0) starts with `mov eax,[esi+0x10]` (a full write of EAX) on every path, so the entry EAX of
// the caller never reaches the RET: a plain callThis returns exactly the original's EAX (0 when [this+0x10] is 0, else the result of the cdecl call 0x004029D0).
// Verified in the function lab (tests/lab/ZLoadGame_dtor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLoadGame_dtor(void* self, void* /*edx*/) {
    wr<uint32_t>(self, 0, 0x0063B700u);
    return h2::callThis<uint32_t>(0x0042B7E0, self);
}

} // namespace h2::impl
