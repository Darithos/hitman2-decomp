// ZItemWeapon::vf005 (save-game serialiser) -- 0x00475D80 -- writes the weapon's fields to a ZSaveGame stream, in a fixed order, through the stream operators
// 0x0042BDC0 (operator<<(int), pushes 4 bytes), 0x0042BE00 (operator<<(bool/byte), 1 byte), 0x0042BE80 (operator<<(float*), 12 bytes), 0x0042BFF0 (operator>>(LINKSORTREFTAB*)) and
// the base-class serialiser 0x004735F0. Each stream operator is thiscall, RET 4, and returns its `this` (ESI) on its only path; chains `ecx = eax` pass the previous result on.
//
//   uint32_t __thiscall ZItemWeapon_vf005(ZItemWeapon* this, ZSaveGame* stream);    // RET 4
//
// EAX AT THE RET: `mov al,1` after `call 0x42be00` (which returns its receiver on its only path): EAX = (result of the last 0x42BE00 call & 0xFFFFFF00) | 1.
// Order (s = stream; i32 = 0x42BDC0, b8 = 0x42BE00, f12 = 0x42BE80, ld = 0x42BFF0):
//   0x4735F0(this, s); f12(s, this+0x86); i32(s,[+0x92]); i32(s,[+0x96]); i32(i32(s,[+0x9A]), [+0x9E]);
//   tmp = {?, [+0xA7], byte[+0xA6]};  0x5E5F20(&tmp, this+0xA2) copies the dword [+0xA2] into tmp[0];  b8(i32(i32(s, tmp0), tmp1), tmp2)
//   i32(i32(i32(s,[+0xAB]), [+0xAF]), [+0xB3]); i32(s,[+0xB7]); i32(s,[+0x82]); i32(i32(i32(i32(s,[+0xBF]), [+0xC3]), [+0xC7]), [+0xCB]);
//   f12(s, this+0xCF); i32(i32(s,[+0xDB]), [+0xDF]); b8(b8(s, byte[+0xED]), byte[+0xEE]); b8 chain over bytes [+0xEF .. +0xF3] (5 calls);
//   ld(s, [+0xBB]); i32(s, [+0x5C]); r = b8(s, byte[+0xF4]);   return (r & ~0xFF) | 1.
// The original builds a 12-byte stack temporary whose three dwords are consumed, one per call, by the three RET 4 callees after 0x5E5F20 (it pushes args for them in advance).
// Reads of the object fields happen right before the calls that use them, as in the original. Verified in the function lab (tests/lab/ZItemWeapon_vf005.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

static inline uint32_t ZIW5_i32(uint32_t s, uint32_t v) { return h2::callThis<uint32_t>(0x0042BDC0, reinterpret_cast<const void*>(static_cast<uintptr_t>(s)), v); }
static inline uint32_t ZIW5_b8(uint32_t s, uint32_t v) { return h2::callThis<uint32_t>(0x0042BE00, reinterpret_cast<const void*>(static_cast<uintptr_t>(s)), v); }
static inline uint32_t ZIW5_f12(uint32_t s, const void* p) { return h2::callThis<uint32_t>(0x0042BE80, reinterpret_cast<const void*>(static_cast<uintptr_t>(s)), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p))); }

uint32_t __fastcall ZItemWeapon_vf005(void* self, void* /*edx*/, uint32_t stream) {
    const uint8_t* const b = static_cast<const uint8_t*>(self);
    const uint32_t s = stream;
    h2::callThis<uint32_t>(0x004735F0, self, s);
    ZIW5_f12(s, b + 0x86);
    ZIW5_i32(s, h2::rd<uint32_t>(self, 0x92));
    ZIW5_i32(s, h2::rd<uint32_t>(self, 0x96));
    {
        const uint32_t v2 = h2::rd<uint32_t>(self, 0x9E);
        const uint32_t v1 = h2::rd<uint32_t>(self, 0x9A);
        ZIW5_i32(ZIW5_i32(s, v1), v2);
    }
    {
        uint32_t tmp[3];
        tmp[2] = h2::rd<uint8_t>(self, 0xA6);
        tmp[1] = h2::rd<uint32_t>(self, 0xA7);
        tmp[0] = 0u;
        h2::callThis<uint32_t>(0x005E5F20, tmp, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(b + 0xA2)));   // *tmp = dword [this+0xA2]
        const uint32_t r3 = ZIW5_i32(s, tmp[0]);
        const uint32_t r4 = ZIW5_i32(r3, tmp[1]);
        ZIW5_b8(r4, tmp[2]);
    }
    {
        const uint32_t v3 = h2::rd<uint32_t>(self, 0xB3);
        const uint32_t v2 = h2::rd<uint32_t>(self, 0xAF);
        const uint32_t v1 = h2::rd<uint32_t>(self, 0xAB);
        ZIW5_i32(ZIW5_i32(ZIW5_i32(s, v1), v2), v3);
    }
    ZIW5_i32(s, h2::rd<uint32_t>(self, 0xB7));
    ZIW5_i32(s, h2::rd<uint32_t>(self, 0x82));
    {
        const uint32_t v4 = h2::rd<uint32_t>(self, 0xCB);
        const uint32_t v3 = h2::rd<uint32_t>(self, 0xC7);
        const uint32_t v2 = h2::rd<uint32_t>(self, 0xC3);
        const uint32_t v1 = h2::rd<uint32_t>(self, 0xBF);
        ZIW5_i32(ZIW5_i32(ZIW5_i32(ZIW5_i32(s, v1), v2), v3), v4);
    }
    ZIW5_f12(s, b + 0xCF);
    {
        const uint32_t v2 = h2::rd<uint32_t>(self, 0xDF);
        const uint32_t v1 = h2::rd<uint32_t>(self, 0xDB);
        ZIW5_i32(ZIW5_i32(s, v1), v2);
    }
    {
        const uint32_t v2 = h2::rd<uint8_t>(self, 0xEE);
        const uint32_t v1 = h2::rd<uint8_t>(self, 0xED);
        ZIW5_b8(ZIW5_b8(s, v1), v2);
    }
    {
        const uint32_t v5 = h2::rd<uint8_t>(self, 0xF3);
        const uint32_t v4 = h2::rd<uint8_t>(self, 0xF2);
        const uint32_t v3 = h2::rd<uint8_t>(self, 0xF1);
        const uint32_t v2 = h2::rd<uint8_t>(self, 0xF0);
        const uint32_t v1 = h2::rd<uint8_t>(self, 0xEF);
        ZIW5_b8(ZIW5_b8(ZIW5_b8(ZIW5_b8(ZIW5_b8(s, v1), v2), v3), v4), v5);
    }
    h2::callThis<uint32_t>(0x0042BFF0, reinterpret_cast<const void*>(static_cast<uintptr_t>(s)), h2::rd<uint32_t>(self, 0xBB));
    ZIW5_i32(s, h2::rd<uint32_t>(self, 0x5C));
    const uint32_t last = ZIW5_b8(s, h2::rd<uint8_t>(self, 0xF4));
    return (last & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
