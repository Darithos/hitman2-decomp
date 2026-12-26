// FUN_00545930 -- 0x00545930 -- store the vtable pointer 0x0065B7B8 into [this] (`mov [ecx],0x0065B7B8 ; ret`): a base-class vtable store, called from the unwind funclets (0x00634DD7,
// 0x00635959, 0x006359BD) and from the destructors FUN_00535430 (0x0053545B) and FUN_0054A680 (0x0054A6BB) as `mov ecx,esi ; call 0x00545930` / `lea ecx,[esi+0xcda] ; call`.
//
//   uint32_t __thiscall FUN_00545930(void* this);       // plain RET, no stack argument; EAX is NEVER written: it returns the CALLER's EAX unchanged (`entryEax`)
//
//   [this] = 0x0065B7B8;
//   return entryEax;                                     // the hook stub copies the caller's EAX into EDX
//
// 0x0065B7B8 is the vtable that the sibling FUN_00545900 stores into [this] as well (a small object that starts with a vtable pointer and ends with the 0x14-byte block that
// 0x005C2BE0 initialises).
// Verified in the function lab (tests/lab/FUN_00545930.cpp: the original is entered through lab::EaxThunk with a random EAX, the same value is passed as `entryEax`). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00545930(void* self, uint32_t entryEax) {
    h2::wr<uint32_t>(self, 0, 0x0065B7B8u);
    return entryEax;
}

} // namespace h2::impl
