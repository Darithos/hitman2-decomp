// FUN_004cc990 -- 0x004CC990 -- constructor of the small base class whose vtable is 0x00652C74 (the script-object "event base" of doors.cpp): construct the member at this+4, store the vtable.
//
//   void* __thiscall FUN_004cc990(void* this);                 // plain RET, no stack argument; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x005ADE50(this + 4, 2, 0);                                // __thiscall, RET 8 (two stack arguments: pushes are 0 then 2, so the C order is (2, 0)); result ignored
//   *(uint32_t*)this = 0x00652C74;                             // class vtable (the same dword 0x004CC9D0, the destructor body, stores back)
//   return this;
//
// Verified in the function lab (tests/lab/FUN_004cc990.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004cc990(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x005ADE50, static_cast<uint8_t*>(self) + 4, 2u, 0u);
    h2::wr<uint32_t>(self, 0, 0x00652C74u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
