// ZLIGHT vtable slot 111 -- 0x00442CE0 -- copy other->0x18 into this->0x18, call the base method 0x0043C870 with the other object, and set a flag from g_pSysInterface.
//
//   uint32_t __thiscall ZLIGHT_vf111(ZLIGHT* this, void* other);   // RET 4; EAX = engine object [0x006A8C64]->0x98 (not the callee's result)
//
// this->0x18 = other->0x18;
// callThis(0x0043C870, this, other);                 // __thiscall, 1 stack arg (the real callee is ZGEOM_vf111, a virtual tail jump; mocked in the lab)
// engine = [0x006A8C64]->0x98;                       // g_pSysInterface (global POINTER, used unchecked)
// if (engine->0xB99 != 0) this->0x14 |= 1;           // MOV CL,[EAX+0xB99] / TEST / JZ / OR
// return engine;                                     // EAX = [EDX+0x98], not overwritten afterwards
// Callee-EAX: the EAX of 0x0043C870 is overwritten by MOV EAX,[EDX+0x98]; nothing of it reaches the result.
// Global read: 0x006A8C64 (pointer; the test gives it a mock block).
// Verified in the function lab (tests/lab/ZLIGHT_vf111.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZLIGHT_vf111(void* self, void* /*edx*/, void* other) {
    h2::wr<uint32_t>(self, 0x18, h2::rd<uint32_t>(other, 0x18));
    h2::callThis<uint32_t>(0x0043C870, self, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(other)));
    const void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    if (h2::rd<uint8_t>(engine, 0xB99) != 0) h2::wr<uint32_t>(self, 0x14, h2::rd<uint32_t>(self, 0x14) | 1u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(engine));
}

} // namespace h2::impl
