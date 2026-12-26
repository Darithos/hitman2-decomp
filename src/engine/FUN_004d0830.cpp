// FUN_004d0830 -- 0x004D0830 -- (slot 11 of the vtable 0x00652E3C that the constructor 0x004D1954 stores at the embedded base: 0x652E3C + 0x2C = 0x00652E68) this-adjusting thunk: walk the child
// list of the outer object and call 0x004CE6A0(this, a1, ref) for each child.
//
//   uint32_t __thiscall FUN_004d0830(void* this /*= outer + 0x72*/, uint32_t a1);          // RET 4; EAX = the last 0x004CE6A0 result, or the outer pointer when the list is empty
//
//   eax = *(uint32_t*)(this - 4);                              // outer object; EAX stays this value when there is no child
//   for (node = *(uint32_t*)(outer + 0x50); node != 0; node = *(uint32_t*)(node + 0x60)) {
//       sys = *(void**)0x006A8C64;                             // g_pSysInterface, re-read every iteration
//       ref = 0x00424300(*(void**)(sys + 0x98), node);         // __thiscall, 1 stack argument (`mov ecx,[ecx+4] ; jmp 0x00428370`, RET 4)
//       eax = 0x004CE6A0(this, a1, ref);                       // __thiscall, RET 8; ECX = this
//   }                                                          // the next pointer is read AFTER the call
//   return eax;
//
// Callee-EAX: 0x004CE6A0 writes EAX first thing and ends with `fnstsw ax`; a plain call keeps its result. Global read: 0x006A8C64 (pointer, once per iteration).
// Verified in the function lab (tests/lab/FUN_004d0830.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004d0830(void* self, void* /*edx*/, uint32_t a1) {
    uint32_t eax = h2::rd<uint32_t>(static_cast<const uint8_t*>(self) - 4, 0);
    uint32_t node = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(eax)), 0x50);
    while (node != 0u) {
        const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
        const uint32_t ref = h2::callThis<uint32_t>(0x00424300, helper, node);
        eax = h2::callThis<uint32_t>(0x004CE6A0, self, a1, ref);
        node = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(node)), 0x60);
    }
    return eax;
}

} // namespace h2::impl
