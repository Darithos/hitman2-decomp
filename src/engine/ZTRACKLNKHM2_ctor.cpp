// ZTRACKLNKHM2 constructor -- 0x005092B0 -- run the base constructor (0x004635A0), initialise a small embedded container, install the vtable 0x00657910, register ten engine messages and set a few
// flag bits / default floats; resets two global debug flags.
//
//   ZTRACKLNKHM2* __thiscall ZTRACKLNKHM2_ctor(ZTRACKLNKHM2* this, uint32_t a1, uint32_t a2, uint32_t a3);        // RET 0xC; EAX = this on the only path
//
// MSVC 6 C++ exception frame (push -1 / handler 0x00633F76 / fs:[0]) NOT reproduced (not observable except while unwinding an exception; the state dword updates are dead). The code compares addresses
// of embedded fields with each other and with the address of the stack argument slot ([esp+0x2c] = &a3) around the container initialisation (cmp ecx,edx / cmp edi,ecx / ...): the compared
// addresses are all different, so every jz falls through and the stores happen unconditionally; they are folded into plain stores here.
//
// 0x004635A0(this, a1, a2, a3);                                   // __thiscall, RET 12 (base constructor); result ignored
// P = this + 0x6CA:  [P+0]..[P+0xC] = 0; [P+0x10] = 0; [P+0x14] = 0; [P+0x18] = 0; [P+0x28] = 0; [P+0x1C] = 1;
//                    [P+0x18] = 0xFF63C000; [P+0x14] = [P+0x18]; [P+0x0C] = [P+0x14]; [P+8] = [P+0xC]; [P+4] = [P+8]; [P+0] = [P+4];        // all six end up 0xFF63C000, [P+0x10] stays 0
//                    [P+0x20] = 1.0f (0x3F800000)
// [this+0x76E] = [this+0x772] = [this+0x776] = 0;  0x00503C40(this+0x7AD);                // __thiscall, no args
// [this] = 0x00657910;  [this+0x76A] = 0;  [this+0x762] = 0;
// for the ten (name, line) pairs (0x0068B398,0x53)->+0x732  (0x0068DFB0,0x54)->+0x734  (0x0068E0AC,0x55)->+0x736  (0x0068DA04,0x56)->+0x738  (0x00687EE0,0x57)->+0x73C  (0x00686740,0x58)->+0x73A
//     (0x00686290,0x59)->+0x73E  (0x00686284,0x5A)->+0x740  (0x0068E09C,0x5B)->+0x742  (0x00687EAC,0x5C)->+0x744:
//     word [this+off] = (uint16) 0x004206E0(g_pSysInterface->0x98, name, 0, file 0x0068E0BC, line);        // RegisterZMsg: __thiscall, 4 stack args, RET 16; ONLY AX is stored (the upper EAX bits are ignored)
// [this+0x7A3] = ([this+0x7A3] & 0xFC) | 0x80;  [this+0x752] = 0;  [this+0x54] = this+0x7AD;  [this+0x7A5] = 1.0f;  global byte 0x006AFB6E = 0;  global byte 0x006AFB6D = 0;
// [this+0x7A3] |= 0x40;  [this+0x7A4] = ([this+0x7A4] & 0xE2) | 2;  [this+0x417] = [this+0x41B] = 3.0f (0x40400000);  [this+0x7A9] = 0;  [this+0x42B] = 100.0f (0x42C80000);
// return this;                                                     // mov eax,esi
//
// EAX AT THE RET: `this` in full (mov eax,esi); no callee EAX is returned, so no callee-EAX preload is needed. g_pSysInterface (0x006A8C64) is re-read before each of the ten calls (->0x98); the two
// globals 0x006AFB6D / 0x006AFB6E are written as bytes.
// Unchecked by the lab: the real callees (all mocked), the EH unwinding. The original saves/restores EBX/EBP/ESI/EDI; ours leaves them to the ABI.
// Verified in the function lab (tests/lab/ZTRACKLNKHM2_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
inline uint32_t K(uintptr_t a) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(a))); }       // the address of a string constant in .data
inline void reg(void* self, uint32_t off, uintptr_t name, uint32_t line) {
    const uint32_t r = h2::callThis<uint32_t>(0x004206E0, rdp(h2::gp(0x006A8C64), 0x98), K(name), 0u, K(0x0068E0BC), line);
    wr<uint16_t>(self, off, static_cast<uint16_t>(r));
}
} // namespace

uint32_t __fastcall ZTRACKLNKHM2_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    uint8_t* const p = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x004635A0, self, a1, a2, a3);
    uint8_t* const P = p + 0x6CA;
    wr<uint32_t>(P, 0x00, 0u);
    wr<uint32_t>(P, 0x04, 0u);
    wr<uint32_t>(P, 0x08, 0u);
    wr<uint32_t>(P, 0x0C, 0u);
    wr<uint32_t>(P, 0x10, 0u);
    wr<uint32_t>(P, 0x14, 0u);
    wr<uint32_t>(P, 0x18, 0u);
    wr<uint32_t>(P, 0x28, 0u);
    wr<uint32_t>(P, 0x1C, 1u);
    wr<uint32_t>(P, 0x18, 0xFF63C000u);
    wr<uint32_t>(P, 0x14, rd<uint32_t>(P, 0x18));
    wr<uint32_t>(P, 0x0C, rd<uint32_t>(P, 0x14));
    wr<uint32_t>(P, 0x08, rd<uint32_t>(P, 0x0C));
    wr<uint32_t>(P, 0x04, rd<uint32_t>(P, 0x08));
    wr<uint32_t>(P, 0x00, rd<uint32_t>(P, 0x04));
    wr<uint32_t>(P, 0x20, 0x3F800000u);
    wr<uint32_t>(self, 0x76E, 0u);
    wr<uint32_t>(self, 0x772, 0u);
    wr<uint32_t>(self, 0x776, 0u);
    h2::callThis<uint32_t>(0x00503C40, p + 0x7AD);
    wr<uint32_t>(self, 0x00, 0x00657910u);
    wr<uint32_t>(self, 0x76A, 0u);
    wr<uint32_t>(self, 0x762, 0u);
    reg(self, 0x732, 0x0068B398, 0x53);
    reg(self, 0x734, 0x0068DFB0, 0x54);
    reg(self, 0x736, 0x0068E0AC, 0x55);
    reg(self, 0x738, 0x0068DA04, 0x56);
    reg(self, 0x73C, 0x00687EE0, 0x57);
    reg(self, 0x73A, 0x00686740, 0x58);
    reg(self, 0x73E, 0x00686290, 0x59);
    reg(self, 0x740, 0x00686284, 0x5A);
    reg(self, 0x742, 0x0068E09C, 0x5B);
    reg(self, 0x744, 0x00687EAC, 0x5C);
    const uint8_t cl = static_cast<uint8_t>((rd<uint8_t>(self, 0x7A3) & 0xFCu) | 0x80u);
    wr<uint32_t>(self, 0x752, 0u);
    wr<uint32_t>(self, 0x54, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p + 0x7AD)));
    wr<uint8_t>(self, 0x7A3, cl);
    wr<uint32_t>(self, 0x7A5, 0x3F800000u);
    h2::gset<uint8_t>(0x006AFB6E, 0);
    h2::gset<uint8_t>(0x006AFB6D, 0);
    wr<uint8_t>(self, 0x7A3, static_cast<uint8_t>(rd<uint8_t>(self, 0x7A3) | 0x40u));
    const uint8_t dl = static_cast<uint8_t>((rd<uint8_t>(self, 0x7A4) & 0xE2u) | 0x02u);
    wr<uint32_t>(self, 0x417, 0x40400000u);
    wr<uint32_t>(self, 0x41B, 0x40400000u);
    wr<uint32_t>(self, 0x7A9, 0u);
    wr<uint8_t>(self, 0x7A4, dl);
    wr<uint32_t>(self, 0x42B, 0x42C80000u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
