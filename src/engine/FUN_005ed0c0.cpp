// FUN_005ed0c0 -- 0x005ED0C0 -- destructor body of the class with vtable 0x006617F8 (called by FUN_005ec620 at 0x005EC651 and by the scalar deleting destructor FUN_005ed0a0): reset the vtable.
//
//   uint32_t __thiscall FUN_005ed0c0(void* this);       // plain RET, no stack argument; EAX NOT WRITTEN: the caller's EAX comes back unchanged (`entryEax`)
//
//   [this] = 0x006617F8;
//   return entryEax;                                    // the function never writes EAX (`mov [ecx],imm32 ; ret`)
// The hook stub copies the caller's EAX into EDX for functions whose second parameter is named `entryEax`.
// Convention from the asm (reads ECX only, plain RET) and the two callers (0x005EC651: `lea ecx,[esi+0x409D] ; call`, 0x005ED0A3: `mov esi,ecx ; call`; nothing pushed).
// Verified in the function lab (tests/lab/FUN_005ed0c0.cpp; the original is entered through lab::EaxThunk with a random EAX, all 32 bits compared). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005ed0c0(void* self, uint32_t entryEax) {
    h2::wr<uint32_t>(self, 0, 0x006617F8u);
    return entryEax;
}

} // namespace h2::impl
