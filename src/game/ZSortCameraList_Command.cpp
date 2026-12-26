// ZSortCameraList_Command -- 0x004C5D60 -- cameracontrol.cpp: command dispatcher of a camera-list control; the first stack argument is a command word compared (16 bit) with four word
// fields of this, each match runs one handler with the second stack argument. Always returns 0.
//
//   uint32_t __thiscall ZSortCameraList_Command(void* this, uint32_t cmd, uint32_t arg);   // RET 8; EAX = 0 on every path (`xor eax,eax` before every `ret 8`)
//
//   if ((uint16_t)cmd == this.word[0x7E]) { 0x004C5CA0(this, arg); return 0; }     // thiscall, one stack argument, RET 4
//   if ((uint16_t)cmd == this.word[0x80]) { 0x004C5D20(this, arg); return 0; }     // thiscall, RET 4
//   if ((uint16_t)cmd == this.word[0x84]) {                                        // geom = 0x00424330([g_pSysInterface+0x98], arg)  (thiscall, RET 4, unchecked deref)
//       geom.vf70(this.word[0x86], this, 0); return 0; }                           // call [vt+0x118], three stack arguments (word, this, 0), all popped by the callee
//   if ((uint16_t)cmd == this.word[0x8A]) 0x004C5CE0(this, arg);                   // thiscall, RET 4
//   return 0;
//
// Slot 70 = 0x118/4 of the geom object's class (a ZGEOM-family object returned by the lookup; not a vtable stored by a constructor here); its three pushes are all popped by that call,
// no leftover push (rule (m) not applied; receiver class not named, the central audit checks the site). Global g_pSysInterface 0x006A8C64 read once, unchecked.
// Convention from the asm: ECX = this (`mov esi,ecx`), two stack arguments popped by `ret 8`, no caller with a direct xref (vtable-only function, slot of the camera-list control).
// Verified in the function lab (tests/lab/ZSortCameraList_Command.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZSortCameraList_Command(void* self, void* /*edx*/, uint32_t cmd, uint32_t arg) {
    const uint16_t w = static_cast<uint16_t>(cmd);
    if (w == h2::rd<uint16_t>(self, 0x7E)) {
        h2::callThis<uint32_t>(0x004C5CA0, self, arg);
        return 0u;
    }
    if (w == h2::rd<uint16_t>(self, 0x80)) {
        h2::callThis<uint32_t>(0x004C5D20, self, arg);
        return 0u;
    }
    if (w == h2::rd<uint16_t>(self, 0x84)) {
        void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
        void* const geom = h2::callThis<void*>(0x00424330, eng, arg);
        const uint32_t word = h2::rd<uint16_t>(self, 0x86);
        h2::vcall<uint32_t>(geom, 70, word, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), 0u);
        return 0u;
    }
    if (w == h2::rd<uint16_t>(self, 0x8A)) h2::callThis<uint32_t>(0x004C5CE0, self, arg);
    return 0u;
}

} // namespace h2::impl
