// VMImageInfo_t_VMImageInfo_t -- 0x005DD260 -- scriptengine.cpp: constructor VMImageInfo::VMImageInfo(): zeroes the plain fields, runs the member constructor 0x0061A010 (ECX = this+0x14, then
// this+0x24; plain RET, no stack argument) on the two embedded members, stores the constants 0x0069C664 at +0x4C and 0x0069C65C at +0x58 (addresses of two static tables in .data) and zeroes
// the pointer / counter block at +0x90..+0xC4 and +0x104..+0x10C.
//
//   void* __thiscall VMImageInfo_t_VMImageInfo_t(void* this);   // plain RET, no stack argument (ECX = this is read first: `mov esi,ecx`)
//   EAX at the RET: this (`mov eax,esi`), written on the single exit; the results of the two member-constructor calls are not used.
//
// Stores keep the original's order relative to the two calls (the member constructors may read the fields written before them: +0x00, +0x04, +0x08 are zeroed before the first call, the rest after).
// Verified in the function lab (tests/lab/VMImageInfo_t_VMImageInfo_t.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall VMImageInfo_t_VMImageInfo_t(void* self, void* /*edx*/) {
    h2::wr<uint32_t>(self, 0x00, 0);
    h2::wr<uint32_t>(self, 0x04, 0);
    h2::wr<uint32_t>(self, 0x08, 0);
    h2::callThis<uint32_t>(0x0061A010, static_cast<uint8_t*>(self) + 0x14);
    h2::callThis<uint32_t>(0x0061A010, static_cast<uint8_t*>(self) + 0x24);
    h2::wr<uint32_t>(self, 0x34, 0);
    h2::wr<uint32_t>(self, 0x38, 0);
    h2::wr<uint32_t>(self, 0x3C, 0);
    h2::wr<uint32_t>(self, 0x50, 0);
    h2::wr<uint32_t>(self, 0x54, 0);
    h2::wr<uint32_t>(self, 0x4C, 0x0069C664u);
    h2::wr<uint32_t>(self, 0x5C, 0);
    h2::wr<uint32_t>(self, 0x60, 0);
    h2::wr<uint32_t>(self, 0x58, 0x0069C65Cu);
    for (uintptr_t off = 0x90; off <= 0xC4; off += 4) h2::wr<uint32_t>(self, off, 0);
    h2::wr<uint32_t>(self, 0x104, 0);
    h2::wr<uint32_t>(self, 0x108, 0);
    h2::wr<uint32_t>(self, 0x10C, 0);
    return self;
}

} // namespace h2::impl
