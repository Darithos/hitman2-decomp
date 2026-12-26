// ZRandomSoundCon_Command -- 0x004A3A00 -- (soundcontrol.cpp, ZRandomSoundCon::Command(unsigned short cmd, void* param)) handle a start/stop command for the sound slots of the random-sound control.
// Referenced only from a vtable slot (0x0064DD3C; no direct caller).
//
//   uint32_t __thiscall ZRandomSoundCon_Command(void* this, uint16_t cmd, void* param);   // RET 8 (two stack dwords: the word cmd in the low half of the first); EAX = 0 (`xor eax,eax`)
//
//   if (cmd == word [this+0x72] || cmd == word [this+0x74]) {                // start / stop command words
//       n = (int)[this+0x76];                                                // slot count (signed compare)
//       if (n > 0) for (i = 0; ; ) {                                         // records of 0x68 bytes at [this+0x7E] (re-read every pass)
//           rec = [this+0x7E] + 0x68 * i;
//           if (dword [rec] == param) {
//               if (cmd == word [this+0x72]) [rec+0x5C] = 1;                 // start
//               else { obj = [rec+0x18]; [rec+0x5C] = 0;                     // stop: release the sound object
//                      if (obj) { p = 0x004242C0([g_pSysInterface+0x98], obj);     // SRefToPtr: __thiscall (ECX ignored), one stack argument, RET 4 (a tail call through vtable slot 64)
//                                 if (p) { 0x00454440(p);                          // ~ZSoundObject body: __thiscall, no stack argument, plain RET
//                                          0x00454420(p); }                         // operator delete: __cdecl, one argument (caller pops with `add esp,4`)
//                                 [rec+0x18] = 0; } }
//           }
//           ++i;  if (!(i < (int)[this+0x76])) break;                        // the count is re-read, signed compare
//       } }
//   return 0;
//
// Reads g_pSysInterface (0x006A8C64) only on the stop path (re-read each time it is used). Padding INSIDE the size: pad 004A3A29(7 bytes, skipped) (`lea esp,[esp]` before the loop head).
// The ECX/cmd word is kept in CX in the original and reloaded from the stack after the delete path: the C++ keeps cmd in a local, same value.
// Verified in the function lab (tests/lab/ZRandomSoundCon_Command.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZRandomSoundCon_Command(void* self, void* /*edx*/, uint32_t cmdArg, uint32_t param) {
    const uint16_t cmd = static_cast<uint16_t>(cmdArg);
    if (cmd == h2::rd<uint16_t>(self, 0x72) || cmd == h2::rd<uint16_t>(self, 0x74)) {
        int32_t n = static_cast<int32_t>(h2::rd<uint32_t>(self, 0x76));
        if (n > 0) {
            int32_t i = 0;
            uint32_t off = 0;
            do {
                uint8_t* const rec = static_cast<uint8_t*>(h2::rdp(self, 0x7E)) + off;
                if (h2::rd<uint32_t>(rec, 0) == param) {
                    if (cmd == h2::rd<uint16_t>(self, 0x72)) {
                        h2::wr<uint32_t>(rec, 0x5C, 1u);
                    } else {
                        const uint32_t obj = h2::rd<uint32_t>(rec, 0x18);
                        h2::wr<uint32_t>(rec, 0x5C, 0u);
                        if (obj != 0) {
                            void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
                            void* const p = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x004242C0, engine, obj)));
                            if (p != nullptr) {
                                h2::callThis<uint32_t>(0x00454440, p);
                                h2::callCdecl<uint32_t>(0x00454420, p);
                            }
                            h2::wr<uint32_t>(rec, 0x18, 0u);
                        }
                    }
                }
                ++i;
                off += 0x68;
                n = static_cast<int32_t>(h2::rd<uint32_t>(self, 0x76));
            } while (i < n);
        }
    }
    return 0u;
}

} // namespace h2::impl
