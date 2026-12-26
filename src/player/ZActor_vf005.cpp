// ZActor vtable slot 5 -- 0x00463D10 (1,031 bytes) -- ZActor::Save(ZSaveGame*): the ZLNKWHANDS base part (0x00480790), then about 90 fields of the actor
// through the stream operators, with one optional block (the table behind this->0x5AD).
//
//   uint32_t __thiscall ZActor_vf005(ZActor* this, ZSaveGame* stream);    // RET 4; EAX: see below
//
// Callees (all __thiscall, RET 4, each read in its asm): 0x00480790 base Save (result ignored: the original does not test AL); i32 = 0x0042BDC0 operator<<(int),
// b8 = 0x0042BE00 operator<<(bool), f12 = 0x0042BE80 operator<<(float[3]): the three return their receiver (`mov eax,esi`) and the original chains them
// (`mov ecx,eax`), so a chain's receiver is the previous result; 0x005E5F20 (`*this = *arg`, used on a stack temporary); 0x00424310 GeomPtrToRef on
// g_pSysInterface->0x98. Virtual: stream slot 4 (`call [edx+0x10]`, the raw write (ptr, bytes)), receiver = the stream itself, three times in the optional block.
//
// Order (s = stream; a chain is written inner call first):
//   base(this, s); i32 x3 chain [547],[54F],[553];
//   tmp = {?, [560]}; 0x5E5F20(&tmp[0], this+0x55C); chain i32 [557], b8 byte[55B], i32 tmp[0] (= [55C]), i32 tmp[1] (= [560]);
//   chain i32 [568],[56C],[570]; i32 [574]; i32 [578]; f12 this+0x57C; f12 this+0x588; chain i32 [594], f12 this+0x598;
//   i32(s, GeomPtrToRef(sys->0x98, [513]));
//   has = [5AD] != 0; b8(s, (s & 0xFFFFFF00) | has)      <- the original writes BL into the low byte of its own stream ARGUMENT slot and pushes that dword
//   if (has) { p = [5AD] (re-read before each use): s->vf4(p+8, 4); i32(s, [p+4]); s->vf4([p+0xC], [p+8] << 4); s->vf4([p+0x10], [p+8] << 2); }
//   chain b8 byte[5B1], f12 this+0x5B2, f12 this+0x5BE, i32 [5CA], i32 [5CE]; i32 [5D2]; i32 [5D6]; i32 [5A4];
//   chain b8 byte[5DA], i32 [5DB], b8 byte[5DF]; chain b8 byte[5E0], b8 byte[5E1]; chain i32 [64F],[653],[657]; chain i32 [65B],[65F],[663],[667];
//   chain i32 [66B], b8 byte[66F], i32 [670]; i32 [67E]; i32 [682]; i32 [67A]; i32 [564];
//   4 x chain i32 [4D3+16k], [4D7+16k], [4DB+16k], [4DF+16k];
//   i32 [4CF],[6A6],[6AA],[6AE],[6B2],[6B6],[6BA],[6BE],[6C5]; b8 byte[6C2]; i32 [54B]; r = b8(s, byte[6C9]);
//
// EAX AT THE RET: `mov al,1` after the last 0x0042BE00, which writes all of EAX on its only path: (r & 0xFFFFFF00) | 1.
// PS2 twin (ZActor::Save, high): same order of writes; nothing in it disagrees with the asm.
// Global read: 0x006A8C64 (pointer). Verified in the function lab (tests/lab/ZActor_vf005.cpp, two path-group blocks).
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

static inline const void* ZA5_p(uint32_t v) { return reinterpret_cast<const void*>(static_cast<uintptr_t>(v)); }
static inline uint32_t ZA5_u(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
static inline uint32_t ZA5_i32(uint32_t s, uint32_t v) { return h2::callThis<uint32_t>(0x0042BDC0, ZA5_p(s), v); }
static inline uint32_t ZA5_b8(uint32_t s, uint32_t v) { return h2::callThis<uint32_t>(0x0042BE00, ZA5_p(s), v); }
static inline uint32_t ZA5_f12(uint32_t s, const void* p) { return h2::callThis<uint32_t>(0x0042BE80, ZA5_p(s), ZA5_u(p)); }

uint32_t __fastcall ZActor_vf005(void* self, void* /*edx*/, uint32_t stream) {
    const uint8_t* const b = static_cast<const uint8_t*>(self);
    const uint32_t s = stream;
    h2::callThis<uint32_t>(0x00480790, self, s);
    {
        const uint32_t v3 = h2::rd<uint32_t>(self, 0x553);
        const uint32_t v2 = h2::rd<uint32_t>(self, 0x54F);
        const uint32_t v1 = h2::rd<uint32_t>(self, 0x547);
        ZA5_i32(ZA5_i32(ZA5_i32(s, v1), v2), v3);
    }
    {
        uint32_t tmp[2];
        tmp[1] = h2::rd<uint32_t>(self, 0x560);
        tmp[0] = tmp[1];
        h2::callThis<uint32_t>(0x005E5F20, tmp, ZA5_u(b + 0x55C));                 // tmp[0] = dword [this+0x55C]
        const uint32_t v1 = h2::rd<uint32_t>(self, 0x557);
        const uint32_t v2 = h2::rd<uint8_t>(self, 0x55B);
        ZA5_i32(ZA5_i32(ZA5_b8(ZA5_i32(s, v1), v2), tmp[0]), tmp[1]);
    }
    {
        const uint32_t v3 = h2::rd<uint32_t>(self, 0x570);
        const uint32_t v2 = h2::rd<uint32_t>(self, 0x56C);
        const uint32_t v1 = h2::rd<uint32_t>(self, 0x568);
        ZA5_i32(ZA5_i32(ZA5_i32(s, v1), v2), v3);
    }
    ZA5_i32(s, h2::rd<uint32_t>(self, 0x574));
    ZA5_i32(s, h2::rd<uint32_t>(self, 0x578));
    ZA5_f12(s, b + 0x57C);
    ZA5_f12(s, b + 0x588);
    {
        const uint32_t v1 = h2::rd<uint32_t>(self, 0x594);
        ZA5_f12(ZA5_i32(s, v1), b + 0x598);
    }
    {
        const uint32_t geom = h2::rd<uint32_t>(self, 0x513);
        const void* const db = h2::rdp(h2::gp(0x006A8C64), 0x98);
        ZA5_i32(s, h2::callThis<uint32_t>(0x00424310, db, geom));
    }
    const uint32_t has = h2::rd<uint32_t>(self, 0x5AD) != 0u ? 1u : 0u;
    ZA5_b8(s, (s & 0xFFFFFF00u) | has);
    if (has != 0u) {
        const void* const sp = ZA5_p(s);
        h2::vcall<uint32_t>(sp, 4, h2::rd<uint32_t>(self, 0x5AD) + 8u, 4u);
        ZA5_i32(s, h2::rd<uint32_t>(h2::rdp(self, 0x5AD), 4));
        {
            const void* const p = h2::rdp(self, 0x5AD);
            const uint32_t n = h2::rd<uint32_t>(p, 8);
            const uint32_t d = h2::rd<uint32_t>(p, 0xC);
            h2::vcall<uint32_t>(sp, 4, d, n << 4);
        }
        {
            const void* const p = h2::rdp(self, 0x5AD);
            const uint32_t n = h2::rd<uint32_t>(p, 8);
            const uint32_t d = h2::rd<uint32_t>(p, 0x10);
            h2::vcall<uint32_t>(sp, 4, d, n << 2);
        }
    }
    {
        const uint32_t v5 = h2::rd<uint32_t>(self, 0x5CE);
        const uint32_t v4 = h2::rd<uint32_t>(self, 0x5CA);
        const uint32_t v1 = h2::rd<uint8_t>(self, 0x5B1);
        ZA5_i32(ZA5_i32(ZA5_f12(ZA5_f12(ZA5_b8(s, v1), b + 0x5B2), b + 0x5BE), v4), v5);
    }
    ZA5_i32(s, h2::rd<uint32_t>(self, 0x5D2));
    ZA5_i32(s, h2::rd<uint32_t>(self, 0x5D6));
    ZA5_i32(s, h2::rd<uint32_t>(self, 0x5A4));
    {
        const uint32_t v2 = h2::rd<uint32_t>(self, 0x5DB);
        const uint32_t v3 = h2::rd<uint8_t>(self, 0x5DF);
        const uint32_t v1 = h2::rd<uint8_t>(self, 0x5DA);
        ZA5_b8(ZA5_i32(ZA5_b8(s, v1), v2), v3);
    }
    {
        const uint32_t v2 = h2::rd<uint8_t>(self, 0x5E1);
        const uint32_t v1 = h2::rd<uint8_t>(self, 0x5E0);
        ZA5_b8(ZA5_b8(s, v1), v2);
    }
    {
        const uint32_t v3 = h2::rd<uint32_t>(self, 0x657);
        const uint32_t v2 = h2::rd<uint32_t>(self, 0x653);
        const uint32_t v1 = h2::rd<uint32_t>(self, 0x64F);
        ZA5_i32(ZA5_i32(ZA5_i32(s, v1), v2), v3);
    }
    {
        const uint32_t v4 = h2::rd<uint32_t>(self, 0x667);
        const uint32_t v3 = h2::rd<uint32_t>(self, 0x663);
        const uint32_t v2 = h2::rd<uint32_t>(self, 0x65F);
        const uint32_t v1 = h2::rd<uint32_t>(self, 0x65B);
        ZA5_i32(ZA5_i32(ZA5_i32(ZA5_i32(s, v1), v2), v3), v4);
    }
    {
        const uint32_t v3 = h2::rd<uint32_t>(self, 0x670);
        const uint32_t v1 = h2::rd<uint32_t>(self, 0x66B);
        const uint32_t v2 = h2::rd<uint8_t>(self, 0x66F);
        ZA5_i32(ZA5_b8(ZA5_i32(s, v1), v2), v3);
    }
    ZA5_i32(s, h2::rd<uint32_t>(self, 0x67E));
    ZA5_i32(s, h2::rd<uint32_t>(self, 0x682));
    ZA5_i32(s, h2::rd<uint32_t>(self, 0x67A));
    ZA5_i32(s, h2::rd<uint32_t>(self, 0x564));
    for (uint32_t k = 0; k < 4u; ++k) {
        const uint32_t o = 0x4D3u + 16u * k;
        const uint32_t v4 = h2::rd<uint32_t>(self, o + 12u);
        const uint32_t v3 = h2::rd<uint32_t>(self, o + 8u);
        const uint32_t v2 = h2::rd<uint32_t>(self, o + 4u);
        const uint32_t v1 = h2::rd<uint32_t>(self, o);
        ZA5_i32(ZA5_i32(ZA5_i32(ZA5_i32(s, v1), v2), v3), v4);
    }
    ZA5_i32(s, h2::rd<uint32_t>(self, 0x4CF));
    ZA5_i32(s, h2::rd<uint32_t>(self, 0x6A6));
    ZA5_i32(s, h2::rd<uint32_t>(self, 0x6AA));
    ZA5_i32(s, h2::rd<uint32_t>(self, 0x6AE));
    ZA5_i32(s, h2::rd<uint32_t>(self, 0x6B2));
    ZA5_i32(s, h2::rd<uint32_t>(self, 0x6B6));
    ZA5_i32(s, h2::rd<uint32_t>(self, 0x6BA));
    ZA5_i32(s, h2::rd<uint32_t>(self, 0x6BE));
    ZA5_i32(s, h2::rd<uint32_t>(self, 0x6C5));
    ZA5_b8(s, h2::rd<uint8_t>(self, 0x6C2));
    ZA5_i32(s, h2::rd<uint32_t>(self, 0x54B));
    const uint32_t r = ZA5_b8(s, h2::rd<uint8_t>(self, 0x6C9));
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
