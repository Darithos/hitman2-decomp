// FUN_0052c330 -- 0x0052C330 -- zhitman2movements.cpp: constructor of a movement object: runs the base constructor 0x00459480 (__thiscall, two stack arguments, RET 8) with (arg0, arg1), then
// stores arg0 at this+0x48A, clears the dword this+0x490 and the bytes this+0x48E, 0x48F, 0x498, 0x49A, 0x499, stores the vtable 0x00659920 into [this] and returns this.
//
//   void* __thiscall FUN_0052c330(void* this, uint32_t arg0, uint32_t arg1);    // RET 8; EAX = this
//
// The base constructor's result is discarded (EAX is rewritten by xor eax,eax / mov eax,esi). Verified in the function lab (tests/lab/FUN_0052c330.cpp). Not hooked into the game. Size 76.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0052c330(void* self, void* /*edx*/, uint32_t arg0, uint32_t arg1) {
    h2::callThis<uint32_t>(0x00459480, self, arg0, arg1);
    h2::wr<uint32_t>(self, 0x48A, arg0);
    h2::wr<uint32_t>(self, 0x490, 0);
    h2::wr<uint8_t>(self, 0x48E, 0);
    h2::wr<uint8_t>(self, 0x48F, 0);
    h2::wr<uint8_t>(self, 0x498, 0);
    h2::wr<uint8_t>(self, 0x49A, 0);
    h2::wr<uint8_t>(self, 0x499, 0);
    h2::wr<uint32_t>(self, 0, 0x00659920);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
