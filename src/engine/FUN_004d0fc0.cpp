// FUN_004d0fc0 -- 0x004D0FC0 -- (vtable 0x00652CCC that the constructor 0x004D0DFC stores, slot 5: 0x652CCC + 0x14 = 0x00652CE0) build a 36-byte value from the argument with 0x004D0F30 and hand it to the object at this+8 (0x005BC4B0).
//
//   uint32_t __thiscall FUN_004d0fc0(void* this, uint32_t a1);      // RET 4; EAX = the result of 0x005BC4B0
//
//   uint8_t buf[0x24];                                         // `sub esp,0x24`: the 36-byte local (a matrix-sized block, written whole by 0x004D0F30)
//   0x004D0F30(this, buf, a1);                                 // __thiscall, RET 8 (pushed a1, then &buf: C order (buf, a1))
//   return 0x005BC4B0(*(void**)(this + 8), buf);               // __thiscall, RET 4, ECX = [this+8] (read after the first call)
//
// R2: the local is sized from the original's frame (0x24 bytes); the lab mock of 0x004D0F30 writes all 36 bytes. Callee-EAX: 0x005BC4B0 writes EAX first (`xor eax,eax`) on every path, a plain call keeps it.
// Verified in the function lab (tests/lab/FUN_004d0fc0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004d0fc0(void* self, void* /*edx*/, uint32_t a1) {
    uint8_t buf[0x24];
    h2::callThis<uint32_t>(0x004D0F30, self, static_cast<void*>(buf), a1);
    const void* const obj = h2::rdp(self, 8);
    return h2::callThis<uint32_t>(0x005BC4B0, obj, static_cast<void*>(buf));
}

} // namespace h2::impl
