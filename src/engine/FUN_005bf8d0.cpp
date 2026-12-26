// FUN_005bf8d0 -- 0x005BF8D0 -- getter: the dword at this+8 (the data start of the memory-stream reader built by FUN_005bf870). Also held by vtable data 0x0065F260.
//
//   uint32_t __thiscall FUN_005bf8d0(void* this);        // plain RET, no stack argument; EAX = this->8 (full EAX)
//
// Convention from the asm (ECX read first, plain RET) and the callers (SetEventsDataBlock 0x0043DAC6, LoadSelectedInventory 0x0053B144: nothing pushed): __thiscall, no stack arguments.
// Verified in the function lab (tests/lab/FUN_005bf8d0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005bf8d0(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 8);
}

} // namespace h2::impl
