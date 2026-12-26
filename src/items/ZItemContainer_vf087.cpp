// ZItemContainer vtable slot 87 -- 0x004792F0 -- if the low word of `id` equals the word at this+0x86, notify through virtual slot 192; then the base-class part.
//
//   uint32_t __thiscall ZItemContainer_vf087(ZItemContainer* this, uint32_t id, uint32_t arg);      // RET 8
//
// if ((uint16_t)id == *(uint16_t*)(this + 0x86)) this->vf192(arg);      // virtual slot 192 (+0x300), result ignored
// return callThis(0x004747D0, this, id, arg);                           // the FULL 32-bit id is passed on; EAX = this call's result
//
// Verified in the function lab (tests/lab/ZItemContainer_vf087.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZItemContainer_vf087(void* self, void* /*edx*/, uint32_t id, uint32_t arg) {
    if (static_cast<uint16_t>(id) == rd<uint16_t>(self, 0x86)) h2::vcall<uint32_t>(self, 192, arg);
    return h2::callThis<uint32_t>(0x004747D0, self, id, arg);
}

} // namespace h2::impl
