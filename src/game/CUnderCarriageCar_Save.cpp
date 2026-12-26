// CUnderCarriageCar_Save -- 0x00593760 -- undercarriagecar.cpp: CUnderCarriageCar::Save(ZSaveGame*): write the car's state and its sub-objects to the save stream.
//
//   uint32_t __thiscall CUnderCarriageCar_Save(void* this, void* save);       // RET 4 (PS2: CUnderCarriageCar::Save(ZSaveGame*), returns true)
//   EAX: the last call's EAX with AL = 1 (`mov al,1` after the last 0x005968E0 call; that callee writes EAX itself on every path (its own last call / `mov eax,..`),
//        so bits 8..31 are its result: no preload needed).
//
//   ZSaveGame operators (all __thiscall on `save`, RET 4): 0x0042BE80 = << vector3*, 0x0042BEC0 = << matrix*, 0x0042BDC0 = << dword (float / int / TIMETYPE by value),
//   0x0042C0B0 = << ZGEOM* (by value);
//   save << this (vec), << this+0xC (matrix), << [0x30], [0x34], [0x38], [0x3C], [0x40], [0x44], [0x48], << this+0x4C (vec), << this+0x58 (vec),
//   << [0x64] .. [0x80] (8 dwords), << (ZGEOM*)[0x84], << [0x88] .. [0xA8] (9 dwords);
//   4 x CDamper::Save (0x00597CF0, ECX = this+0xAC + i*0x133), 4 x the same at this+0x578 + i*0x133, 4 x CSteeringWheel::Save (0x00596C10, this+0xA44 + i*0x5D),
//   4 x CWheel::Save (0x005968E0, this+0xBB8 + i*0x35): all __thiscall (save), RET 4.
// The [0x48] dword is pushed as `push ecx ; mov ecx,[edi+0x48] ; mov eax,esp ; mov [eax],ecx` (a TIMETYPE by value): the same one-dword argument.
// pad 0059390E(2 bytes, executed: `mov edi,edi`), 00593929(7 bytes, executed: `lea esp,[esp]`): not reproduced.
// Verified in the function lab (tests/lab/CUnderCarriageCar_Save.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CUnderCarriageCar_Save(void* self, void* /*edx*/, void* save) {
    uint8_t* const t = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x0042BE80, save, t);
    h2::callThis<uint32_t>(0x0042BEC0, save, t + 0xC);
    for (uint32_t off = 0x30; off <= 0x48; off += 4) h2::callThis<uint32_t>(0x0042BDC0, save, h2::rd<uint32_t>(self, off));
    h2::callThis<uint32_t>(0x0042BE80, save, t + 0x4C);
    h2::callThis<uint32_t>(0x0042BE80, save, t + 0x58);
    for (uint32_t off = 0x64; off <= 0x80; off += 4) h2::callThis<uint32_t>(0x0042BDC0, save, h2::rd<uint32_t>(self, off));
    h2::callThis<uint32_t>(0x0042C0B0, save, h2::rd<uint32_t>(self, 0x84));
    for (uint32_t off = 0x88; off <= 0xA8; off += 4) h2::callThis<uint32_t>(0x0042BDC0, save, h2::rd<uint32_t>(self, off));
    for (int i = 0; i < 4; ++i) h2::callThis<uint32_t>(0x00597CF0, t + 0xAC + i * 0x133, save);
    for (int i = 0; i < 4; ++i) h2::callThis<uint32_t>(0x00597CF0, t + 0x578 + i * 0x133, save);
    for (int i = 0; i < 4; ++i) h2::callThis<uint32_t>(0x00596C10, t + 0xA44 + i * 0x5D, save);
    uint32_t r = 0;
    for (int i = 0; i < 4; ++i) r = h2::callThis<uint32_t>(0x005968E0, t + 0xBB8 + i * 0x35, save);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
