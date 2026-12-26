// ZAttachGeomToBone_Command -- 0x004B2A20 -- script command handler (vtable slot at 0x0064E9A4): the command id (low word of the first argument) selects one of two virtual methods of this.
//
//   uint32_t __thiscall ZAttachGeomToBone_Command(void* this, uint32_t a1, uint32_t a2);   // RET 8 (a2 is never read); EAX = 0 (`xor eax,eax`, all of EAX) on every path
//
//   if ((uint16_t)a1 == word[this + 0x72]) this->vf33();       // [eax+0x84], ECX = this, no stack argument (RET 0); result dead
//   if ((uint16_t)a1 == word[this + 0x74]) this->vf34();       // [edx+0x88], ECX = this (re-loaded vtable pointer, re-read word at +0x74 after the first call), RET 0; result dead
//   return 0;
//
// Both receivers are `this` (class hierarchy), results are dead (overwritten by `xor eax,eax`), no EAX preload needed. EDI/ESI are saved and restored by the original (they hold the word
// and `this`); the reimplementation keeps the id in a local. No direct caller (vtable slot only): the convention comes from the asm (`mov esi,ecx`, `mov di,[esp+0xC]` = first argument, `ret 8`).
// Verified in the function lab (tests/lab/ZAttachGeomToBone_Command.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZAttachGeomToBone_Command(void* self, void* /*edx*/, uint32_t a1, uint32_t /*a2*/) {
    const uint16_t id = static_cast<uint16_t>(a1);
    if (id == h2::rd<uint16_t>(self, 0x72)) h2::vcall<uint32_t>(self, 33);
    if (id == h2::rd<uint16_t>(self, 0x74)) h2::vcall<uint32_t>(self, 34);
    return 0u;
}

} // namespace h2::impl
