// CCutSequenceSound_Command -- 0x004945F0 -- cut-sequence sound command handler: when the low word of `a` equals the word at this+0x106, look up the sound object stored at this+0x108
// through the engine object (0x004242C0 on g_pSysInterface+0x98) and, when found, run 0x00454440 on it and then the cdecl helper 0x00454420 with it.
//
//   uint32_t __thiscall CCutSequenceSound_Command(void* this, uint32_t a, uint32_t b);      // RET 8; EAX = 0 (xor eax,eax) on every path; `b` is not used
//
//   if ((uint16_t)a == [this+0x106 (word)]) {
//       s = 0x004242C0(sys->0x98, [this+0x108]);          // __thiscall, RET 4 (its own code reads g_pSysInterface itself and ignores ECX)
//       if (s) { 0x00454440(s);                            // __thiscall, plain RET, no stack argument
//                0x00454420(s); }                          // __cdecl (plain RET, the caller does `add esp,4`), one argument
//   }
//   return 0;
//
// Callee-EAX: no call result reaches EAX (the function ends with xor eax,eax). Global read: 0x006A8C64 (pointer, once, read after [this+0x108]).
// Verified in the function lab (tests/lab/CCutSequenceSound_Command.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CCutSequenceSound_Command(void* self, void* /*edx*/, uint32_t a, uint32_t /*b*/) {
    if (static_cast<uint16_t>(a) == h2::rd<uint16_t>(self, 0x106)) {
        const uint32_t ref = h2::rd<uint32_t>(self, 0x108);
        const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
        void* const s = h2::callThis<void*>(0x004242C0, helper, ref);
        if (s != nullptr) {
            h2::callThis<uint32_t>(0x00454440, s);
            h2::callCdecl<uint32_t>(0x00454420, s);
        }
    }
    return 0u;
}

} // namespace h2::impl
