// CClothBundle_Save -- 0x004CBC80 -- CClothBundle::Save(ZSaveGame*) (slot 2 of the vtable 0x00652BE8 that the constructor 0x004CC6FD stores into [this]; the vtable dword at 0x00652BF0 holds it):
// clear flag bit 6 of the object, then write the "hitman as" id and the string pointer-or-null at +0x7C into the save stream; returns true.
//
//   uint32_t __thiscall CClothBundle_Save(void* this, void* saveGame);     // RET 4; EAX = (r & 0xFFFFFF00) | 1, r = the result of the last call (`mov al,1` writes only AL)
//
//   [this+8] &= 0xFFFFFFBF;                       // read first ([this+8], [this+0x74]), written BEFORE the first call
//   0x0042BDC0(saveGame, [this+0x74]);            // __thiscall on the stream (ECX = saveGame), one stack argument, RET 4 (writes 4 bytes through the stream's vtable; returns the stream)
//   r = 0x0042BF00(saveGame, [this+0x7C]);        // __thiscall, one argument (RET 4): writes the NUL-terminated string (or a 0 length for null); [this+0x7C] is READ AFTER the first call
//   return (r & 0xFFFFFF00) | 1;
//
// Callee-EAX (R1): 0x0042BF00 writes all of EAX on every path (`mov eax,esi` before each `ret 4`: it returns the stream), so a plain call is enough; the result of 0x0042BDC0 is dead.
// PS2 twin CClothBundle::Save reads +0x78 / +0x80 (PS2 layout is 4 larger), same shape. Convention from the asm (`mov esi,ecx`, `[esp+0xc]` = the argument after two pushes, `ret 4`).
// Verified in the function lab (tests/lab/CClothBundle_Save.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CClothBundle_Save(void* self, void* /*edx*/, void* saveGame) {
    const uint32_t flags = h2::rd<uint32_t>(self, 0x8);
    const uint32_t id = h2::rd<uint32_t>(self, 0x74);
    h2::wr<uint32_t>(self, 0x8, flags & 0xFFFFFFBFu);
    h2::callThis<uint32_t>(0x0042BDC0, saveGame, id);
    const uint32_t r = h2::callThis<uint32_t>(0x0042BF00, saveGame, h2::rd<uint32_t>(self, 0x7C));
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
