// FUN_00593950 -- 0x00593950 -- undercarriagecar.cpp: the Load counterpart of CUnderCarriageCar::Save (0x00593760): read the car's state and its sub-objects from
// the save stream, field for field in the same order.
//
//   uint32_t __thiscall FUN_00593950(void* this, void* save);       // RET 4
//   EAX: the last call's EAX with AL = 1 (`mov al,1` after the last 0x00596970 call; that callee writes EAX itself on every path (`mov eax,[esp+0xc]` and its
//        own later calls), so bits 8..31 are its result: no preload needed).
//
//   ZSaveGame read operators (all __thiscall on `save`, one pointer argument, RET 4): 0x0042BEA0 = >> vector3*, 0x0042BEE0 = >> matrix*, 0x0042BDE0 = >> dword*,
//   0x0042C0E0 = >> ZGEOM**;
//   save >> this (vec), >> this+0xC (matrix), >> this+0x30 .. this+0x48 (7 dwords), >> this+0x4C (vec), >> this+0x58 (vec), >> this+0x64 .. this+0x80 (8 dwords),
//   >> (ZGEOM**)(this+0x84), >> this+0x88 .. this+0xA8 (9 dwords);
//   4 x 0x00597D70 (ECX = this+0xAC + i*0x133), 4 x the same at this+0x578 + i*0x133, 4 x 0x00596C50 (this+0xA44 + i*0x5D), 4 x 0x00596970 (this+0xBB8 + i*0x35):
//   the Load methods of the sub-objects, all __thiscall (save), RET 4.
// pad 00593ADE(2 bytes, executed: `mov edi,edi`), 00593AFC(4 bytes, executed: `lea esp,[esp]`), 00593B19(7 bytes, executed: `lea esp,[esp]`): not reproduced.
// Verified in the function lab (tests/lab/FUN_00593950.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00593950(void* self, void* /*edx*/, void* save) {
    uint8_t* const t = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x0042BEA0, save, t);
    h2::callThis<uint32_t>(0x0042BEE0, save, t + 0xC);
    for (uint32_t off = 0x30; off <= 0x48; off += 4) h2::callThis<uint32_t>(0x0042BDE0, save, t + off);
    h2::callThis<uint32_t>(0x0042BEA0, save, t + 0x4C);
    h2::callThis<uint32_t>(0x0042BEA0, save, t + 0x58);
    for (uint32_t off = 0x64; off <= 0x80; off += 4) h2::callThis<uint32_t>(0x0042BDE0, save, t + off);
    h2::callThis<uint32_t>(0x0042C0E0, save, t + 0x84);
    for (uint32_t off = 0x88; off <= 0xA8; off += 4) h2::callThis<uint32_t>(0x0042BDE0, save, t + off);
    for (int i = 0; i < 4; ++i) h2::callThis<uint32_t>(0x00597D70, t + 0xAC + i * 0x133, save);
    for (int i = 0; i < 4; ++i) h2::callThis<uint32_t>(0x00597D70, t + 0x578 + i * 0x133, save);
    for (int i = 0; i < 4; ++i) h2::callThis<uint32_t>(0x00596C50, t + 0xA44 + i * 0x5D, save);
    uint32_t r = 0;
    for (int i = 0; i < 4; ++i) r = h2::callThis<uint32_t>(0x00596970, t + 0xBB8 + i * 0x35, save);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
