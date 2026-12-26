// CCutSequenceCharacterSound_Command -- 0x004966F0 -- CCutSequenceCharacterSound::Command (cutsequence.cpp): command id = low word of a1.
//   id == word[this+0x9C]  -> clear the byte this+0x1AC.
//   id == word[this+0x9A] and (byte[this+0x1AE] or byte[this+0x1AC]) -> call virtual 40 (no argument) of `this`, release the sound object referenced by the dword at this+0x96
//   (lookup 0x004242C0 on [g_pSysInterface+0x98], destroy 0x00454440, operator delete 0x00454420) and clear that dword.
//
//   uint32_t __thiscall CCutSequenceCharacterSound_Command(void* this, uint32_t a1, uint32_t a2);   // RET 8 (a2 unused); EAX = 0 on every path (`xor eax,eax` before the ret) -- thiscall, unnamed
//   caller: vtable slot only; sibling of CCutSequenceSoundStartStop_Command (0x004953C0)
//
// Order of the original: the first compare clears +0x1AC BEFORE the second compare reads it; the dword at +0x96 is read AFTER the virtual call (`this.vf40()`: call [vt+0xA0], vtable of `this`,
// receiver class family not identified, not in the mixed-pop list); g_pSysInterface (0x006A8C64) is read once after it. 0x004242C0 is __thiscall (RET 4, reloads ECX itself, the caller passes
// [sys+0x98]); 0x00454440 __thiscall plain RET; 0x00454420 cdecl (`add esp,4` after the call).
// Verified in the function lab (tests/lab/CCutSequenceCharacterSound_Command.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CCutSequenceCharacterSound_Command(void* self, void* /*edx*/, uint32_t a1, uint32_t /*a2*/) {
    const uint16_t id = static_cast<uint16_t>(a1);
    if (id == h2::rd<uint16_t>(self, 0x9C)) h2::wr<uint8_t>(self, 0x1AC, 0);
    if (id != h2::rd<uint16_t>(self, 0x9A)) return 0u;
    if (h2::rd<uint8_t>(self, 0x1AE) == 0 && h2::rd<uint8_t>(self, 0x1AC) == 0) return 0u;
    h2::vcall<uint32_t>(self, 40);
    const uint32_t ref = h2::rd<uint32_t>(self, 0x96);
    void* const sys = h2::gp(0x006A8C64);
    void* const engine = h2::rdp(sys, 0x98);
    void* const obj = h2::callThis<void*>(0x004242C0, engine, ref);
    if (obj != nullptr) {
        h2::callThis<uint32_t>(0x00454440, obj);
        h2::callCdecl<uint32_t>(0x00454420, obj);
    }
    h2::wr<uint32_t>(self, 0x96, 0u);
    return 0u;
}

} // namespace h2::impl
