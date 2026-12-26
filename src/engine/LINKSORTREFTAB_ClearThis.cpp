// LINKSORTREFTAB::ClearThis -- 0x005AF8F0 -- (data ref: slot 4 of the vtable at 0x0065F098) forget the last-added element: `this->m_pLastAddSort = 0`.
//
//   uint32_t __thiscall LINKSORTREFTAB_ClearThis(void* this);       // plain RET, no stack argument (a vtable-only method; the instruction is `mov dword ptr [ecx+0x28],0 ; ret`)
//
//   [this+0x28] = 0;
// EAX AT THE RET: the original never writes EAX, so it returns the CALLER'S EAX unchanged: `entryEax` (the hook stub passes the caller's EAX in EDX), returned as is.
// No direct caller (vtable data only): the convention is read from the asm (ECX read as the base of the store, no stack access, plain RET).
// Verified in the function lab (tests/lab/LINKSORTREFTAB_ClearThis.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall LINKSORTREFTAB_ClearThis(void* self, uint32_t entryEax) {
    h2::wr<uint32_t>(self, 0x28, 0u);
    return entryEax;
}

} // namespace h2::impl
