// FUN_005d5fe0 -- 0x005D5FE0 -- SDL script engine forwarder (vtable data reference 0x00661064 only): build a temporary 12-byte string object from the C string a1 and pass it BY VALUE, with the four
// remaining arguments, to the method 0x005E5290 of the object [[[this+0xc]+4]].
//
//   uint32_t __thiscall FUN_005d5fe0(void* this, const char* a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5);   // RET 0x14 (5 stack arguments); vtable slot only, no direct caller
//
//   buf[3] ;                                                              // `sub esp,0xc`: the 12-byte frame area that becomes the by-value argument
//   0x005D60A0(buf /*ECX*/, a1, &<stack slot of a5>) ;                    // __thiscall, RET 8: string constructor (strlen + allocate + copy, with SEH); it reads only its first argument
//                                                                         //   (a1) and writes buf = {begin, cur, end}; its second argument is the address of the caller's own a5 slot
//                                                                         //   (which the original overwrites with &buf: dead): passed as &a5, never read by the callee
//   return 0x005E5290(/*ECX*/ [[[this+0xc]+4]], buf[0], buf[1], buf[2], a2, a3, a4, a5) ;    // __thiscall, RET 0x1C (7 stack dwords: the 12-byte string by value, then a2..a5)
//
// R2: buf is the 12 bytes the original reserves (`sub esp,0xc`); the callee writes exactly 3 dwords into it. R1: EAX = the result of the last call (0x005E5290 ends in a call of FUN_005d6260, whose
// first instruction writes EAX, and 0x005E5290's own epilogue never leaves a caller's EAX in place: it returns that result fully). The EAX at the call (= &buf, the result of 0x005D60A0) is dead.
// Verified in the function lab (tests/lab/FUN_005d5fe0.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005d5fe0(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5) {
    uint32_t buf[3];
    h2::callThis<uint32_t>(0x005D60A0, buf, a1, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&a5)));
    const void* obj = h2::rdp(h2::rdp(h2::rdp(self, 0xC), 4), 0);       // mov ecx,[esi+0xc] ; mov edx,[ecx+4] ; mov ecx,[edx]
    return h2::callThis<uint32_t>(0x005E5290, obj, buf[0], buf[1], buf[2], a2, a3, a4, a5);
}

} // namespace h2::impl
