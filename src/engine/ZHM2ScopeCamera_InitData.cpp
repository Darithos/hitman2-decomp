// ZHM2ScopeCamera_InitData -- 0x004EF960 -- hm2scopecamera.cpp: ZHM2ScopeCamera::InitData() (Ghidra name; direct caller 0x004F2DF2 in Load, also the .rdata slot 0x006548C4).
// Looks up 18 text / message ids with 0x004206E0 (__thiscall on the engine object [g_pSysInterface+0x98], RET 16: (name, 0, 0x0068C460 = the source file name, line)) and
// stores the low word of each result in this (the order of the table below = the original's call order; lines 0xA1..0xB3 without 0xA5), registers the input map
// [sys+0x1704]->vf3(0x006AEF2C, 0x0068C3A4, 0) ([vt+0x0C], three pops) and enables it with [sys+0x1704]->vf27(0x0068C3A4) ([vt+0x6C], one pop), then initialises the zoom
// state: byte this[0x1AB] = 1; dword this[0x19A] = 0 (guarded by an inlined self-assignment check: the original compares this+0x19A with the address of its own stack
// local, `lea ecx,[esp+4] ; cmp eax,ecx ; je`, which a real object never equals: reproduced with a local of this function); byte this[0x1A6] = 0; this[0x19E] = 1.5f
// (0x3FC00000); this[0x1A2] = 1.0f (0x3F800000); dword this[0x82] = 0; byte this[0x1AE] = 0.
//
//   void* __thiscall ZHM2ScopeCamera_InitData(ZHM2ScopeCamera* this);    // plain RET; EAX = this+0x19A (`lea eax,[esi+0x19a]` is the last write of EAX)
//
// Pop counts: 0x004206E0 RET 16 (its own `ret 0x10`); [sys+0x1704] (the ZInputActions object: receiver read from the system interface, class not stored here) slot 3 with
// three pops and slot 27 with one, as in CMainMenu_Init / CIngameMap_Load (slot 3) and ZHITMAN2_vf338 (slot 27); the original's epilogue (`pop esi ; pop ecx ; ret`) balances
// only with those counts. Global: g_pSysInterface 0x006A8C64 (pointer, unchecked), re-read before every call as in the original.
// Verified in the function lab (tests/lab/ZHM2ScopeCamera_InitData.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
struct ZHM2ScopeCamera_InitData_Id { uint32_t name; uint32_t line; uint32_t off; };
const ZHM2ScopeCamera_InitData_Id ZHM2ScopeCamera_InitData_ids[18] = {
    {0x0068B018, 0xA1, 0x96}, {0x0068B004, 0xA2, 0x98}, {0x0068AFE0, 0xA3, 0x9E}, {0x0068AFBC, 0xA4, 0xA0}, {0x0068C454, 0xA6, 0xA2}, {0x0068C448, 0xA7, 0xA4},
    {0x00687590, 0xA8, 0xA6}, {0x00687578, 0xA9, 0xA8}, {0x0068C438, 0xAA, 0xAE}, {0x0068C42C, 0xAB, 0xB0}, {0x0068C420, 0xAC, 0xB2}, {0x0068C414, 0xAD, 0xAA},
    {0x0068C404, 0xAE, 0xAC}, {0x0068C3F4, 0xAF, 0xB4}, {0x006878EC, 0xB0, 0xB6}, {0x0068C3E0, 0xB1, 0xB8}, {0x0068C3D0, 0xB2, 0xBA}, {0x0068C3B4, 0xB3, 0xBC},
};
} // namespace

void* __fastcall ZHM2ScopeCamera_InitData(void* self, void* /*edx*/) {
    uint8_t* const t = static_cast<uint8_t*>(self);
    for (const ZHM2ScopeCamera_InitData_Id& e : ZHM2ScopeCamera_InitData_ids) {
        const void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
        const uint32_t id = h2::callThis<uint32_t>(0x004206E0, eng, e.name, 0u, 0x0068C460u, e.line);
        h2::wr<uint16_t>(t, e.off, static_cast<uint16_t>(id));
    }
    h2::vcall<uint32_t>(h2::rdp(h2::gp(0x006A8C64), 0x1704), 3, 0x006AEF2Cu, 0x0068C3A4u, 0u);
    h2::vcall<uint32_t>(h2::rdp(h2::gp(0x006A8C64), 0x1704), 27, 0x0068C3A4u);
    uint32_t local = 0;    // stands for the original's stack local of the self-assignment guard
    uint8_t* const field = t + 0x19A;
    h2::wr<uint8_t>(t, 0x1AB, 1);
    if (field != reinterpret_cast<uint8_t*>(&local)) h2::wr<uint32_t>(field, 0, 0u);
    h2::wr<uint8_t>(t, 0x1A6, 0);
    h2::wr<uint32_t>(t, 0x19E, 0x3FC00000u);
    h2::wr<uint32_t>(t, 0x1A2, 0x3F800000u);
    h2::wr<uint32_t>(t, 0x82, 0u);
    h2::wr<uint8_t>(t, 0x1AE, 0);
    return field;
}

} // namespace h2::impl
