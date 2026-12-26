// FUN_004854b0 -- 0x004854B0 -- read an object id from a stream into the argument slot, then store the engine lookup of it at this+8.
//
//   uint32_t __thiscall FUN_004854b0(void* this, void* stream);          // RET 4 (vtable-only: referenced from the vtables 0x0064B378 / 0x0064B3D0 / 0x0064B428, no direct caller); EAX = the result of 0x00424330
//
//   0x0042BDE0(stream, &stream_arg_slot) ;                               // __thiscall, RET 4: reads 4 bytes from the stream INTO the argument slot (the original passes `lea eax,[esp+8]` = the address of its own
//                                                                        //   stack argument, so `stream` is overwritten by the callee)
//   v   = the argument slot, RE-READ after the call (`mov ecx,[esp+8]`) ;
//   eng = [[g_pSysInterface 0x006A8C64] + 0x98] ;                        // the global is read AFTER the first call
//   r   = 0x00424330(eng, v) ;                                           // __thiscall, RET 4 (jmp 0x00428470 after `mov ecx,[ecx+4]`)
//   [this+8] = r ; return r ;
//
// The address passed is the address of the C++ parameter itself (its incoming slot) and the value is read back from it with a volatile read.
// Callee-EAX: 0x00424330 -> 0x00428470 writes EAX first (`mov eax,[esp+4]`) and each of its paths ends with EAX set (0, the lookup result or [eax+0x54]): no preload thunk needed.
// Verified in the function lab (tests/lab/FUN_004854b0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004854b0(void* self, void* /*edx*/, uint32_t slot) {
    h2::callThis<uint32_t>(0x0042BDE0, reinterpret_cast<void*>(static_cast<uintptr_t>(slot)), &slot);
    const uint32_t v = *reinterpret_cast<volatile uint32_t*>(&slot);
    void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r = h2::callThis<uint32_t>(0x00424330, eng, v);
    h2::wr<uint32_t>(self, 8, r);
    return r;
}

} // namespace h2::impl
