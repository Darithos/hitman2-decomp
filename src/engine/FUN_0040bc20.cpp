// FUN_0040bc20 -- 0x0040BC20 -- clear the 4 bytes at this+0x3D and mask two flag bytes at this+0x42 / this+0x43 (called from Reset, 0x00409D1C).
//
//   uint32_t __thiscall FUN_0040bc20(void* this);          // RET (no stack arguments: the caller loads ECX and calls, nothing is pushed)
//
//   *(uint32_t*)(this+0x3D) = 0;                            // `lea eax,[ecx+0x3D]; ... mov dword ptr [eax],0` (this+0x3D .. +0x40)
//   this[0x42] &= 0x2F;   this[0x43] &= 0x01;               // read both bytes first (DL, AL), then store both
//   return ((uint32_t)this + 0x3D & 0xFFFFFF00) | (this[0x43] & 1);   // EAX = LEA result with AL replaced by the masked byte
//
// The original is entered with `push ecx; lea edx,[esp]; cmp eax,edx; jz skip`: the dword store is skipped only when this+0x3D equals the address of its own saved-ECX stack slot.
// That cannot happen for a real object (the slot lies below every caller frame, `this` is a heap/static object), so the compare is not reproduced; the lab never drives it either.
// EAX AT THE RET: bits 8..31 = bits 8..31 of this+0x3D (the LEA result, never overwritten), bits 0..7 = this[0x43] & 1 (MOV AL). Reproduced in full: callers could read it
// (the one known caller, Reset, loads ECX next and ignores it). EDX is also changed by the original (DL = this[0x42] & 0x2F, upper bits = the stack address) and not reproduced:
// EDX is caller-saved, and the one caller overwrites it before use.
// Verified in the function lab (tests/lab/FUN_0040bc20.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0040bc20(void* self, void* /*edx*/) {
    const uint32_t lea = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + 0x3D;
    h2::wr<uint32_t>(self, 0x3D, 0u);
    const uint8_t dl = static_cast<uint8_t>(h2::rd<uint8_t>(self, 0x42) & 0x2F);
    const uint8_t al = static_cast<uint8_t>(h2::rd<uint8_t>(self, 0x43) & 0x01);
    h2::wr<uint8_t>(self, 0x42, dl);
    h2::wr<uint8_t>(self, 0x43, al);
    return (lea & 0xFFFFFF00u) | al;
}

} // namespace h2::impl
