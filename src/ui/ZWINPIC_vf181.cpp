// ZWINPIC vtable slot 181 -- 0x004C4BD0 -- look up nine named resources in the engine object and store each 16-bit result in this->0x72 .. this->0x82.
//
//   uint32_t __thiscall ZWINPIC_vf181(ZWINPIC* this);          // plain RET; EAX = the result of the LAST call (the ninth 0x004206E0), in full
//
// for each (name, id, field) of the table below, in this order:
//     eng = [[0x006A8C64] + 0x98];                              // g_pSysInterface (global POINTER, used unchecked) is RE-READ for every call
//     r = 0x004206E0(eng /*ECX*/, name /*ADDRESS of a global string*/, 0, 0x0068B030 /*ADDRESS of a global string*/, id);   // __thiscall, 4 stack args (RET 16)
//     *(uint16_t*)(this + field) = (uint16_t)r;                 // `mov word ptr [esi+field],ax`: only the low word is stored
//   (0x0068B018, 0x74, 0x72)  (0x0068B004, 0x75, 0x74)  (0x0068AFE0, 0x76, 0x76)  (0x0068AFBC, 0x77, 0x78)  (0x0068AFAC, 0x78, 0x7A)
//   (0x0068AF9C, 0x79, 0x7C)  (0x006875D8, 0x7A, 0x7E)  (0x00688780, 0x7B, 0x80)  (0x0068AF84, 0x7C, 0x82)
// return r9;
//
// Globals: 0x006A8C64 (read, pointer, nine times). Address-of (only passed along): 0x0068B018, 0x0068B004, 0x0068AFE0, 0x0068AFBC, 0x0068AFAC, 0x0068AF9C, 0x006875D8, 0x00688780, 0x0068AF84, 0x0068B030 (x9).
// EAX AT THE RET: the full EAX of the ninth call (`mov word ptr [esi+0x82],ax` does not touch EAX); 0x004206E0 writes the full EAX on every path (audit_callee_eax: not leaky).
// Verified in the function lab (tests/lab/ZWINPIC_vf181.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline uint32_t Lookup(void* self, uintptr_t name, uint32_t id, uintptr_t field) {
    void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r = h2::callThis<uint32_t>(0x004206E0, eng, h2::gaddr(name), 0u, h2::gaddr(0x0068B030), id);
    h2::wr<uint16_t>(self, field, static_cast<uint16_t>(r));
    return r;
}
} // namespace

uint32_t __fastcall ZWINPIC_vf181(void* self, void* /*edx*/) {
    Lookup(self, 0x0068B018, 0x74, 0x72);
    Lookup(self, 0x0068B004, 0x75, 0x74);
    Lookup(self, 0x0068AFE0, 0x76, 0x76);
    Lookup(self, 0x0068AFBC, 0x77, 0x78);
    Lookup(self, 0x0068AFAC, 0x78, 0x7A);
    Lookup(self, 0x0068AF9C, 0x79, 0x7C);
    Lookup(self, 0x006875D8, 0x7A, 0x7E);
    Lookup(self, 0x00688780, 0x7B, 0x80);
    return Lookup(self, 0x0068AF84, 0x7C, 0x82);
}

} // namespace h2::impl
