// FUN_00416f30 -- 0x00416F30 -- sysinterfaceps2.cpp: reset of two tables of 5-byte records inside a system-interface object (the 0x800.. block): zero the tables, then set bits 2 and 3 (0x0C) in the
// byte at record offset +4 of every record.
//
//   uint32_t __thiscall FUN_00416f30(void* this);   // plain RET, no stack args (ECX read first: `mov edx,ecx`); EAX = this + 0x1708 (the running pointer of the last `or byte [eax],0xC` loop, left in EAX)
//
//   [this+0x24] = 0;  [this+0x800] = 0x3E4CCCCD (0.2f bits);
//   rep stosd(this+0x804, 0, 0x140);                              // 0x500 bytes: this+0x804 .. this+0xD03
//   for (p = this+0x808, i = 0x100; i; --i, p += 5) *p |= 0x0C;    // 256 records of 5 bytes; the last ones (this+0xD04..0xD07) are zeroed again by the next fill
//   rep stosd(this+0xD04, 0, 0x280);                              // 0xA00 bytes: this+0xD04 .. this+0x1703
//   for (p = this+0xD08, i = 0x200; i; --i, p += 5) *p |= 0x0C;    // 512 records; p ends at this+0x1708 = the return value
//   return p;
//
// pad 00416f5e(2 bytes, skipped): `mov edi,edi` alignment filler before the first `or` loop (executed once by the original; no effect). String ops `rep stosd` written as zero fills.
// Verified in the function lab (tests/lab/FUN_00416f30.cpp). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00416f30(void* self, void* /*edx*/) {
    uint8_t* const base = static_cast<uint8_t*>(self);
    h2::wr<uint32_t>(self, 0x24, 0u);
    h2::wr<uint32_t>(self, 0x800, 0x3E4CCCCDu);
    std::memset(base + 0x804, 0, 0x140 * 4);
    uint8_t* p = base + 0x808;
    for (uint32_t i = 0x100; i != 0; --i) { *p |= 0x0C; p += 5; }
    std::memset(base + 0xD04, 0, 0x280 * 4);
    p = base + 0xD08;
    for (uint32_t i = 0x200; i != 0; --i) { *p |= 0x0C; p += 5; }
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p));
}

} // namespace h2::impl
