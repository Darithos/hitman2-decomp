// ZWindElement_Save -- 0x004B13B0 -- (vtable slot at 0x0064E868, no direct caller) clear bit 6 of the flag dword at this+8, turn the geometry pointer at this+0x72 into a reference and write it to the save stream.
//
//   uint32_t __thiscall ZWindElement_Save(void* this, void* stream);   // RET 4; EAX = (r & 0xFFFFFF00) | 1, r = the result of the stream call (`mov al,1` writes only AL)
//
//   [this+8] &= ~0x40;
//   e   = [[0x006A8C64] + 0x98];                  // g_pSysInterface (global POINTER, read unchecked) -> the engine object (ZEngineDataBase)
//   ref = 0x00424310(e, [this+0x72]);             // GeomPtrToRef: __thiscall, ONE stack argument; the thunk is `mov ecx,[ecx+4] ; jmp 0x004283E0`, which ends in RET 4 on every path
//   r   = 0x0042BDC0(stream, ref);                // ZSaveGame::operator<<(int): __thiscall, ONE stack argument (RET 4), returns the stream (`mov eax,esi`)
//   return (r & 0xFFFFFF00) | 1;
//
// Callee EAX: 0x00424310 -> 0x004283E0 / 0x00428370 write all of EAX on every path (`xor eax,eax`, `mov eax,[eax+8]`, `mov eax,ebx`), so `push eax` carries a fully defined value; 0x0042BDC0
// writes EAX on its single path. The stream pointer is re-read from the stack after the first call (`mov ecx,[esp+4]`: the same argument). No direct caller (vtable slot only): the convention
// comes from the asm (`mov ecx,[esp+4]` = the first stack argument, `ret 4`).
// Verified in the function lab (tests/lab/ZWindElement_Save.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZWindElement_Save(void* self, void* /*edx*/, void* stream) {
    h2::wr<uint32_t>(self, 0x8, h2::rd<uint32_t>(self, 0x8) & 0xFFFFFFBFu);
    const uint32_t geom = h2::rd<uint32_t>(self, 0x72);
    const void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t ref = h2::callThis<uint32_t>(0x00424310, engine, geom);
    const uint32_t r = h2::callThis<uint32_t>(0x0042BDC0, stream, ref);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
