// ZSIGTE_InitData -- 0x004A24D0 -- ZSIGTE::InitData() (sigtecon.cpp): registers three script messages, publishes the geom's reference in the scene
// database, looks up / creates two more scene variables, resolves the stored reference back to a geom pointer and sets the geom's control flags.
//
//   uint32_t __thiscall ZSIGTE_InitData(ZSIGTE* this);   // plain RET, no stack arguments; EAX = the result of SetControl 0x005BBFA0 (last call)
//
//   db = [g_pSysInterface+0x98] (re-read before every use, as the original does)
//   [this+0x91] (word) = RegisterZMsg(db, 0x689800, 0, 0x6897A4, 0x6B)   // 0x004206E0 __thiscall, 4 stack args, RET 16
//   [this+0x72] (word) = RegisterZMsg(db, 0x6897F4, 0, 0x6897A4, 0x6C)
//   [this+0xB3] (word) = RegisterZMsg(db, 0x6897E0, 0, 0x6897A4, 0x6D)
//   [this+0xF3] = 0
//   com = GetSceneCom(db) (0x00422270, no stack arg) ; com->vf23(0x6897D8, GeomPtrToRef(db, [this+0x6E]), 4)
//   com = GetSceneCom(db) ; local = 0 ; com->vf34(0x6897CC, &local)
//   if (local == 0) { com = GetSceneCom(db) ; com->vf23(0x6897CC, GeomPtrToRef(db, [this+0x6E]), 4) }
//   if ([this+0x7C] == 0) { com = GetSceneCom(db) ; local = 0 ; com->vf34(0x6862B0, &local) ; [this+0x7C] = local }
//   [this+0x80] = GeomRefToPtr(db, [this+0x7C]) ; [this+0x78] = [this+0x6E]
//   return SetControl([[this+0x6E]+8], 0, 3)                              // 0x005BBFA0 __thiscall, 2 stack args, RET 8
//
// Slots: the scene-com object is engine+0x1C4B, whose constructor stores the vtable 0x0063B380: slot 23 (+0x5C) = 0x005B0990 RET 12, slot 34 (+0x88) =
// 0x005B0D60 RET 8. GeomPtrToRef 0x00424310 / GeomRefToPtr 0x00424330: `mov ecx,[ecx+4] ; jmp`, __thiscall, one stack argument (targets end RET 4).
// Callee-EAX: only the last call's result reaches EAX; 0x005BBFA0 writes EAX at 0x005BBFFB, which every path passes (read from its asm): no preload.
// The vcall results are ignored. `local` is the original's single frame dword (`push ecx`).
// Global: g_pSysInterface 0x006A8C64 (pointer, unchecked, read 10 times). Verified in tests/lab/ZSIGTE_InitData.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
void* ZsiInit_Db() { return h2::rdp(h2::gp(0x006A8C64), 0x98); }
}

uint32_t __fastcall ZSIGTE_InitData(void* self, void* /*edx*/) {
    h2::wr<uint16_t>(self, 0x91, (uint16_t)h2::callThis<uint32_t>(0x004206E0, ZsiInit_Db(), 0x00689800u, 0u, 0x006897A4u, 0x6Bu));
    h2::wr<uint16_t>(self, 0x72, (uint16_t)h2::callThis<uint32_t>(0x004206E0, ZsiInit_Db(), 0x006897F4u, 0u, 0x006897A4u, 0x6Cu));
    h2::wr<uint16_t>(self, 0xB3, (uint16_t)h2::callThis<uint32_t>(0x004206E0, ZsiInit_Db(), 0x006897E0u, 0u, 0x006897A4u, 0x6Du));
    h2::wr<uint32_t>(self, 0xF3, 0u);

    void* com = h2::callThis<void*>(0x00422270, ZsiInit_Db());
    {
        const uint32_t geom = h2::rd<uint32_t>(self, 0x6E);
        const uint32_t ref = h2::callThis<uint32_t>(0x00424310, ZsiInit_Db(), geom);
        h2::vcall<uint32_t>(com, 23, 0x006897D8u, ref, 4u);
    }
    com = h2::callThis<void*>(0x00422270, ZsiInit_Db());
    uint32_t local = 0;
    h2::vcall<uint32_t>(com, 34, 0x006897CCu, &local);
    if (local == 0) {
        com = h2::callThis<void*>(0x00422270, ZsiInit_Db());
        void* const db = ZsiInit_Db();
        const uint32_t geom = h2::rd<uint32_t>(self, 0x6E);
        const uint32_t ref = h2::callThis<uint32_t>(0x00424310, db, geom);
        h2::vcall<uint32_t>(com, 23, 0x006897CCu, ref, 4u);
    }
    if (h2::rd<uint32_t>(self, 0x7C) == 0) {
        com = h2::callThis<void*>(0x00422270, ZsiInit_Db());
        local = 0;
        h2::vcall<uint32_t>(com, 34, 0x006862B0u, &local);
        h2::wr<uint32_t>(self, 0x7C, local);
    }
    const uint32_t ref = h2::rd<uint32_t>(self, 0x7C);
    h2::wr<uint32_t>(self, 0x80, h2::callThis<uint32_t>(0x00424330, ZsiInit_Db(), ref));
    const uint32_t geom = h2::rd<uint32_t>(self, 0x6E);
    h2::wr<uint32_t>(self, 0x78, geom);
    return h2::callThis<uint32_t>(0x005BBFA0, h2::rdp((void*)(uintptr_t)geom, 8), 0u, 3u);
}

} // namespace h2::impl
