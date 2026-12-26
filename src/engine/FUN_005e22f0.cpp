// FUN_005e22f0 -- 0x005E22F0 -- destructor body of an SDL container class (vtable 0x00661350): set the vtable, clear and free the node block at this+8.
//
//   uint32_t __thiscall FUN_005e22f0(void* this);        // plain RET, no stack argument (callers: SEH unwind funclets and FUN_005d4720: `mov ecx,..; call`)
//
//   n = this->8;  this->0 = 0x00661350;                  // the vtable is written whether n is null or not (the load of [this+8] comes first)
//   if (n == 0) return;                                  // no EAX write on this path: EAX = the CALLER's EAX -> `entryEax`
//   0x005E2310(n);                                       // __thiscall, no stack argument, plain RET; result dead
//   return 0x005F4400(n);                                // __cdecl `push esi ; call ; add esp,4` (operator delete); its result stays in EAX
// EAX: entryEax on the null path (the hook stub passes the caller's EAX in EDX), else the delete call's result. 0x005F4400 writes EAX as its very first instruction
// (`mov eax,[0x6643CC]`), so a plain call returns exactly what the original leaves; the 0x005E2310 result is overwritten by the delete call on that path.
// Verified in the function lab (tests/lab/FUN_005e22f0.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005e22f0(void* self, uint32_t entryEax) {
    void* const n = h2::rdp(self, 8);
    h2::wr<uint32_t>(self, 0, 0x00661350u);
    if (n == nullptr) return entryEax;
    h2::callThis<uint32_t>(0x005E2310, n);
    return h2::callCdecl<uint32_t>(0x005F4400, n);
}

} // namespace h2::impl
