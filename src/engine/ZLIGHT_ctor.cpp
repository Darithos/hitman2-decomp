// ZLIGHT constructor -- 0x00442970 -- base ZGEOM constructor (0x0043BAF0) with three arguments, the ZLIGHT vtable, two fields, and a flag from g_pSysInterface.
//
//   ZLIGHT* __thiscall ZLIGHT_ctor(ZLIGHT* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 12; EAX = this
//
// callThis(0x0043BAF0, this, a1, a2, a3);            // base constructor (the real callee is mocked in the lab)
// this->0x18 = 0;
// this->0x00 = 0x006421E0;                           // the ZLIGHT vtable (a constant in .rdata)
// engine = [0x006A8C64]->0x98;                       // g_pSysInterface (global POINTER, used unchecked)
// if (engine->0xB99 != 0) this->0x14 |= 1;           // MOV AL,[ECX+0xB99] / TEST / JZ / OR
// return this;                                       // MOV EAX,ESI
// Callee-EAX: the EAX of 0x0043BAF0 is overwritten by the next instruction (MOV EAX,[0x6A8C64]); nothing of it reaches the result.
// Global read: 0x006A8C64 (pointer; the test gives it a mock block).
// Verified in the function lab (tests/lab/ZLIGHT_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZLIGHT_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x0043BAF0, self, a1, a2, a3);
    h2::wr<uint32_t>(self, 0x18, 0u);
    h2::wr<uint32_t>(self, 0x00, 0x006421E0u);
    const void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    if (h2::rd<uint8_t>(engine, 0xB99) != 0) h2::wr<uint32_t>(self, 0x14, h2::rd<uint32_t>(self, 0x14) | 1u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
