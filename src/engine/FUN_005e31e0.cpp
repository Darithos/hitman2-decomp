// FUN_005e31e0 -- 0x005E31E0 -- allocate a 0x1D-byte SDL tree node and construct its embedded vector (node+0xD) from the argument; returns the node.
//
//   void* __thiscall FUN_005e31e0(void* this /*unused*/, uint32_t a);       // RET 4 (callers FUN_005E2BF0 / FUN_005E3060 push the argument; vtable-less, ECX never read)
//
//   n = 0x005C9380(0x1D);                    // __stdcall one argument (RET 4; the callee writes ECX/EAX itself and ignores the entry ECX): the allocator
//   0x005E3250(ECX = n + 0xD, EDX = a);      // TRUE REGISTER CONVENTION (`mov edx,[esp+8]` ... `lea ecx,[esi+0xD] ; call`): ECX and EDX are inputs, no stack arguments, plain RET; result dead
//   return n;                                // `mov eax,esi`: all of EAX = the allocator's result
// Verified in the function lab (tests/lab/FUN_005e31e0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_005e31e0(void* /*ecx*/, void* /*edx*/, uint32_t a) {
    void* const n = h2::callStd<void*>(0x005C9380, 0x1Du);
    reinterpret_cast<void(__fastcall*)(void*, uint32_t)>(h2::resolveCall(0x005E3250))(static_cast<uint8_t*>(n) + 0xD, a);
    return n;
}

} // namespace h2::impl
