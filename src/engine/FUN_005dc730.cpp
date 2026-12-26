// FUN_005dc730 -- 0x005DC730 -- forwarding thunk: call FUN_005d73d0 on the object stored at this+4 with the same four stack arguments (`mov ecx,[ecx+4] ; jmp 0x005D73D0`).
//
//   uint32_t __thiscall FUN_005dc730(void* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);   // RET 0x10 (the target's); callers 0x005D5123, 0x005D5284, 0x005DCC59
//
//   return 0x005D73D0(ECX = [this+4], a1, a2, a3, a4) ;             // __thiscall target, RET 0x10; the original also moves a3 into EDX and stores it back unchanged (no effect: the target
//                                                                   // never reads EDX before writing it)
//
// The target's first instruction is `mov eax,fs:[0]` (EAX is overwritten at once) and it returns `mov eax,esi` (all of EAX), so the entry EAX does not matter and EAX at the ret is entirely the
// target's result. Verified in the function lab (tests/lab/FUN_005dc730.cpp: the target is a __thiscall mock reached from the original's jmp site 0x005DC73B). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005dc730(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    return h2::callThis<uint32_t>(0x005D73D0, h2::rdp(self, 4), a1, a2, a3, a4);
}

} // namespace h2::impl
