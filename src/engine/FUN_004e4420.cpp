// FUN_004e4420 -- 0x004E4420 -- rigidbody.cpp: clear the byte this+0x13A, then act on the object o = [this+0x6E]: set a flag word on its sub-object [o+8], read a 12-byte value from that
// sub-object into a stack temporary, call virtual slot 17 of o, and finish with 0x0042C3A0(this, 0x10, 0).
//
//   uint32_t __thiscall FUN_004e4420(void* this);   // plain RET, no stack argument
//
//   o = [this+0x6E];  [this+0x13A] = 0;
//   0x005BBFA0([o+8], 0, 1);                // __thiscall (ECX = [o+8]), RET 8: two stack arguments (pushed 1 then 0)
//   0x005BCC30([[this+0x6E]+8], &tmp);      // __thiscall, RET 4: one stack argument, the address of a 12-byte stack temporary (the original reserves exactly `sub esp,0xC`); o RE-READ
//   o2 = [this+0x6E];  o2->vf17();          // call [[o2]+0x44], no stack argument (nothing is pushed before it, so the receiver's pop count is 0); ECX = o2; result unused
//   return 0x0042C3A0(this, 0x10, 0);       // __thiscall, RET 8 (pushed 0 then 0x10); EAX = its result in full
//
// Receiver of slot 17: the object stored at this+0x6E, its class is not visible here (receiver unknown, slot 17 = 0x44/4; the vtable is read from the object at run time).
// Callee EAX: 0x0042C3A0 writes EAX first thing (`mov eax,edx` after loading [ecx+0x24]) on every path, so a plain call is exact. 0x005BBFA0 and 0x005BCC30 results are unused.
// Verified in the function lab (tests/lab/FUN_004e4420.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004e4420(void* self, void* /*edx*/) {
    uint8_t tmp[12];                                           // original frame: sub esp,0xC (the temporary is [esp+4 .. +0xF])
    void* o = h2::rdp(self, 0x6E);
    h2::wr<uint8_t>(self, 0x13A, 0);
    h2::callThis<uint32_t>(0x005BBFA0, h2::rdp(o, 8), 0u, 1u);
    h2::callThis<uint32_t>(0x005BCC30, h2::rdp(h2::rdp(self, 0x6E), 8), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(tmp)));
    h2::vcall<uint32_t>(h2::rdp(self, 0x6E), 17);
    return h2::callThis<uint32_t>(0x0042C3A0, self, 0x10u, 0u);
}

} // namespace h2::impl
