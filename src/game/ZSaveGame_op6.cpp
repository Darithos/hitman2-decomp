// ZSaveGame::operator<<(GEOMPTR) -- 0x0042C0B0 -- convert a geometry pointer to a reference with the helper object and write the 4-byte reference to the stream.
//
//   ZSaveGame* __thiscall ZSaveGame_op6(ZSaveGame* this, uint32_t geomPtr);   // RET 4, returns this
//
// helper = [[0x006A8C64] + 0x98];                              // g_pSysInterface (global POINTER, used unchecked)
// ref = 0x00424310(helper /*ECX*/, geomPtr);                   // GeomPtrToRef, __thiscall, 1 stack arg
// this << ref  (0x0042BDC0, __thiscall, 1 stack arg);          // its result is ignored
// return this;                                                 // EAX = ESI = this
// Callee-EAX: 0x00424310 is `mov ecx,[ecx+4]; jmp 0x004283E0`; 0x004283E0 / 0x00428370 write the full EAX on every path, and the result is only passed on as an argument.
// 0x0042BDC0 ends in `mov eax,esi` (result ignored).
// Global read: 0x006A8C64 (pointer). Verified in the function lab (tests/lab/ZSaveGame_op6.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall ZSaveGame_op6(void* self, void* /*edx*/, uint32_t geomPtr) {
    const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t ref = h2::callThis<uint32_t>(0x00424310, helper, geomPtr);
    h2::callThis<void*>(0x0042BDC0, self, ref);
    return self;
}

} // namespace h2::impl
