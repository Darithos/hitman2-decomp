// ZActivateBinoculars_Command -- 0x004AE9E0 -- script command handler (vtable slot at 0x0064E554): when the command id (low word of the first argument) equals this->0x72, forward
// the command to the object in the second argument: obj.vf34(0x006872B0, &a1).
//
//   uint32_t __thiscall ZActivateBinoculars_Command(void* this, uint32_t a1, void* a2);   // RET 8; EAX = 0 (`xor eax,eax`, all of EAX) on every path
//
//   if ((uint16_t)a1 == word[this + 0x72] && a2 != 0)
//       a2->vf34(0x006872B0 /*address of a .data string*/, &a1);     // [edx+0x88]: push &a1 ; push 0x6872B0 ; ECX = a2 ; the callee pops both (RET 8) ; result dead
//   return 0;
//
// `&a1` is `lea eax,[esp+4]`: the address of the caller's own pushed argument slot (a full dword; only its low word was compared), so the callee sees the whole dword a1, and any write
// it makes goes to our argument slot like in the original. The receiver is a loaded pointer (any class); the call's result is overwritten by the final `xor eax,eax`, so no EAX preload.
// No direct caller (vtable slot only): the convention comes from the asm (`mov ax,[esp+4]`, ECX = this read at `cmp ax,[ecx+0x72]`, `ret 8`).
// Verified in the function lab (tests/lab/ZActivateBinoculars_Command.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZActivateBinoculars_Command(void* self, void* /*edx*/, uint32_t a1, void* a2) {
    if (static_cast<uint16_t>(a1) == h2::rd<uint16_t>(self, 0x72)) {
        if (a2 != nullptr) h2::vcall<uint32_t>(a2, 34, h2::gaddr(0x006872B0), static_cast<void*>(&a1));
    }
    return 0u;
}

} // namespace h2::impl
