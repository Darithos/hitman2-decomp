// CWeaponAmmo_SetModified -- 0x005611C0 -- weaponammo.cpp: stores the low byte of its argument into the byte at +0x95 of nine sub-objects whose pointers sit in this: at this+0x172, 0x176, 0xFA, 0x182, 0x186,
// 0x102, 0x17A, 0x17E and 0xFE (in that order; each pointer is read right before its store).
//
//   uint32_t __thiscall CWeaponAmmo_SetModified(void* this, uint8_t modified);   // RET 4; the byte argument is read with `mov al,[esp+4]`
//
// EAX at the ret: the original never writes EAX except `mov al,[esp+4]` (AL = the argument byte, kept for the stores), so the caller's EAX comes back with its low byte replaced:
// (entryEax & 0xFFFFFF00) | (a & 0xFF). The second parameter is therefore `entryEax` (the hook stub copies the caller's EAX into EDX for it). No caller seen (vtable / unnamed callers).
// Verified in the function lab (tests/lab/CWeaponAmmo_SetModified.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall CWeaponAmmo_SetModified(void* self, uint32_t entryEax, uint32_t a) {
    const uint8_t al = static_cast<uint8_t>(a);
    h2::wr<uint8_t>(h2::rdp(self, 0x172), 0x95, al);
    h2::wr<uint8_t>(h2::rdp(self, 0x176), 0x95, al);
    h2::wr<uint8_t>(h2::rdp(self, 0xFA), 0x95, al);
    h2::wr<uint8_t>(h2::rdp(self, 0x182), 0x95, al);
    h2::wr<uint8_t>(h2::rdp(self, 0x186), 0x95, al);
    h2::wr<uint8_t>(h2::rdp(self, 0x102), 0x95, al);
    h2::wr<uint8_t>(h2::rdp(self, 0x17A), 0x95, al);
    h2::wr<uint8_t>(h2::rdp(self, 0x17E), 0x95, al);
    h2::wr<uint8_t>(h2::rdp(self, 0xFE), 0x95, al);
    return (entryEax & 0xFFFFFF00u) | al;
}

} // namespace h2::impl
