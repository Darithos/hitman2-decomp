// CCheckVisible_OnObjectAdd -- 0x0048DF20 -- a check-visible event is told about a new object: look the object up, then notify every used record.
//
//   uint32_t __thiscall CCheckVisible_OnObjectAdd(void* this, uint32_t obj);   // RET 4; EAX = 0 (xor eax,eax)
//
// id = 0x0048E7E0(this, obj);                                 // __thiscall, 1 stack arg, RET 4; result kept in EBP
// for (i = 0; i < 200; ++i)                                   // 200 records of 0x1B0 bytes at this+0x6BE
//     if ([this + 0x6BE + i*0x1B0] != 0) 0x0048E9A0(this, i, id);   // __thiscall, 2 stack args (RET 8), result ignored
// return 0;
// Padding inside the size: 0x0048DF3A (6 bytes, `lea ebx,[ebx+0]`) is executed by the original (flow-through before the loop head) and not reproduced here.
// Verified in tests/lab/CCheckVisible_OnObjectAdd.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CCheckVisible_OnObjectAdd(void* self, void* /*edx*/, uint32_t obj) {
    const uint32_t id = h2::callThis<uint32_t>(0x0048E7E0, self, obj);
    for (uint32_t i = 0; i < 0xC8u; ++i) {
        if (h2::rd<uint32_t>(self, 0x6BEu + i * 0x1B0u) != 0u) h2::callThis<uint32_t>(0x0048E9A0, self, i, id);
    }
    return 0u;
}

} // namespace h2::impl
