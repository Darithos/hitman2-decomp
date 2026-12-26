// FUN_005565b0 -- 0x005565B0 -- message/command handler (saveloadmenups2.cpp, vtable slot 13 of the CSaveErrorDialog-family vtables that start at 0x0065C868 / 0x0065C940 / 0x0065CA10 /
// 0x0065CAE0; data refs 0x0065C89C, 0x0065C974, 0x0065CA44, 0x0065CB14; no direct caller): `id` is a word in the low half of the first stack argument.
//
//   uint32_t __thiscall FUN_005565b0(void* this, uint32_t id, void* obj);     // RET 8; EAX = 0 on every path (`xor eax,eax`, all of EAX)
//
//   if ((uint16_t)id == *(uint16_t*)(this + 0x238)) { *(uint32_t*)(this + 0x22C) = obj; return 0; }      // `mov [ecx+0x22c],eax` with eax = the second argument as a dword
//   if ((uint16_t)id == 0x8000)                                                                           // `cmp ax,0x8000`
//       if ((uint8_t)vtable[34](this, obj))           // `mov edx,[ecx] ; push esi(obj) ; call [edx+0x88]` : slot 34, one stack argument (the targets of the four classes are 0x0054C000, RET 4); only AL is tested
//           *(uint8_t*)(obj + 0x10) = 1;
//   return 0;
//
// The virtual call's result is only tested through AL, so its leftover EAX bits do not matter here. Verified in the function lab (tests/lab/FUN_005565b0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005565b0(void* self, void* /*edx*/, uint32_t id, void* obj) {
    const uint16_t w = static_cast<uint16_t>(id);
    if (w == h2::rd<uint16_t>(self, 0x238)) {
        h2::wr<uint32_t>(self, 0x22C, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(obj)));
        return 0u;
    }
    if (w == 0x8000u) {
        if (static_cast<uint8_t>(h2::vcall<uint32_t>(self, 34, obj)) != 0) h2::wr<uint8_t>(obj, 0x10, 1);
    }
    return 0u;
}

} // namespace h2::impl
