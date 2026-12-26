// FUN_005c1820 -- 0x005C1820 -- return the argument with bit 0 set: v | 1. `this` is not used.
//
//   uint32_t __thiscall FUN_005c1820(void* this /*unused*/, uint32_t v);        // RET 4; EAX = v | 1 (`mov eax,[esp+4] ; or eax,1`, full EAX)
//
// Convention from the asm (ECX never read, `RET 4`) and the callers (LoadMsgs 0x00420D60, RegisterZMsg 0x0042088A, FUN_00424F30: `push v ; mov ecx,<map> ; call`): a __thiscall method of the message hash
// map with one stack argument; the __fastcall form with an unused ECX is exact for either reading.
// Verified in the function lab (tests/lab/FUN_005c1820.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall FUN_005c1820(void* /*self*/, void* /*edx*/, uint32_t v) {
    return v | 1u;
}

} // namespace h2::impl
