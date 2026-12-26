// FUN_005216d0 -- 0x005216D0 -- select the current value of the small helper object built by FUN_005216A0: [this+0x0C] = flag byte [this+0x10] ? [this+0x00] : [this+0x04].
//
//   uint32_t __thiscall FUN_005216d0(void* this);                 // plain RET, no stack argument; EAX: see below
//
//   if (byte [this+0x10] != 0) { [this+0x0C] = [this+0x00]; return (entry EAX & 0xFFFFFF00) | flag; }
//   else                       { [this+0x0C] = [this+0x04]; return [this+0x04]; }
//
// EAX: the flag test is `mov al,[ecx+0x10]` (writes only AL); the non-zero path never writes EAX again (it goes through EDX), so EAX = (caller's EAX & 0xFFFFFF00) | flag: `entryEax`
// (second parameter; the hook stub copies the caller's EAX into EDX). The zero path loads the full EAX with [this+4].
// Caller: FUN_005216A0 (`mov ecx,esi ; call`, result unused there);
// Verified in the function lab (tests/lab/FUN_005216d0.cpp, EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005216d0(void* self, uint32_t entryEax) {
    const uint8_t flag = h2::rd<uint8_t>(self, 0x10);
    if (flag == 0u) {
        const uint32_t v = h2::rd<uint32_t>(self, 0x04);
        h2::wr<uint32_t>(self, 0x0C, v);
        return v;
    }
    h2::wr<uint32_t>(self, 0x0C, h2::rd<uint32_t>(self, 0x00));
    return (entryEax & 0xFFFFFF00u) | flag;
}

} // namespace h2::impl
