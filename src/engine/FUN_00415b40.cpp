// FUN_00415b40 -- 0x00415B40 -- getter: returns the dword at this+0x194C.
//
//   uint32_t __thiscall FUN_00415b40(void* this);   // plain RET, no stack arguments; EAX = [this+0x194C] (the whole of EAX is written)
//
// Convention: __thiscall (ECX read, no stack argument, no callers by address: held in the vtable data at 0x0063BDE0 / 0x0063BF28).
// Verified in the function lab (tests/lab/FUN_00415b40.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00415b40(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0x194C);
}

} // namespace h2::impl
