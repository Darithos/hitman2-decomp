// FUN_005c93e0 -- 0x005C93E0 -- constructor body: store the vtable pointer 0x0065F640 at this+0 and return this (caller 0x0047C754 in LoadAnimFile, `mov ecx,..; call`).
//
//   void* __thiscall FUN_005c93e0(void* this);                // plain RET, no stack argument; EAX = this (all of EAX)
//
//   mov eax,ecx ; [eax] = 0x0065F640 ; ret
//
// Verified in the function lab (tests/lab/FUN_005c93e0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall FUN_005c93e0(void* self, void* /*edx*/) {
    h2::wr<uint32_t>(self, 0, 0x0065F640u);
    return self;
}

} // namespace h2::impl
