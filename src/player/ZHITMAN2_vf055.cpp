// ZHITMAN2 vtable slot 55 -- 0x005132F0 -- forward its four arguments to 0x0045BEF0 on this, and (when the byte at +0x1090 is set) to 0x00482D40 on the object at +0x108C;
// nothing at all when the byte at +0x1217 is set.
//
//   uint32_t __thiscall ZHITMAN2_vf055(ZHITMAN2* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);   // RET 16; EAX is only partly written, see below
//
// if (this->byte1217 != 0) return;
// r = callThis(0x0045BEF0, this, a1, a2, a3, a4);                   // __thiscall, RET 16
// if (this->byte1090 != 0) callThis(0x00482D40, this->dword108C, a1, a2, a3, a4);   // the dword is read AFTER the first call (and after the byte test)
//
// EAX AT THE RET (the original only ever writes AL after the entry; the upper 24 bits are whatever EAX already held):
//   byte1217 != 0 : EAX = (caller's EAX on entry & 0xFFFFFF00) | byte1217      -> second parameter `entryEax` (the hook stub copies the caller's EAX into EDX)
//   otherwise     : EAX = (result of 0x0045BEF0 & 0xFFFFFF00) | byte1090        (`mov al,[esi+0x1090]` right after the call)
// 0x00482D40 is the 3-byte stub `ret 0x10` (verified in the exe): it leaves EAX alone, so its result must NOT be returned and the value above stays.
// Verified in the function lab (tests/lab/ZHITMAN2_vf055.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZHITMAN2_vf055(void* self, uint32_t entryEax, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    const uint8_t b1217 = rd<uint8_t>(self, 0x1217);
    if (b1217 != 0) return (entryEax & 0xFFFFFF00u) | b1217;
    const uint32_t r = h2::callThis<uint32_t>(0x0045BEF0, self, a1, a2, a3, a4);
    const uint8_t b1090 = rd<uint8_t>(self, 0x1090);
    const uint32_t eax = (r & 0xFFFFFF00u) | b1090;
    if (b1090 != 0) h2::callThis<uint32_t>(0x00482D40, rdp(self, 0x108C), a1, a2, a3, a4);
    return eax;
}

} // namespace h2::impl
