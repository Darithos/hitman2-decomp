// ZWindowNormal::RegisterMessages -- 0x004CCD00 -- register a script message with the engine's data base and keep its id (a 16-bit message number) at this+0x9F.
//
//   uint32_t __thiscall ZWindowNormal_RegisterMessages(ZWindowNormal* this);       // plain RET, no stack argument; EAX = the result of 0x004206E0 (all 32 bits, see below)
//
//   sys    = *(void**)0x006A8C64;                                                   // g_pSysInterface (global POINTER, used unchecked)
//   engine = *(void**)(sys + 0x98);
//   id     = 0x004206E0(engine, 0x0068A90C /*address of a .data string*/, 0, 0x0068B438 /*address of a .data string*/, 0xA0);   // __thiscall, RET 16 (four stack arguments)
//   *(uint16_t*)(this + 0x9F) = (uint16_t)id;                                       // unaligned word store (packed class)
//   return id;                                                                      // EAX stays the callee's result
//
// Callee-EAX: 0x004206E0 writes EAX first thing (`mov eax,fs:[0]`) and ends in `mov ax,bx` / `mov ax,si` (the upper half is its own value, never the caller's EAX), so a plain call keeps it.
// Global read: 0x006A8C64 (pointer; the lab gives it a mock block). The two string addresses are passed as constants (address-of, not accesses).
// Verified in the function lab (tests/lab/ZWindowNormal_RegisterMessages.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZWindowNormal_RegisterMessages(void* self, void* /*edx*/) {
    const void* const sys = h2::gp(0x006A8C64);
    const void* const engine = h2::rdp(sys, 0x98);
    const uint32_t id = h2::callThis<uint32_t>(0x004206E0, engine, h2::gaddr(0x0068A90C), 0u, h2::gaddr(0x0068B438), 0xA0u);
    h2::wr<uint16_t>(self, 0x9F, static_cast<uint16_t>(id));
    return id;
}

} // namespace h2::impl
