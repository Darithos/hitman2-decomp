// ZHITMAN2_SetHitmanTruckExitEnabled -- 0x00521520 -- set the "truck exit enabled" flag on the truck object at this+0x1256 (a pointer): byte +0x49A = flag; when the flag is 0, byte +0x499 = 0 too.
//
//   uint32_t __thiscall ZHITMAN2_SetHitmanTruckExitEnabled(void* this, uint32_t flag);   // RET 4; the flag is read as a BYTE (`mov cl,[esp+4]`); EAX = the pointer [this+0x1256] (0 when null)
//
//   truck = [this+0x1256];                       // dword pointer
//   if (truck == 0) return 0;                    // EAX = truck = 0
//   truck->byte_49A = (uint8_t)flag;
//   if ((uint8_t)flag == 0) truck->byte_499 = 0;
//   return truck;                                // EAX = the pointer on every path (`mov eax,[ecx+0x1256]` is never overwritten), all of EAX
//
// Caller: ClassCommand (one pushed argument). No callee, no global.
// Verified in the function lab (tests/lab/ZHITMAN2_SetHitmanTruckExitEnabled.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZHITMAN2_SetHitmanTruckExitEnabled(void* self, void* /*edx*/, uint32_t flag) {
    const uint32_t truck = h2::rd<uint32_t>(self, 0x1256);
    if (truck == 0u) return truck;
    void* const t = reinterpret_cast<void*>(static_cast<uintptr_t>(truck));
    const uint8_t cl = static_cast<uint8_t>(flag);
    h2::wr<uint8_t>(t, 0x49A, cl);
    if (cl == 0u) h2::wr<uint8_t>(t, 0x499, cl);
    return truck;
}

} // namespace h2::impl
