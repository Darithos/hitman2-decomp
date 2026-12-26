// FUN_005968e0 -- 0x005968E0 -- vehicle.cpp: save a small vehicle sub-record (floats, a geometry reference, flags) to a save stream (counterpart of FUN_00596970, which loads it).
//
//   uint32_t __thiscall FUN_005968e0(void* this, void* stream);   // RET 4; EAX = (r & 0xFFFFFF00) | 1, r = the result of the last stream call 0x0042BDC0 (`mov al,1` writes only AL)
//
//   RF(p) = 0x0042BE80(stream, p)    ZSaveGame::operator<<(float*): __thiscall, 1 stack argument (a POINTER, 12 bytes behind it), RET 4
//   RI(v) = 0x0042BDC0(stream, v)    ZSaveGame::operator<<(int):    __thiscall, 1 stack argument (the VALUE), RET 4
//   RF(this+4);
//   stream->vf4(this+0x10, 4);                 // call [vtable+0x10], slot 4 (raw write: pointer, byte count), 2 stack args (RET 8), result ignored; the vtable is read at the call
//   RI([this+0x14]);
//   v = [this+0x18];  e = [[g_pSysInterface]+0x98];  RI( 0x00424300(e, v) );     // GeomPtrToRef: __thiscall on the engine object, 1 stack arg, RET 4 (tail jump to 0x00428370)
//   RF(this+0x1C);
//   0x0042BE00(stream, (uint8)[this+0x28]);    // ZSaveGame::operator<<(bool): 1 stack argument (the zero-extended byte), RET 4
//   RI([this+0x29]); RI([this+0x2D]); r = RI([this+0x31]);
//   return (r & 0xFFFFFF00) | 1;
//
// Callee-EAX: 0x0042BDC0 / 0x0042BE00 / 0x0042BE80 write EAX = ECX on their only path; 0x00428370 (behind 0x00424300) writes EAX on all of its three returns; the last call's result is
// returned, so plain calls are right. Slot 4: the stream's vtable (ZSaveGame, same call shape as CCheckVisible_Save: 2 stack args); slot read from the call displacement 0x10 / 4.
// Global: g_pSysInterface (0x006A8C64) read once, after [this+0x18]. Verified in the function lab (tests/lab/FUN_005968e0.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_005968e0(void* self, void* /*edx*/, void* stream) {
    const uint32_t base = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    h2::callThis<uint32_t>(0x0042BE80, stream, base + 4u);
    h2::vcall<uint32_t>(stream, 4, base + 0x10u, 4u);                  // slot 4 of the stream's vtable (call [edx+0x10]), (pointer, 4 bytes)
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x14));
    const uint32_t v = h2::rd<uint32_t>(self, 0x18);
    void* engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t ref = h2::callThis<uint32_t>(0x00424300, engine, v);
    h2::callThis<uint32_t>(0x0042BDC0, stream, ref);
    h2::callThis<uint32_t>(0x0042BE80, stream, base + 0x1Cu);
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x28)));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x29));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x2D));
    const uint32_t r = h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x31));
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
