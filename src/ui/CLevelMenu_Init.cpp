// CLevelMenu_Init -- 0x0054A910 -- (levelmenu.cpp) vtable method (only data reference: 0x0065BCB8): run the CMenuWindow base init 0x0054BD70 with the two arguments, read two values from the
// stream a2 (0x005C1430, twice) and keep the second at this->0xA8; clear this->0x9C and the byte this->0xAC.
//
//   uint32_t __thiscall CLevelMenu_Init(void* this, uint32_t a1, void* a2);   // RET 8; EAX = 0 (`xor eax,eax`, all of EAX)
//
//   0x0054BD70(this, a1, a2);                    // __thiscall, two stack arguments (RET 8, reads ECX first); its result is dead
//   0x005C1430(a2);                              // __thiscall on the stream a2, no stack argument (plain RET); the first value is dropped
//   this->0xA8 = 0x005C1430(a2);                 // the second value
//   this->0x9C = 0;  this->0xAC = 0;             // stores in this order (the byte store uses AL = 0)
//   return 0;
//
// Callee-EAX (R1): EAX at the ret is the `xor eax,eax` result: no callee result reaches it. No direct caller (vtable only): the convention comes from the asm (`mov esi,ecx`, two stack
// arguments, `ret 8`).
// Verified in the function lab (tests/lab/CLevelMenu_Init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CLevelMenu_Init(void* self, void* /*edx*/, uint32_t a1, void* a2) {
    h2::callThis<uint32_t>(0x0054BD70, self, a1, a2);
    h2::callThis<uint32_t>(0x005C1430, a2);
    const uint32_t r = h2::callThis<uint32_t>(0x005C1430, a2);
    h2::wr<uint32_t>(self, 0xA8, r);
    h2::wr<uint32_t>(self, 0x9C, 0u);
    h2::wr<uint8_t>(self, 0xAC, 0);
    return 0u;
}

} // namespace h2::impl
