// FUN_00557740 -- 0x00557740 -- indexed getter (saveloadmenups2.cpp): the dword at (dword table at this+0x230)[index - 2], i.e. `mov eax,[this+0x230] ; mov ecx,index ; mov eax,[eax+ecx*4-8]`.
// Callers (direct, `mov ecx,<obj> ; push <index> ; call`): FUN_00556b00 0x00556C0C, FUN_00557840 0x00557962, LoadGame 0x00557AAB, FUN_00557d70 0x00557E24.
//
//   uint32_t __thiscall FUN_00557740(void* this, uint32_t index);       // RET 4; EAX = the loaded dword in full (`mov eax,[eax+ecx*4-8]`)
//
//   return *(uint32_t*)([this+0x230] + index*4 - 8);      // the table pointer is read unchecked (a null table would crash the original too); index is unsigned-wrapped like the 32-bit address arithmetic
//
// Verified in the function lab (tests/lab/FUN_00557740.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00557740(void* self, void* /*edx*/, uint32_t index) {
    const uint32_t table = h2::rd<uint32_t>(self, 0x230);
    return *reinterpret_cast<const uint32_t*>(static_cast<uintptr_t>(table + index * 4u - 8u));
}

} // namespace h2::impl
