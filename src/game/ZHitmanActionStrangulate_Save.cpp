// ZHitmanActionStrangulate_Save -- 0x00524BB0 -- save handler of ZHitmanActionStrangulate (vtable slot, data xref 0x006592D0): write the constant 2 and the GEOM REFERENCE of the hitman this+0xC to the
// save stream.
//
//   uint32_t __thiscall ZHitmanActionStrangulate_Save(void* this, void* stream);   // RET 4; EAX = the result of the last 0x0042BDC0 call (`mov eax,esi` inside it: the stream), all of EAX
//
//   0x0042BDC0(stream, 2);                                          // ZSaveGame::operator<<(int): __thiscall (ECX = stream), one stack argument (RET 4); its result is dead
//   ref = 0x00424310(engine, this[+0xC]);                           // GeomPtrToRef: engine = [[0x006A8C64]+0x98], __thiscall, one stack argument; the thunk tail-jumps into 0x004283E0 (RET 4)
//   return 0x0042BDC0(stream, ref);                                 // the result stays in EAX
//
// Callee-EAX: 0x0042BDC0 ends in `mov eax,esi` (all of EAX); 0x00424310 -> 0x004283E0 -> 0x00428370 write EAX in full on every path (its result is only pushed, never returned).
// Global g_pSysInterface (0x006A8C64) is read once, as a pointer. No direct caller (vtable slot only): convention from the asm (`mov edi,[esp+0xc]`, `mov esi,ecx`, RET 4).
// Verified in the function lab (tests/lab/ZHitmanActionStrangulate_Save.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZHitmanActionStrangulate_Save(void* self, void* /*edx*/, void* stream) {
    h2::callThis<uint32_t>(0x0042BDC0, stream, 2u);
    const uint32_t geom = h2::rd<uint32_t>(self, 0x0C);
    void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t ref = h2::callThis<uint32_t>(0x00424310, engine, geom);
    return h2::callThis<uint32_t>(0x0042BDC0, stream, ref);
}

} // namespace h2::impl
