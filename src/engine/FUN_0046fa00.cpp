// FUN_0046fa00 -- 0x0046FA00 -- ziklnkobj.cpp: Save(stream, owner) of an IK-link record (the mirror of FUN_0046faa0; RET 8: the first stack argument is the ZSaveGame stream, the second the owner
// object with the virtual conversion): write the byte this+0 (as a zero-extended VALUE), the 16-byte value this+1 and the 12-byte vector this+0x25 (by pointer), three dwords as VALUES
// (this+0x31 / 0x35 / 0x39), then convert the 16-byte record at this+0x3D through the owner's slot 233 (passed BY VALUE: four dwords on the stack; 0 when its first dword is 0) and write
// the result as a dword.
//
//   uint32_t __thiscall FUN_0046fa00(void* this, void* stream, void* owner);      // RET 8; EAX = (the last 0x0042BDC0 result & 0xFFFFFF00) | 0   (`xor al,al`)
//
//   0x0042BE00(stream, zx byte[this]);  0x0042BEC0(stream, this+1);  0x0042BE80(stream, this+0x25);  0x0042BDC0(stream, dword[this+0x31]);  0x0042BDC0(stream, dword[this+0x35]);  0x0042BDC0(stream, dword[this+0x39]);
//   r = 0;  if (dword[this+0x3D] != 0) r = owner->vf233(d0, d1, d2, d3);       // call [eax+0x3A4]: the four dwords of this+0x3D..0x4C as the stack arguments (a struct copy `sub esp,0x10` in the original)
//   last = 0x0042BDC0(stream, r);  return last & 0xFFFFFF00;
//
// Callees (RET n read from their asm): 0x0042BE00 / 0x0042BEC0 / 0x0042BE80 / 0x0042BDC0 RET 4 each (`mov eax,esi`: the stream, all of EAX). The slot-233 result is stored as a dword (passed on as
// an argument), the receiver is the loaded owner object (`receiver unknown slot 233`, 16 bytes of arguments as pushed), and EAX comes from the 0x0042BDC0 result, so no preload thunk.
// Verified in the function lab (tests/lab/FUN_0046fa00.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0046fa00(void* self, void* /*edx*/, void* stream, void* owner) {
    const uint32_t base = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0)));
    h2::callThis<uint32_t>(0x0042BEC0, stream, base + 0x01);
    h2::callThis<uint32_t>(0x0042BE80, stream, base + 0x25);
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x31));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x35));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x39));
    uint32_t r = 0;
    if (h2::rd<uint32_t>(self, 0x3D) != 0) {
        const uint32_t d0 = h2::rd<uint32_t>(self, 0x3D);
        const uint32_t d1 = h2::rd<uint32_t>(self, 0x41);
        const uint32_t d2 = h2::rd<uint32_t>(self, 0x45);
        const uint32_t d3 = h2::rd<uint32_t>(self, 0x49);
        r = h2::vcall<uint32_t>(owner, 233, d0, d1, d2, d3);
    }
    const uint32_t last = h2::callThis<uint32_t>(0x0042BDC0, stream, r);
    return last & 0xFFFFFF00u;
}

} // namespace h2::impl
