// CElevatorHouse::AddSound -- 0x004D2710 -- look the house's sound object up by id and forward a request to the object's virtual-slot-9 result (elevator.cpp).
//
//   uint32_t __thiscall CElevatorHouse_AddSound(CElevatorHouse* this, uint32_t a1);   // RET 4; EAX = 0 on the three early exits, else the full EAX of 0x00441320
//
//   sys = [g_pSysInterface (0x006A8C64)];  if ([sys+0x189C] == 0) return 0;          (`mov edx,[g] ; mov eax,[edx+0x189c] ; test ; jz`)
//   id = *(uint32_t*)(this+0x1E2);  if (id == 0) return 0;
//   o = 0x00424330([sys+0x98], id);  if (o == 0) return 0;                           __thiscall, one stack argument, RET 4 (`mov ecx,[ecx+4] ; jmp 0x00428470`)
//   p = *(uint32_t*)(o+8);                                                           read BEFORE the virtual call
//   h = o->vf9();                                                                    `call [edx+0x24]`: NO stack argument (the six pushes before it belong to the NEXT call: nested-call
//                                                                                    shape `push args ; call inner ; mov ecx,eax ; call outer`); slot 0x24/4 = 9 of the vtable of whatever
//                                                                                    class the lookup returns (no constructor here stores it)
//   return 0x00441320(h, p, p + 0x24, a1, 0, 0, 0);                                  __thiscall, six stack arguments (pushed 0,0,0,a1,p+0x24,p), RET 0x18
// EAX AT THE RET: the result of 0x00441320 in full: its first instruction is `mov eax,[0x006a8c64]` and every RET path writes EAX (`xor eax,eax` or a loaded value), so no preload thunk.
// Verified in the function lab (tests/lab/CElevatorHouse_AddSound.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;

uint32_t __fastcall CElevatorHouse_AddSound(void* self, void* /*edx*/, uint32_t a1) {
    void* const sys = h2::gp(0x006A8C64);
    if (rd<uint32_t>(sys, 0x189C) == 0u) return 0u;
    const uint32_t id = rd<uint32_t>(self, 0x1E2);
    if (id == 0u) return 0u;
    void* const eng = h2::rdp(sys, 0x98);
    void* const o = h2::callThis<void*>(0x00424330, eng, id);
    if (o == nullptr) return 0u;
    const uint32_t p = rd<uint32_t>(o, 0x8);
    void* const h = h2::vcall<void*>(o, 9);
    return h2::callThis<uint32_t>(0x00441320, h, p, p + 0x24u, a1, 0u, 0u, 0u);
}

} // namespace h2::impl
