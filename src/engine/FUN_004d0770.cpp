// FUN_004d0770 -- 0x004D0770 -- (slot 11 of the vtable 0x00652D84 that the constructor 0x004D17C4 stores at the embedded base: 0x652D84 + 0x2C = 0x00652DB0) this-adjusting thunk for the base at
// outer + 0x72: look the outer object's link up in the engine's reference table and call 0x004CE6A0(this, a1, ref).
//
//   uint32_t __thiscall FUN_004d0770(void* this /*= outer + 0x72*/, uint32_t a1);     // RET 4; EAX = the result of 0x004CE6A0
//
//   outer = *(uint32_t*)(this - 4);                              // read first
//   sys   = *(void**)0x006A8C64;                                 // g_pSysInterface (global POINTER, used unchecked)
//   ref   = 0x00424310(*(void**)(sys + 0x98), outer);            // __thiscall (ECX = the engine object), 1 stack argument (`mov ecx,[ecx+4] ; jmp 0x004283E0`, RET 4)
//   return 0x004CE6A0(this, a1, ref);                            // __thiscall, RET 8; ECX = this
//
// Callee-EAX: 0x004CE6A0 writes EAX first thing (`mov eax,fs:[0]`) and ends with `fnstsw ax` (EAX = junk upper half + FPU status): it never returns the caller's EAX, a plain call keeps it all.
// Global read: 0x006A8C64 (pointer; the lab gives it a mock block).
// Verified in the function lab (tests/lab/FUN_004d0770.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004d0770(void* self, void* /*edx*/, uint32_t a1) {
    const uint32_t outer = h2::rd<uint32_t>(static_cast<const uint8_t*>(self) - 4, 0);
    const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t ref = h2::callThis<uint32_t>(0x00424310, helper, outer);
    return h2::callThis<uint32_t>(0x004CE6A0, self, a1, ref);
}

} // namespace h2::impl
