// FUN_0048d110 -- 0x0048D110 -- checkinside.cpp: Init(a1, DBREAD& rd) of a check-inside event (slot 32 of the vtable 0x0064BBB0 that the constructor stores
// at 0x0048D7EB; no direct caller). Reads its parameters from the DBREAD stream (two dwords, two words, four bools), looks up two scene variables, registers
// a script message, optionally shows the owner geom, and resolves the two referenced geoms; when a needed geom is missing it calls this->vf19.
//
//   uint32_t __thiscall FUN_0048d110(void* this, uint32_t a1, void* rd);   // RET 8; a1 is never read
//
//   [this+0x72] = rd.0x005C1430() ; [this+0x76] = rd.0x005C1430()            (dword readers, __thiscall, no arg, RET)
//   [this+0x7A] (word) = rd.0x005C1530() ; [this+0x7C] (word) = rd.0x005C1530()
//   byte [this+0x7F / 0x80 / 0x81 / 0x88] = (rd.0x005C1330() != 0)           (four bools, `test eax,eax ; setnz`)
//   if ([this+0x76] == 0) { local = 0 ; GetSceneCom(db)->vf34(0x684EB4, &local) ; [this+0x76] = local }
//   byte [this+0x7E] = 1 ; local = 0 ; GetSceneCom(db)->vf34(0x6862B0, &local) ; [this+0x82] = local
//   [this+0x86] (word) = RegisterZMsg(db, 0x68814C, 0, 0x688210, 0x20)       (0x004206E0, 4 args, RET 16)
//   if (byte [this+0x7F]) [this+0x6E]->vf48(1)
//   g = GeomRefToPtr(db, [this+0x72])
//   if (!g && !byte [this+0x80]) { [this+0x6E]->vf113(&str, 1) ; s = ZString dtor 0x005B28D0(&str) ; return this->vf19()  (EAX at the call = s) }
//   if (g && !byte [this+0x80]) return (g & 0xFFFFFF00) | byte [this+0x80]       (`mov al,[esi+0x80]` over the GeomRefToPtr result)
//   g2 = GeomRefToPtr(db, [this+0x82]) ; if (g2) return g2 ; return this->vf19()  (EAX at the call = g2 = 0)
//
// db = [g_pSysInterface+0x98] (re-read for every use). Slots: scene com (vtable 0x0063B380) slot 34 = 0x005B0D60 RET 8; the owner geom at +0x6E (ZGEOM
// family) slot 48 (+0xC0) pops 1 and slot 113 (+0x1C4) = 0x0043C550 pops 2 in every class; this's own vtable 0x0064BBB0 slot 19 (+0x4C) = 0x0042C790, plain RET.
// R2: `str` is the original's 0x80-byte frame region (base-0x80 .. base) handed to vf113 and to the ZString destructor 0x005B28D0 (it frees [str] unless
// it points at the inline storage str+4; it returns [str] then, a frame address: that EAX necessarily differs from the original's frame address).
// Callee-EAX: both vf19 calls go through the naked preload thunk FUN_0048d110_Call19 (EAX = the original's value at the call).
// Global: g_pSysInterface 0x006A8C64 (pointer, unchecked). Verified in tests/lab/FUN_0048d110.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
void* FUN_0048d110_Db() { return h2::rdp(h2::gp(0x006A8C64), 0x98); }
// this->vf19() (+0x4C) with EAX = eaxIn at the call.
__declspec(naked) uint32_t __stdcall FUN_0048d110_Call19(void* /*self*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        call dword ptr [edx + 0x4C]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_0048d110(void* self, void* /*edx*/, uint32_t /*a1*/, void* rd) {
    h2::wr<uint32_t>(self, 0x72, h2::callThis<uint32_t>(0x005C1430, rd));
    h2::wr<uint32_t>(self, 0x76, h2::callThis<uint32_t>(0x005C1430, rd));
    h2::wr<uint16_t>(self, 0x7A, (uint16_t)h2::callThis<uint32_t>(0x005C1530, rd));
    h2::wr<uint16_t>(self, 0x7C, (uint16_t)h2::callThis<uint32_t>(0x005C1530, rd));
    h2::wr<uint8_t>(self, 0x7F, (uint8_t)(h2::callThis<uint32_t>(0x005C1330, rd) != 0));
    h2::wr<uint8_t>(self, 0x80, (uint8_t)(h2::callThis<uint32_t>(0x005C1330, rd) != 0));
    h2::wr<uint8_t>(self, 0x81, (uint8_t)(h2::callThis<uint32_t>(0x005C1330, rd) != 0));
    h2::wr<uint8_t>(self, 0x88, (uint8_t)(h2::callThis<uint32_t>(0x005C1330, rd) != 0));

    uint32_t local;
    if (h2::rd<uint32_t>(self, 0x76) == 0) {
        void* const com = h2::callThis<void*>(0x00422270, FUN_0048d110_Db());
        local = 0;
        h2::vcall<uint32_t>(com, 34, 0x00684EB4u, &local);
        h2::wr<uint32_t>(self, 0x76, local);
    }
    h2::wr<uint8_t>(self, 0x7E, 1);
    {
        void* const com = h2::callThis<void*>(0x00422270, FUN_0048d110_Db());
        local = 0;
        h2::vcall<uint32_t>(com, 34, 0x006862B0u, &local);
        h2::wr<uint32_t>(self, 0x82, local);
    }
    h2::wr<uint16_t>(self, 0x86, (uint16_t)h2::callThis<uint32_t>(0x004206E0, FUN_0048d110_Db(), 0x0068814Cu, 0u, 0x00688210u, 0x20u));
    if (h2::rd<uint8_t>(self, 0x7F) != 0) h2::vcall<uint32_t>(h2::rdp(self, 0x6E), 48, 1u);

    const uint32_t ref = h2::rd<uint32_t>(self, 0x72);
    const uint32_t g = h2::callThis<uint32_t>(0x00424330, FUN_0048d110_Db(), ref);
    const uint8_t flag = h2::rd<uint8_t>(self, 0x80);
    if (g == 0) {
        if (flag == 0) {
            alignas(4) uint8_t str[0x80];
            h2::vcall<uint32_t>(h2::rdp(self, 0x6E), 113, (void*)str, 1u);
            const uint32_t s = h2::callThis<uint32_t>(0x005B28D0, (void*)str);
            return FUN_0048d110_Call19(self, s);
        }
    } else if (flag == 0) {
        return (g & 0xFFFFFF00u) | flag;
    }
    const uint32_t ref2 = h2::rd<uint32_t>(self, 0x82);
    const uint32_t g2 = h2::callThis<uint32_t>(0x00424330, FUN_0048d110_Db(), ref2);
    if (g2 != 0) return g2;
    return FUN_0048d110_Call19(self, g2);
}

} // namespace h2::impl
