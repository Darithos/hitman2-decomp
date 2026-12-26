// ZCHAROBJ vtable slot 151 (also ZExtCharObj) -- 0x004BB350 -- mark this+0x95, release the object kept at this+0x9C through the system interface, then tail-jump to vtable slot 133.
//
//   uint32_t __thiscall ZCHAROBJ_vf151(ZCHAROBJ* this);      // plain RET (the slot-133 target's RET 0); EAX = the slot-133 target's EAX
//
//   p = this[0x9C];                                         // read FIRST
//   byte this[0x95] = 1;
//   if (p != 0) {
//       0x004141A0(g_pSysInterface /*[0x006A8C64], ECX = the system interface itself*/, p);      // __thiscall, 1 stack arg (RET 4); result ignored
//       this[0x9C] = 0;
//   }
//   return this.vf133();                                    // `mov eax,[esi]; mov ecx,esi; jmp [eax+0x214]`: slot 133, vtable re-read AFTER the call; tail call
//
// The tail jump: the target is 0x004B9CA0 in the ZCHAROBJ / ZExtCharObj / ZWINOBJ / ZLINEOBJ vtables (RET 0, from data/vtables_raw.json + the exe bytes), so the thunk pops nothing.
// EAX at the jump is the vtable pointer (`mov eax,[esi]`): a target that returns without writing EAX hands it back (callee-EAX rule), so the tail is a naked thunk that loads
// EAX = [this] like the original (a C++ vcall cannot choose EAX). ECX = this, EDX is whatever the compiler leaves (the original leaves the callee's / a stale value there).
// Callee 0x004141A0: ignored result, so its EAX does not matter. Global read: 0x006A8C64 (g_pSysInterface, POINTER, read only when this[0x9C] != 0).
// Verified in the function lab (tests/lab/ZCHAROBJ_vf151.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov eax,[ecx] ; call [eax+0x214] ; ret         -- the tail call of the original (`jmp [eax+0x214]`), RET 0 target, EAX preloaded with the vtable pointer
__declspec(naked) uint32_t __fastcall ZCHAROBJ_vf151_Tail133(void* /*self*/) {
    __asm {
        mov  eax, [ecx]
        call dword ptr [eax + 0x214]
        ret
    }
}
} // namespace

uint32_t __fastcall ZCHAROBJ_vf151(void* self, void* /*edx*/) {
    const uint32_t p = h2::rd<uint32_t>(self, 0x9C);
    h2::wr<uint8_t>(self, 0x95, 1);
    if (p != 0) {
        h2::callThis<uint32_t>(0x004141A0, h2::gp(0x006A8C64), p);
        h2::wr<uint32_t>(self, 0x9C, 0u);
    }
    return ZCHAROBJ_vf151_Tail133(self);
}

} // namespace h2::impl
