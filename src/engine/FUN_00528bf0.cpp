// FUN_00528bf0 -- 0x00528BF0 -- Load method of the control helper classes (vtable slots 0x00659638 / 0x00659658 / 0x00659678 / 0x006596A4, data-only callers): read a geometry reference from the
// load stream and convert it back to a pointer for [this+4], then read the dword [this+0x14].
//
//   uint32_t __thiscall FUN_00528bf0(void* this, void* stream);     // RET 4; EAX = (r & 0xFFFFFF00) | 1, r = the result of the last stream call (`mov al,1` replaces only AL)
//
//   int ref;                                                   // the original reads INTO ITS OWN STACK ARGUMENT SLOT (`lea eax,[esp+0xc]`: the slot of `stream`, 4 bytes)
//   stream >> ref;                                             // 0x0042BDE0 (ZLoadGame::operator>>(int*)): __thiscall, one stack argument (the pointer), RET 4; returns the stream in EAX
//   engine = [g_pSysInterface(0x006A8C64)] + 0x98;
//   this->[4] = engine->GeomRefToPtr(ref);                     // 0x00424330: __thiscall, one stack argument, RET 4 (tail jump into 0x00428470, RET 4); the slot is re-read after the stream call
//   stream >> this->[0x14];                                    // second 0x0042BDE0 call, pointer = this+0x14
//   return (r & 0xFFFFFF00) | 1;
//
// The original `stream` argument is read once into EDI before the first call (the stack slot is then overwritten by the loaded int); a local `ref` is the same: the slot is dead after RET 4.
// Callee-EAX: 0x0042BDE0 ends `mov eax,esi`; 0x00424330 -> 0x00428470 / 0x00428400 write all of EAX on every path and its result is stored to memory.
// Verified in the function lab (tests/lab/FUN_00528bf0.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_00528bf0(void* self, void* /*edx*/, void* stream) {
    uint32_t ref = 0;
    h2::callThis<uint32_t>(0x0042BDE0, stream, &ref);
    void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t ptr = h2::callThis<uint32_t>(0x00424330, engine, ref);
    h2::wr<uint32_t>(self, 4, ptr);
    uint8_t* const member = static_cast<uint8_t*>(self) + 0x14;
    const uint32_t r = h2::callThis<uint32_t>(0x0042BDE0, stream, member);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
