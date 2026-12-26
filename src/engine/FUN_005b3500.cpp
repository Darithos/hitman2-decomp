// FUN_005b3500 -- 0x005B3500 -- address-of getter: return this+0x84 (a pointer to the embedded sub-object at offset 0x84).
//
//   void* __thiscall FUN_005b3500(void* this);                       // plain RET, no stack argument; EAX = this+0x84 (`lea eax,[ecx+0x84]`, all of EAX)
//
// Slot 2 of the vtables at 0x0065F354 / 0x0065F368 / 0x0065F37C / 0x0065F390 / 0x0065F3A4 and others (ICF-merged); no direct caller exists (vtable data references only), so the convention
// comes from the asm alone: it reads ECX (this), pops nothing.
// Verified in the function lab (tests/lab/FUN_005b3500.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

void* __fastcall FUN_005b3500(void* self, void* /*edx*/) {
    return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(self) + 0x84u);
}

} // namespace h2::impl
