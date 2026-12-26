// FUN_005fae70 -- 0x005FAE70 -- constructor of the engine-database worker object (enginedatabase.cpp): construct an array of 0x5B sub-objects at this+0x10 and initialise the fields.
//
//   uint32_t __thiscall FUN_005fae70(void* this);       // plain RET, no stack argument; EAX = this (`mov eax,esi`)
//
//   0x005A1577(this+0x10, 0x5B, 4, 0x005FAA90, 0x005FAAF0);        // __stdcall, five arguments (RET 0x14, ECX not read): an array-construct helper (count 0x5B, element size 4, ctor / dtor function pointers)
//   byte [this+0x17C] = 1;  [this+4] = 1;  [this+0x0C] = 0;  [this+8] = 0;  byte [this+0x181] = 0;
//   [this] = 0x00662274 (vtable);  [this+0x17D] = 4 (dword, unaligned);
//   return this;
// The helper's EAX is overwritten by `mov eax,1` right after the call (callee-EAX rule does not apply).
// Verified in the function lab (tests/lab/FUN_005fae70.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005fae70(void* self, void* /*edx*/) {
    const uint32_t me = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    h2::callStd<uint32_t>(0x005A1577, me + 0x10u, 0x5Bu, 4u, 0x005FAA90u, 0x005FAAF0u);
    h2::wr<uint8_t>(self, 0x17C, 1);
    h2::wr<uint32_t>(self, 0x04, 1u);
    h2::wr<uint32_t>(self, 0x0C, 0u);
    h2::wr<uint32_t>(self, 0x08, 0u);
    h2::wr<uint8_t>(self, 0x181, 0);
    h2::wr<uint32_t>(self, 0x00, 0x00662274u);
    h2::wr<uint32_t>(self, 0x17D, 4u);
    return me;
}

} // namespace h2::impl
