// ZHitmanActionReloadItem_GetAnimFor -- 0x00525890 -- table lookup: after the one-time/ensure step 0x00525690 binary-search the 24-entry table (stride 0x30) at [0x006AFD7C] for a key holding `this`, with the
// comparator 0x00525670, and return the dword at +0x18 of the entry found. Called from CreateLnkAction (0x00517765), `mov ecx,<this> ; call`.
//
//   uint32_t __thiscall ZHitmanActionReloadItem_GetAnimFor(void* this);   // plain RET, no stack argument; EAX = the dword at [entry+0x18] (a full `mov eax,[eax+0x18]`)
//
//   slot = this;                                                       // `push ecx ; mov [esp],ecx`: one 4-byte stack local that holds `this` (R2: the callee gets its address; the original reserves exactly 4 bytes)
//   0x00525690(this);                                                  // __thiscall (ECX = this), plain RET (497 bytes); its result is dead (EAX is reloaded from the global)
//   entry = 0x005A277A(&slot, [0x006AFD7C], 0x18, 0x30, 0x00525670);  // bsearch: __cdecl (the caller does `add esp,0x18` = 5 arguments + the local), result in EAX; the comparator is passed as a code address
//   return [entry + 0x18];                                            // not null-checked by the original
//
// Global g_table (0x006AFD7C) is read once, as a value (a pointer pushed as the table base). Callee 0x005A277A ends in `xor eax,eax` / `mov eax,esi` / `and eax,..`: full EAX on every path.
// Verified in the function lab (tests/lab/ZHitmanActionReloadItem_GetAnimFor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZHitmanActionReloadItem_GetAnimFor(void* self, void* /*edx*/) {
    uint32_t slot = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    h2::callThis<uint32_t>(0x00525690, self);
    const uint32_t table = h2::g<uint32_t>(0x006AFD7C);
    const uint32_t entry = h2::callCdecl<uint32_t>(0x005A277A, &slot, table, 0x18u, 0x30u, 0x00525670u);
    return h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(entry)), 0x18);
}

} // namespace h2::impl
