// FUN_00565e90 -- 0x00565E90 -- (boid_if.cpp) store the class vtable 0x0065D5B8 into [this], then TAIL-JUMP to the base destructor body 0x00567410 (which stores 0x0065D648 and returns).
//
//   uint32_t __thiscall FUN_00565e90(void* this);        // plain RET, no stack argument; EAX never written here nor in the target: the caller's EAX comes back (entryEax)
//
//   [this] = 0x0065D5B8;
//   return 0x00567410(this);                              // `jmp 0x00567410`: ECX = this, no stack argument, plain RET (RET 0, reads ECX), writes no EAX
//
// Same shape as ZSaveGame_dtor: the original's EAX at the jump is the caller's EAX (`entryEax`), loaded back by a naked thunk before the call. The stored vtable is 0x0065D5B8.
// Verified in the function lab (tests/lab/FUN_00565e90.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall FUN_00565e90_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_00565e90(void* self, uint32_t entryEax) {
    h2::wr<uint32_t>(self, 0, 0x0065D5B8u);
    return FUN_00565e90_CallEax0(h2::resolveCall(0x00567410), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), entryEax);
}

} // namespace h2::impl
