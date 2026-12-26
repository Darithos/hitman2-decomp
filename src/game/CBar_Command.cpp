// CBar_Command -- 0x0055F470 -- statisticsscreen bar control command handler.
//
//   uint32_t __thiscall CBar_Command(void* this, uint32_t cmd, void* data);   // RET 8; only the low word of `cmd` is used (`mov ax,[esp+4]`)
//   if ((uint16)cmd == *(uint16*)(this+0x72)) { if (data == 0) return 0 ; this+0x80 = data[0] ; this+0x84 = data[1] ; 0x0055F4C0(this) (CBar_UpdateBar, plain RET) ; return 0 ; }
//   if ((uint16)cmd == 0x8000) { if ((uint8)vcall(this, slot 34 (+0x88), data) != 0) *(uint8*)(data+0x10) = 1 ; }
//   EAX AT THE RET: 0 on every path (`xor eax,eax` before each RET 8).
// The virtual call's result is only tested through AL. The vtable of the receiver class is not known (slot read from the call: +0x88 / 4 = 34). Verified in tests/lab/CBar_Command.cpp.
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

uint32_t __fastcall CBar_Command(void* self, void* /*edx*/, uint32_t cmd, void* data) {
    if (static_cast<uint16_t>(cmd) == rd<uint16_t>(self, 0x72)) {
        if (data == nullptr) return 0u;
        wr<uint32_t>(self, 0x80, rd<uint32_t>(data, 0));
        wr<uint32_t>(self, 0x84, rd<uint32_t>(data, 4));
        h2::callThis<uint32_t>(0x0055F4C0, self);
        return 0u;
    }
    if (static_cast<uint16_t>(cmd) == 0x8000u) {
        const uint32_t r = h2::vcall<uint32_t>(self, 34, data);   // 0x88 / 4
        if (static_cast<uint8_t>(r) != 0) wr<uint8_t>(data, 0x10, 1);
    }
    return 0u;
}

} // namespace h2::impl
