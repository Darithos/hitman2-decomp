// ZBoundDeactivator_FrameUpdate -- 0x0054BA50 -- ZBoundDeactivator::FrameUpdate() (eventsbase.cpp): per-frame update: set the engine's four tuning floats through g_pSysInterface, run the engine
// object's update 0x0041CD00 and hand the dword at this+0x72 (via 0x005B3060) to 0x0041CC70.
//
//   uint32_t __thiscall ZBoundDeactivator_FrameUpdate(void* this);         // plain RET, no stack argument; EAX = the result of 0x0041CC70 (`xor eax,eax` / `mov eax,esi`: always written)
//
//   sys = [0x006A8C64];                                        // g_pSysInterface, used unchecked
//   sys->vtable[2](0x3E9CCCCD, 0x3D8CCCCD, 0x3EBF3333, 0x3CCCCCCD);       // four float bit patterns (0.3050, 0.0687, 0.7469, 0.0250) pushed in reverse; slot 2 = byte offset 8, RET 16
//                                                              // (the function ends in `pop esi ; ret`, nothing else pops these four dwords). BOTH arms of `cmp [sys+0x68],0x1C0 ; jnz`
//                                                              // make the same call (register choice differs: `mov eax,[ecx]` / `mov edx,[ecx]`): an `if/else` with identical arms, written as such.
//   0x0041CD00([[0x006A8C64] + 0x98]);                         // __thiscall on the engine object, plain RET, no stack argument (g_pSysInterface read AGAIN)
//   v = 0x005B3060(this + 0x72);                               // __thiscall, plain RET: `mov eax,[ecx]` = the dword at this+0x72
//   return 0x0041CC70([[0x006A8C64] + 0x98], v);               // __thiscall on the engine object (global read AGAIN), ONE stack argument, RET 4
//
// EAX AT THE RET: the result of 0x0041CC70, which writes EAX on both of its paths (`xor eax,eax` on the early exit, `mov eax,esi` otherwise: read in its asm), so a plain call is exact.
// The vtable address of g_pSysInterface's class is not known: slot 2 is relative to the vtable the global's object holds. Global reads: 0x006A8C64 three/four times.
// The PS2 twin of this function is an empty `return` (8 bytes): not useful. Verified in the function lab (tests/lab/ZBoundDeactivator_FrameUpdate.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZBoundDeactivator_FrameUpdate(void* self, void* /*edx*/) {
    void* const sys = h2::gp(0x006A8C64);
    if (h2::rd<uint32_t>(sys, 0x68) == 0x1C0u) {
        h2::vcall<uint32_t>(sys, 2, 0x3E9CCCCDu, 0x3D8CCCCDu, 0x3EBF3333u, 0x3CCCCCCDu);        // call [eax+8] (eax = [ecx])
    } else {
        h2::vcall<uint32_t>(sys, 2, 0x3E9CCCCDu, 0x3D8CCCCDu, 0x3EBF3333u, 0x3CCCCCCDu);        // call [edx+8] (edx = [ecx])
    }
    h2::callThis<uint32_t>(0x0041CD00, h2::rdp(h2::gp(0x006A8C64), 0x98));
    const uint32_t v = h2::callThis<uint32_t>(0x005B3060, static_cast<uint8_t*>(self) + 0x72);
    return h2::callThis<uint32_t>(0x0041CC70, h2::rdp(h2::gp(0x006A8C64), 0x98), v);
}

} // namespace h2::impl
