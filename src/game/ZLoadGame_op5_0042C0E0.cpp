// ZLoadGame::operator>>(GEOMREF&) -- 0x0042C0E0 -- read a 4-byte geometry reference from the stream, convert it to a geometry pointer and store that in the destination.
//
//   ZLoadGame* __thiscall ZLoadGame_op5_0042C0E0(ZLoadGame* this, uint32_t* dst);   // RET 4, returns this
//
// ref = 0; this >> ref  (0x0042BDE0, __thiscall, 1 stack arg = &ref, the callee writes the dword);
// helper = [[0x006A8C64] + 0x98];                              // g_pSysInterface (global POINTER, used unchecked), read AFTER the first call
// *dst = 0x00424330(helper /*ECX*/, ref);                      // GeomRefToPtr, __thiscall, 1 stack arg
// return this;                                                 // EAX = ESI = this on the only path
// Locals: the original reserves ONE dword (push ecx) for ref.
// Callee-EAX: 0x0042BDE0 ends in `mov eax,esi` (its result is ignored here anyway); 0x00424330 is `mov ecx,[ecx+4]; jmp 0x00428470`, which writes the full EAX on both paths
// (the result is only stored, never returned).
// Global read: 0x006A8C64 (pointer). Verified in the function lab (tests/lab/ZLoadGame_op5_0042C0E0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall ZLoadGame_op5_0042C0E0(void* self, void* /*edx*/, void* dst) {
    uint32_t ref[1] = {0};                                       // the original's `push ecx` slot
    h2::callThis<void*>(0x0042BDE0, self, static_cast<uint32_t*>(ref));
    const uint32_t refValue = ref[0];
    const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t ptr = h2::callThis<uint32_t>(0x00424330, helper, refValue);
    h2::wr<uint32_t>(dst, 0, ptr);
    return self;
}

} // namespace h2::impl
