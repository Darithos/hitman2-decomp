// ZCAMERA vtable slot 5 -- 0x00435730 -- serialise the camera into the stream `s` (the save writer; ZCAMERA_vf006 is the matching reader).
//
//   uint32_t __thiscall ZCAMERA_vf005(ZCAMERA* this, void* s);       // RET 4; EAX = (result of the LAST s << dword call, bits 8..31) | 1, or the 0x0043BBF0 result when its AL is 0
//
// r = 0x0043BBF0(this, s);  if ((uint8_t)r == 0) return r;                                  // base-class writer (__thiscall, 1 stack arg); EAX of the early exit = that result in full
// W(v) = 0x0042BDC0(s, v)  (operator<<(dword): __thiscall RET 4, returns the stream),  B(v) = 0x0042BE00(s, v) (operator<<(byte)),  vcall(s, slot 4 = +0x10, ptr, n) = write n bytes
// W(this->0x28);  for (i = 0; i < this->0x28 (re-read, unsigned; do-while after the first test); ++i)           // the array element pointers live at this+0x20+4*i
//     W(GeomPtrToRef(sys->0x98, (*(this+0x20+4*i))->0x54));                                  // 0x00424310, __thiscall 1 arg; the element is dereferenced unchecked
// W(GeomPtrToRef(sys->0x98, this->0x18));  W(GeomPtrToRef(sys->0x98, this->0x18E /*unaligned*/));
// W(0x1C); W(0x2C); W(0x30); W(0x34); 0x0042BE80(s, this+0x38) (12-byte vec write); W(0x44) .. W(0x74 step 4); s.vf4(this+0x78, 0x34); s.vf4(this+0xAC, 0xC0);
// B((uint8)0x16C); W(0x16D); W(0x171); W(0x175); W(0x179); W(0x17D); W(0x181); B((uint8)0x189); r = W(0x18A);
// return (r & 0xFFFFFF00) | 1;                                                               // `mov al,1` after the last call: bits 8..31 are the last callee's EAX (the stream pointer in the real code)
// Callee EAX: 0x0043BBF0 ends in `mov al,1` after a call that returns the stream (EAX upper bits = stream), it never reads the caller's EAX; 0x0042BDC0 returns ESI (the stream) on its only path.
// Global read: 0x006A8C64 (pointer, 3 reads).
// Verified in the function lab (tests/lab/ZCAMERA_vf005.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZCAMERA_vf005(void* self, void* /*edx*/, void* s) {
    const uint32_t r0 = h2::callThis<uint32_t>(0x0043BBF0, self, s);
    if ((r0 & 0xFFu) == 0) return r0;
    h2::callThis<uint32_t>(0x0042BDC0, s, rd<uint32_t>(self, 0x28));
    if (rd<uint32_t>(self, 0x28) != 0) {
        uint32_t i = 0;
        uint32_t cnt;
        do {
            const uint32_t a = rd<uint32_t>(rdp(self, 0x20 + 4 * i), 0x54);
            const uint32_t ref = h2::callThis<uint32_t>(0x00424310, rdp(h2::gp(0x006A8C64), 0x98), a);
            h2::callThis<uint32_t>(0x0042BDC0, s, ref);
            cnt = rd<uint32_t>(self, 0x28);
            ++i;
        } while (i < cnt);
    }
    {
        const uint32_t v = rd<uint32_t>(self, 0x18);
        const uint32_t ref = h2::callThis<uint32_t>(0x00424310, rdp(h2::gp(0x006A8C64), 0x98), v);
        h2::callThis<uint32_t>(0x0042BDC0, s, ref);
    }
    {
        const uint32_t v = rd<uint32_t>(self, 0x18E);
        const uint32_t ref = h2::callThis<uint32_t>(0x00424310, rdp(h2::gp(0x006A8C64), 0x98), v);
        h2::callThis<uint32_t>(0x0042BDC0, s, ref);
    }
    static const uint16_t kHead[] = {0x1C, 0x2C, 0x30, 0x34};
    for (uint16_t off : kHead) h2::callThis<uint32_t>(0x0042BDC0, s, rd<uint32_t>(self, off));
    h2::callThis<uint32_t>(0x0042BE80, s, (uint8_t*)self + 0x38);
    for (uint32_t off = 0x44; off <= 0x74; off += 4) h2::callThis<uint32_t>(0x0042BDC0, s, rd<uint32_t>(self, off));
    h2::vcall<uint32_t>(s, 4, (uint8_t*)self + 0x78, 0x34u);
    h2::vcall<uint32_t>(s, 4, (uint8_t*)self + 0xAC, 0xC0u);
    h2::callThis<uint32_t>(0x0042BE00, s, (uint32_t)rd<uint8_t>(self, 0x16C));
    static const uint16_t kMid[] = {0x16D, 0x171, 0x175, 0x179, 0x17D, 0x181};
    for (uint16_t off : kMid) h2::callThis<uint32_t>(0x0042BDC0, s, rd<uint32_t>(self, off));
    h2::callThis<uint32_t>(0x0042BE00, s, (uint32_t)rd<uint8_t>(self, 0x189));
    const uint32_t r = h2::callThis<uint32_t>(0x0042BDC0, s, rd<uint32_t>(self, 0x18A));
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
