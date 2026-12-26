// FUN_00417b50 -- 0x00417B50 -- sysinterfaceps2.cpp: system-interface step that releases the cached object (0x00416520), lets the interface vf76 take the global 0x006A8C7C, drops two cached
// handles stored through that global and finally tail-jumps into 0x004161F0 (re-create the 16-byte object and register it through [0x006A8C7C].vf25).
//
//   uint32_t __thiscall FUN_00417b50(void* this);   // plain RET (the tail jump's), no stack args (ECX = this: `mov esi,ecx`); EAX = whatever 0x004161F0 returns (the result of its virtual call)
//
//   0x00416520();                                   // __cdecl, no args, plain RET (frees [0x006A830C] through 0x004029D0 and clears it); it ignores ECX
//   this.vf76([0x006A8C7C]);                        // call [vt+0x130] (slot 76 of vtable 0x0063BEC0, stored by 0x004166AF in 0x00416540; target 0x00417C20, RET 4), one stack arg = the VALUE of the global; result unused
//   0x00404C80(this->0x98);                         // thiscall, ECX = [this+0x98], no args, plain RET (a one-instruction `ret`)
//   this.0x00417880(&[0x006A8C7C]);                 // thiscall (ECX = this), one stack arg = the ADDRESS of the global (`push 0x006A8C7C`), RET 4
//   e = 0x005B3060(this + 0x1ADF);                  // thiscall, ECX = this+0x1ADF, no args, plain RET: `mov eax,[ecx] ; ret`; the result is the next call's second argument
//   this.0x00417830(&[0x006A8C7C], e);              // thiscall (ECX = this), two stack args (address of the global, e), RET 8
//   return 0x004161F0();                            // `jmp 0x004161F0` (E9, tail): target takes NO stack args (plain RET, ignores ECX/EAX on entry: it starts `push 0x10 ; call 0x004DFA10`)
//
// tail jmp 0x004161F0 as call: target takes no stack args (RET); EAX at the jump (0x00417830's result) is never read by it (it writes EAX with its first call). No callee-EAX preload is needed:
// the only result that reaches EAX is the tail callee's, entered without an EAX contract; the vf76 / 0x00404C80 / 0x00417880 results are overwritten by `mov eax,[ecx]` (0x005B3060).
// Global read: 0x006A8C7C, once for the vf76 argument (value) and by address for the two later calls (the immediate 0x006A8C7C is passed as is).
// Verified in the function lab (tests/lab/FUN_00417b50.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00417b50(void* self, void* /*edx*/) {
    h2::callCdecl<uint32_t>(0x00416520);
    const uint32_t g = h2::g<uint32_t>(0x006A8C7C);
    h2::vcall<uint32_t>(self, 76, g);
    h2::callThis<uint32_t>(0x00404C80, h2::rdp(self, 0x98));
    h2::callThis<uint32_t>(0x00417880, self, 0x006A8C7Cu);
    const uint32_t e = h2::callThis<uint32_t>(0x005B3060, static_cast<uint8_t*>(self) + 0x1ADF);
    h2::callThis<uint32_t>(0x00417830, self, 0x006A8C7Cu, e);
    return h2::callCdecl<uint32_t>(0x004161F0);
}

} // namespace h2::impl
