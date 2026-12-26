// ZCAMERA vtable slot 6 -- 0x00435940 -- deserialise the camera from the stream `s` (the load reader; ZCAMERA_vf005 is the matching writer).
//
//   uint32_t __thiscall ZCAMERA_vf006(ZCAMERA* this, void* s);       // RET 4; EAX = (result of the LAST s >> dword call, bits 8..31) | 1, or the 0x0043BC30 result when its AL is 0
//
// r = 0x0043BC30(this, s);  if ((uint8_t)r == 0) return r;                                  // base-class reader (__thiscall, 1 stack arg); EAX of the early exit = that result in full
// R(p) = 0x0042BDE0(s, p)  (operator>>(dword&): __thiscall RET 4, returns the stream),  0x0042BE20 (byte&),  0x0042BEA0 (12-byte vec&),  vcall(s, slot 6 = +0x18, ptr, n) = read n bytes
// R(this+0x28);  if (this->0x28 != 0) { i = 0; do { R(&tmp); this[0x20+4*i] = 0x00424320(sys->0x98, tmp);   // GeomRefToBasePtr: __thiscall 1 arg
//                                                   ++i; } while (i < this->0x28 /* re-read AFTER the store: for i == 2 the store hits the count itself */); }
// R(&tmp); this->0x18 = 0x00424330(sys->0x98, tmp);  R(&tmp); this->0x18E (unaligned) = 0x00424330(sys->0x98, tmp);
// R(this+0x1C); R(0x2C); R(0x30); R(0x34); 0x0042BEA0(s, this+0x38); R(0x44) .. R(0x74 step 4); s.vf6(this+0x78, 0x34); s.vf6(this+0xAC, 0xC0);
// 0x0042BE20(s, this+0x16C); R(0x16D); R(0x171); R(0x175); R(0x179); R(0x17D); R(0x181); this->0x185 = 0xBF800000 (BEFORE the next call); 0x0042BE20(s, this+0x189);
// r = R(&tmp); this->0x18A = tmp;  return (r & 0xFFFFFF00) | 1;                           // `mov al,1` after the last call
// tmp is the scratch dword of the original (its incoming argument slot, then its loop-counter slot for the last read): a 4-byte local here, the callees write exactly one dword.
// Callee EAX: 0x0043BC30 ends in `mov al,1` (upper bits: the stream from its last 0x0042BDE0 call), never reads the caller's EAX; 0x0042BDE0 returns ESI (the stream).
// Global read: 0x006A8C64 (pointer, 3 reads).
// Verified in the function lab (tests/lab/ZCAMERA_vf006.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZCAMERA_vf006(void* self, void* /*edx*/, void* s) {
    const uint32_t r0 = h2::callThis<uint32_t>(0x0043BC30, self, s);
    if ((r0 & 0xFFu) == 0) return r0;
    uint8_t* const b = (uint8_t*)self;
    uint32_t tmp = 0;
    h2::callThis<uint32_t>(0x0042BDE0, s, b + 0x28);
    if (rd<uint32_t>(self, 0x28) != 0) {
        uint32_t i = 0;
        uint32_t cnt;
        do {
            h2::callThis<uint32_t>(0x0042BDE0, s, &tmp);
            const uint32_t v = h2::callThis<uint32_t>(0x00424320, rdp(h2::gp(0x006A8C64), 0x98), tmp);
            wr<uint32_t>(self, 0x20 + 4 * i, v);
            cnt = rd<uint32_t>(self, 0x28);
            ++i;
        } while (i < cnt);
    }
    h2::callThis<uint32_t>(0x0042BDE0, s, &tmp);
    wr<uint32_t>(self, 0x18, h2::callThis<uint32_t>(0x00424330, rdp(h2::gp(0x006A8C64), 0x98), tmp));
    h2::callThis<uint32_t>(0x0042BDE0, s, &tmp);
    wr<uint32_t>(self, 0x18E, h2::callThis<uint32_t>(0x00424330, rdp(h2::gp(0x006A8C64), 0x98), tmp));
    static const uint16_t kHead[] = {0x1C, 0x2C, 0x30, 0x34};
    for (uint16_t off : kHead) h2::callThis<uint32_t>(0x0042BDE0, s, b + off);
    h2::callThis<uint32_t>(0x0042BEA0, s, b + 0x38);
    for (uint32_t off = 0x44; off <= 0x74; off += 4) h2::callThis<uint32_t>(0x0042BDE0, s, b + off);
    h2::vcall<uint32_t>(s, 6, b + 0x78, 0x34u);
    h2::vcall<uint32_t>(s, 6, b + 0xAC, 0xC0u);
    h2::callThis<uint32_t>(0x0042BE20, s, b + 0x16C);
    static const uint16_t kMid[] = {0x16D, 0x171, 0x175, 0x179, 0x17D, 0x181};
    for (uint16_t off : kMid) h2::callThis<uint32_t>(0x0042BDE0, s, b + off);
    wr<uint32_t>(self, 0x185, 0xBF800000u);
    h2::callThis<uint32_t>(0x0042BE20, s, b + 0x189);
    const uint32_t r = h2::callThis<uint32_t>(0x0042BDE0, s, &tmp);
    wr<uint32_t>(self, 0x18A, tmp);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
