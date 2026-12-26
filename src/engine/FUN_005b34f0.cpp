// FUN_005b34f0 -- 0x005B34F0 -- address-of getter: return this+4 (a pointer to the embedded sub-object at offset 4).
//
//   void* __thiscall FUN_005b34f0(void* this);                       // plain RET, no stack argument; EAX = this+4 (`lea eax,[ecx+4]`, all of EAX)
//
// Slot 1 of the vtables at 0x0065F354 / 0x0065F368 / 0x0065F37C / 0x0065F390 / 0x0065F3A4 and others (ICF-merged); the only direct callers are four COMPUTED calls inside FUN_005b37b0
// (`call [reg+4]`), so the convention (ECX = this, no stack argument) is confirmed by FUN_005b3620's use of it (`mov edx,[esi]; mov ecx,esi; call [edx+4]`, nothing pushed).
// Verified in the function lab (tests/lab/FUN_005b34f0.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

void* __fastcall FUN_005b34f0(void* self, void* /*edx*/) {
    return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(self) + 4u);
}

} // namespace h2::impl
