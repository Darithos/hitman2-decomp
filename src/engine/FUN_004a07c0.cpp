// FUN_004a07c0 -- 0x004A07C0 -- rangenotify.cpp: remove (or, with the byte this+0xA1 set, only blank) every entry of the reference list at this+0xAA whose first or second dword equals the key.
//
//   uint32_t __thiscall FUN_004a07c0(void* this, uint32_t key);      // RET 4; `entryEax`: returns the caller's EAX when this+0xAA is null, else 0
//
//   list = [this+0xAA];  if (list == 0) return;                      // EAX = entryEax (never written on this path)
//   list->vf18(&run);                                                // RunInitNxtRef, RET 4, result ignored (run = the original's 12-byte local at [esp+4])
//   for (e = [this+0xAA]->vf21(&run); e != 0; e = [this+0xAA]->vf21(&run)) {         // RunNxtRef, RET 4: all of EAX; the list pointer is re-read before every call
//       if (e[0] == key || e[1] == key) {
//           if (byte[this+0xA1] != 0) { e[0] = 0; e[1] = 0; }
//           else { 0x004A0E40([e+0x14], e);  [this+0xAA]->vf17(&run); }         // unlink e from its owner (thiscall, RET 4), then vf17 = remove the current ref (RET 4)
//       }
//   }
//   return 0;                                                        // EAX = the zero vf21 result
//
// Receiver of slots 17 / 18 / 21: the table at this+0xAA, a LINKREFTAB-family object (vtables 0x0063B4B0 / 0x0065F098 / 0x0065F128: slot 17 = 0x005AF460 / 0x005AF6D0, 18 = 0x005AF310,
// 21 = 0x005AF350, all RET 4; slot 21 writes all of EAX).
// Verified in the function lab (tests/lab/FUN_004a07c0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004a07c0(void* self, uint32_t entryEax, uint32_t key) {
    uint32_t run[3];                                                  // RefRun: `sub esp,0xC`
    const void* const list0 = h2::rdp(self, 0xAA);
    if (list0 == nullptr) return entryEax;
    h2::vcall<uint32_t>(list0, 18, reinterpret_cast<uint32_t>(run));
    uint32_t e = h2::vcall<uint32_t>(h2::rdp(self, 0xAA), 21, reinterpret_cast<uint32_t>(run));
    while (e != 0) {
        void* const ep = reinterpret_cast<void*>(static_cast<uintptr_t>(e));
        if (h2::rd<uint32_t>(ep, 0) == key || h2::rd<uint32_t>(ep, 4) == key) {
            if (h2::rd<uint8_t>(self, 0xA1) != 0) {
                h2::wr<uint32_t>(ep, 0, 0);
                h2::wr<uint32_t>(ep, 4, 0);
            } else {
                h2::callThis<uint32_t>(0x004A0E40, h2::rdp(ep, 0x14), e);
                h2::vcall<uint32_t>(h2::rdp(self, 0xAA), 17, reinterpret_cast<uint32_t>(run));
            }
        }
        e = h2::vcall<uint32_t>(h2::rdp(self, 0xAA), 21, reinterpret_cast<uint32_t>(run));
    }
    return 0u;
}

} // namespace h2::impl
