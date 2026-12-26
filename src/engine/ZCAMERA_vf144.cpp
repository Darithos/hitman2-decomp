// ZCAMERA vtable slot 144 -- 0x00430000 -- append a dword to the fixed array at this+0x20 (count at this+0x28), calling the global "int3 handler" when it is over-full.
//
//   uint32_t __thiscall ZCAMERA_vf144(ZCAMERA* this, uint32_t a1);     // RET 4; EAX = the count BEFORE the increment (what `mov eax,[esi+0x28]` loaded)
//
//   if (this[0x28] > 2 /* unsigned (JBE) */) {
//       h = [0x006A8C88];                         // g_pInt3Handler: a function POINTER stored in a global (the same one AllocEntity uses), 0 in the pristine image
//       if (h != 0) h();                          // `call eax`: ECX = this (unchanged), no stack arguments, result ignored
//       else __debugbreak();                      // `int3`, execution continues after it
//   }
//   n = this[0x28];                               // re-read AFTER the handler (it may have changed the count)
//   *(uint32_t*)(this + 0x20 + n*4) = a1;         // 32-bit wrap-around address (n = 0xFFFFFFFA stores at this+0x28 itself, the count)
//   this[0x28] += 1;                              // `inc dword ptr [esi+0x28]`: read-modify-write, re-reads the count AFTER the store above
//   return n;
//
// Global read: 0x006A8C88 (a code pointer, called through `call eax`; the handler is assumed to take no arguments - ECX = this is passed as in the original).
// Unchecked by the lab: what a real handler does to the registers (it is called with the original's register state except EAX/EDX), and the SEH/debugger behaviour of INT3
// (the lab's test installs a vectored handler that continues after the breakpoint). A real game never reaches INT3 without a debugger (it would crash).
// Verified in the function lab (tests/lab/ZCAMERA_vf144.cpp). Not hooked into the game.
#include <cstdint>
#include <intrin.h>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZCAMERA_vf144(void* self, void* /*edx*/, uint32_t a1) {
    if (h2::rd<uint32_t>(self, 0x28) > 2u) {
        const uint32_t handler = h2::g<uint32_t>(0x006A8C88);
        if (handler != 0) reinterpret_cast<void(__thiscall*)(void*)>(static_cast<uintptr_t>(handler))(self);
        else __debugbreak();
    }
    const uint32_t n = h2::rd<uint32_t>(self, 0x28);
    h2::wr<uint32_t>(self, 0x20u + n * 4u, a1);
    h2::wr<uint32_t>(self, 0x28, h2::rd<uint32_t>(self, 0x28) + 1u);
    return n;
}

} // namespace h2::impl
