// ZCTRLIKLNKOBJ_vf259 -- 0x0046F860 -- return the dword at this+0x1FD (unaligned, packed struct).
//
//   uint32_t __thiscall ZCTRLIKLNKOBJ_vf259(ZCTRLIKLNKOBJ* this);   // RET; EAX = the full dword at this+0x1FD
//
// EAX = the full dword loaded (mov eax,[ecx+0x1FD]); no part of the caller's EAX survives.
// Verified in the function lab (tests/lab/ZCTRLIKLNKOBJ_vf259.cpp), full 32-bit EAX and the written memory compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZCTRLIKLNKOBJ_vf259(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0x1FD);
}

} // namespace h2::impl
