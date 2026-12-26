// CCutSequenceSoundInRoot_Command -- 0x00494840 -- command handler of CCutSequenceSoundInRoot (vtable slot at 0x0064C27C, no direct caller): when the 16-bit command id equals the word at
// this+0x7B, ask the object stored at [g_pSysInterface+0x189C] (virtual slot 49, 0xC4) for its current target and clear the byte at target+0x1209. Always returns 0.
//
//   uint32_t __thiscall CCutSequenceSoundInRoot_Command(void* this, uint32_t cmd, uint32_t arg);   // RET 8; EAX = 0 (`xor eax,eax`, all of EAX)
//
//   if ((uint16)cmd == word[this+0x7B]) {                  // `mov ax,[esp+4] ; cmp ax,[ecx+0x7b]` : only the low word of the argument is compared; the word field is unaligned
//       o = [[g_pSysInterface] + 0x189C];                  // the pointer global is read once; a null object skips the call (`test ecx,ecx ; jz`)
//       if (o) { t = o.vf49();  if (t) byte[t + 0x1209] = 0; }   // `mov edx,[ecx] ; call [edx+0xc4]`: __thiscall, no stack argument (the function's own stack balance: nothing is popped), result tested in full
//   }
//   return 0;
//
// The `arg` stack argument is never read (RET 8 pops it). EAX at the virtual call is (entry EAX & 0xFFFF0000) | cmd-word and the call's result is used as a POINTER: the callee must
// write EAX (a getter); this is the one assumption not checked for every possible class of the object behind sys+0x189C (the audit's strict rule only concerns results that reach
// the function's own EAX, which is 0 here). Verified in the function lab (tests/lab/CCutSequenceSoundInRoot_Command.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CCutSequenceSoundInRoot_Command(void* self, void* /*edx*/, uint32_t cmd, uint32_t /*arg*/) {
    if (static_cast<uint16_t>(cmd) == h2::rd<uint16_t>(self, 0x7B)) {
        void* const o = h2::rdp(h2::gp(0x006A8C64), 0x189C);
        if (o != nullptr) {
            void* const t = h2::vcall<void*>(o, 0xC4 / 4);
            if (t != nullptr) h2::wr<uint8_t>(t, 0x1209, 0u);
        }
    }
    return 0u;
}

} // namespace h2::impl
