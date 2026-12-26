// ZSelectNotify_Init -- 0x004A1C50 -- ZSelectNotify::Init(ZLIST*, DBREAD&) (selectnotify.cpp; RET 8, neither argument is read): look the scene object up by the name at 0x0068973C, keep its id
// at this+0x72, register two messages with the engine database (words at this+0x76 / this+0x7C) and set two constants (this+0x78 = 0x186A0, this+0x7E = 0).
//
//   uint32_t __thiscall ZSelectNotify_Init(void* this, uint32_t zlist, uint32_t dbread);      // RET 8; EAX = the second RegisterZMsg result in full
//
//   E = [g_pSysInterface+0x98];  scene = 0x00422270(E);                // `lea eax,[ecx+0x1C4B]`, thiscall, RET 0
//   id = 0;  scene.vf34(0x0068973C, &id);                              // slot 34 (+0x88), two stack args popped by the callee (RET 8); `id` is the 4-byte local of the leading `push ecx`
//   [this+0x72] = id;
//   m1 = 0x004206E0([g]+0x98 (re-read), 0x00689700, 0, 0x00689710, 0x10);   word[this+0x76] = AX(m1)      // RegisterZMsg, thiscall, RET 0x10
//   [this+0x78] = 0x186A0;
//   m2 = 0x004206E0([g]+0x98 (re-read), 0x006896F0, 0, 0x00689710, 0x12);   word[this+0x7C] = AX(m2)
//   [this+0x7E] = 0;  return m2;
//
// 0x004206E0 starts with `mov eax,fs:[0]` and returns its own EAX, so entry EAX never reaches the result and no preload thunk is needed; the original passes m2 on unchanged (the stores do not
// touch EAX). Receiver of slot 34: the embedded scene object (class unidentified; the same call is verified in FUN_00567870): `receiver unknown slot 34`.
// Verified in the function lab (tests/lab/ZSelectNotify_Init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZSelectNotify_Init(void* self, void* /*edx*/, uint32_t /*zlist*/, uint32_t /*dbread*/) {
    void* const engine0 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t scene = h2::callThis<uint32_t>(0x00422270, engine0);
    uint32_t id = 0;
    h2::vcall<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(scene)), 34, 0x0068973Cu, reinterpret_cast<uint32_t>(&id));
    h2::wr<uint32_t>(self, 0x72, id);
    uint32_t m = h2::callThis<uint32_t>(0x004206E0, h2::rdp(h2::gp(0x006A8C64), 0x98), 0x00689700u, 0u, 0x00689710u, 0x10u);
    h2::wr<uint16_t>(self, 0x76, static_cast<uint16_t>(m));
    h2::wr<uint32_t>(self, 0x78, 0x000186A0u);
    m = h2::callThis<uint32_t>(0x004206E0, h2::rdp(h2::gp(0x006A8C64), 0x98), 0x006896F0u, 0u, 0x00689710u, 0x12u);
    h2::wr<uint16_t>(self, 0x7C, static_cast<uint16_t>(m));
    h2::wr<uint32_t>(self, 0x7E, 0);
    return m;
}

} // namespace h2::impl
