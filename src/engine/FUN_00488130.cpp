// FUN_00488130 -- 0x00488130 -- constructor-like initialiser of a message-forward object (action.cpp): fills two 8-dword tables and looks a value up in the scene database.
//
//   uint32_t __thiscall FUN_00488130(void* this);            // plain RET, no stack argument; EAX = this
//
// 8 dwords at this+0x604 = 0xFFFFFFFF;  8 dwords at this+0x624 = 0x3F800000 (1.0f)       // `rep stosd` x2 in the original (direction flag clear), written here as loops
// db = 0x00422270([g_pSysInterface+0x98]);                  // __thiscall, no stack arg (`lea eax,[ecx+0x1C4B]`): the receiver below
// local = 0;
// db->vf[0x88/4 = 34](0x00684EB4, &local);                   // 2 stack args, result ignored (EAX is overwritten by `mov eax,esi`)
// [this] = local;
// return this;
// The slot number is only the call displacement. Global read: g_pSysInterface 0x006A8C64 (pointer, unchecked).
// Verified in tests/lab/FUN_00488130.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_00488130(void* self, void* /*edx*/) {
    for (uint32_t i = 0; i < 8; ++i) h2::wr<uint32_t>(self, 0x604u + i * 4u, 0xFFFFFFFFu);
    for (uint32_t i = 0; i < 8; ++i) h2::wr<uint32_t>(self, 0x624u + i * 4u, 0x3F800000u);
    const void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const db = h2::callThis<void*>(0x00422270, engine);
    uint32_t local = 0;
    h2::vcall<uint32_t>(db, 34, 0x00684EB4u, reinterpret_cast<uint32_t>(&local));
    h2::wr<uint32_t>(self, 0, local);
    return self;
}

} // namespace h2::impl
