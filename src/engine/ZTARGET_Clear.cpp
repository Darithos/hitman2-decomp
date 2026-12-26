// ZTARGET_Clear -- 0x0046F9B0 -- ziklnkobj.cpp: reset a target record: re-initialise the sub-record at this+1 (0x005C2BE0, __thiscall, plain RET), clear the dwords at +0x25 / +0x29 / +0x2D / +0x31 /
// +0x35 / +0x39 / +0x3D / +0x41 / +0x45, set +0x49 to -1 and clear the byte at this+0.
//
//   uint32_t __thiscall ZTARGET_Clear(void* this);   // plain RET, no stack argument; EAX = 0 (`xor eax,eax` after the call, never rewritten)
//
// The original compares this+0x35 with the address of a stack slot (`lea ecx,[esp+0xC]; cmp edi,ecx; jz`) before storing 0 at this+0x35 (an inlined "assign unless self" idiom); this+0x35 is
// never a stack address, so the store always happens (the jz path is the dead one; every instruction still executes).
// 0x005C2BE0 reads EDX (stores it, junk) in the original: nothing depends on it. Verified in tests/lab/ZTARGET_Clear.cpp.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZTARGET_Clear(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x005C2BE0, reinterpret_cast<uint8_t*>(self) + 1);
    h2::wr<uint32_t>(self, 0x25, 0);
    h2::wr<uint32_t>(self, 0x29, 0);
    h2::wr<uint32_t>(self, 0x2D, 0);
    h2::wr<uint32_t>(self, 0x39, 0);
    h2::wr<uint32_t>(self, 0x31, 0);
    h2::wr<uint32_t>(self, 0x35, 0);
    h2::wr<uint32_t>(self, 0x3D, 0);
    h2::wr<uint32_t>(self, 0x41, 0);
    h2::wr<uint32_t>(self, 0x45, 0);
    h2::wr<uint32_t>(self, 0x49, 0xFFFFFFFFu);
    h2::wr<uint8_t>(self, 0, 0);
    return 0u;
}

} // namespace h2::impl
