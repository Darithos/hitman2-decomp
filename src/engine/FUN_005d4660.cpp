// FUN_005d4660 -- 0x005D4660 (34 bytes) -- inline:scriptdll.h: virtual factory method (slot 0 of the vtable 0x00660FA0 and slot 6 of the second vtable
// 0x00660F88; both are stored by the constructor at 0x005D4578 / 0x005D457E into [obj] / [obj+4]): create a new object with 0x005D4690 and, when it exists
// and the second argument is non-zero, hand that argument to the new object's slot 12 (+0x30).
//
//   void* __thiscall FUN_005d4660(void* this, uint32_t unused, uint32_t a2);     // RET 8 (the first stack argument is never read)
//
//   p = 0x005D4690() ;               // __thiscall, ECX = our ECX passed through (it only reserves a stack slot with `push ecx`), plain RET, no stack argument:
//                                    //   an SEH-framed `new (0x12 bytes) + constructor 0x005DF5A0` factory that returns the object or 0 (`xor eax,eax`)
//   if (p && a2) p->vf12(a2) ;       // `mov edx,[esi] ; push eax ; mov ecx,esi ; call [edx+0x30]` (EAX = a2, EDX = p's vtable at the call; result ignored)
//   return p ;                       // `mov eax,esi`: all of EAX
// Pop count of slot 12: 4, from the frame (rule (az)): `mov eax,esi ; pop esi ; ret 8` follow the call, and `pop esi` restores the saved ESI only if the call
// popped its one pushed dword. Receiver: the object 0x005D4690 builds (its constructor 0x005DF5A0 stores the vtable 0x00661260; slot 12 there = 0x005DF790);
// subclasses unknown. The slot result is not used, so no EAX preload is needed; EDX at the call is p's vtable in the original and ours (h2::vcall loads the
// vtable through another register: limit, a slot 12 target reading EDX on entry would see another value; 0x005DF790 does not read it).
// Convention: the ECX of this method reaches 0x005D4690 unchanged (0x005D4690 reads it only to reserve a slot); no EDX read (0x005D4690 starts `push -1`).
// No globals.
// Verified in the function lab (tests/lab/FUN_005d4660.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005d4660(void* self, void* /*edx*/, uint32_t /*unused*/, uint32_t a2) {
    const uint32_t p = h2::callThis<uint32_t>(0x005D4690, self);
    if (p != 0u && a2 != 0u) h2::vcall<void>(reinterpret_cast<void*>(p), 12, a2);
    return p;
}

} // namespace h2::impl
