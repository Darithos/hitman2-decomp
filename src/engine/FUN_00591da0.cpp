// FUN_00591da0 -- 0x00591DA0 -- (car.cpp) advance the iterator at this+4 through 0x00591DD0 and decrement the counter at this+0xC.
//
//   uint32_t __thiscall FUN_00591da0(void* this);        // plain RET, no stack argument; EAX = the result of 0x00591DD0 (all of EAX: its first instruction writes it)
//
//   r = 0x00591DD0(this, &this[+4]);       // __thiscall, one stack argument (RET 4): `lea eax,[esi+4] ; push eax`; it returns its argument pointer (`mov eax,[esp+4]` first)
//   [this+0xC] -= 1;                       // `dec dword ptr [esi+0xC]`, read after the call
//   return r;                              // the DEC does not touch EAX
//
// Callee-EAX: 0x00591DD0 begins `mov eax,[esp+4]` and has a single `ret 4`, so every path writes all of EAX.
// Verified in the function lab (tests/lab/FUN_00591da0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00591da0(void* self, void* /*edx*/) {
    const uint32_t r = h2::callThis<uint32_t>(0x00591DD0, self, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + 4u);
    h2::wr<uint32_t>(self, 0xC, h2::rd<uint32_t>(self, 0xC) - 1u);
    return r;
}

} // namespace h2::impl
