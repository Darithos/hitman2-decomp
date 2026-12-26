// CInventoryMenuControls_Init -- 0x00547980 -- (inventorymenu.cpp) vtable method (only data reference: 0x0065B888): run the CMenuWindow base init 0x0054BD70 with the two arguments, read one
// value from the stream a2 (0x005C1430) into this->0x9C and clear two flag bytes.
//
//   uint32_t __thiscall CInventoryMenuControls_Init(void* this, uint32_t a1, void* a2);   // RET 8; EAX = (result of 0x005C1430) & 0xFFFFFF00
//
//   0x0054BD70(this, a1, a2);                    // __thiscall, two stack arguments (RET 8, reads ECX first); its result is dead
//   r = 0x005C1430(a2);                          // __thiscall on the stream a2, no stack argument (plain RET)
//   this->0x9C = r;  this->0xA0 = 0;  this->0xA2 = 0;     // stores in this order (the byte stores use AL after `xor al,al`)
//   return r & 0xFFFFFF00;                       // `xor al,al` clears only AL: EAX bits 8..31 = the last call's result
//
// Callee-EAX (R1): 0x005C1430 writes EAX in full on every path (all four `ret` follow `mov eax,edx`), so the result does not depend on the EAX it is entered with (the 0x0054BD70 result);
// no preload thunk is needed. 0x0054BD70's result is dead. No direct caller (vtable only): the convention comes from the asm (`mov esi,ecx`, two stack arguments, `ret 8`).
// Verified in the function lab (tests/lab/CInventoryMenuControls_Init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CInventoryMenuControls_Init(void* self, void* /*edx*/, uint32_t a1, void* a2) {
    h2::callThis<uint32_t>(0x0054BD70, self, a1, a2);
    const uint32_t r = h2::callThis<uint32_t>(0x005C1430, a2);
    h2::wr<uint32_t>(self, 0x9C, r);
    h2::wr<uint8_t>(self, 0xA0, 0);
    h2::wr<uint8_t>(self, 0xA2, 0);
    return r & 0xFFFFFF00u;
}

} // namespace h2::impl
