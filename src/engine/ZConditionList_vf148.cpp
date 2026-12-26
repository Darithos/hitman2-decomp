// ZConditionList vtable slot 148 -- 0x0046E560 -- call this->vf147(&local, a, b) and publish its result and the local it filled in two global dwords.
//
//   uint32_t* __thiscall ZConditionList_vf148(ZConditionList* this, uint32_t a, uint32_t b);     // RET 8; RETURNS 0x006AB7F8 (the ADDRESS of the first global)
//
// uint32_t local = 0;                                    // one dword on the stack (`push ecx` + `mov [esp],0`)
// r = this.vf147(&local, a, b);                          // vtable +0x24C, __thiscall, RET 0xC; ECX = this
// [0x006AB7F8] = r;  [0x006AB7FC] = local;               // local is RE-READ after the call (the callee writes it)
// return 0x006AB7F8;                                     // mov eax,0x6AB7F8 -- a pointer to the global pair (a 2-dword result record)
// Globals written: 0x006AB7F8 (8 bytes). The local is 4 bytes in the original frame (push ecx), so the callee gets exactly 4 bytes of room.
// Verified in the function lab (tests/lab/ZConditionList_vf148.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall ZConditionList_vf148(void* self, void* /*edx*/, uint32_t a, uint32_t b) {
    uint32_t local = 0;
    const uint32_t r = h2::vcall<uint32_t>(self, 147, &local, a, b);
    h2::gset<uint32_t>(0x006AB7F8, r);
    h2::gset<uint32_t>(0x006AB7FC, local);
    return h2::gaddr(0x006AB7F8);
}

} // namespace h2::impl
