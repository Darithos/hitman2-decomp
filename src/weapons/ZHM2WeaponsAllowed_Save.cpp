// ZHM2WeaponsAllowed_Save -- 0x004D6BA0 -- Save(stream) of ZHM2WeaponsAllowed (slot 2 of the vtable 0x00653580 that the ctor 0x004D6900 and the dtor body 0x004D6AB0 store into [this]; referenced only from the
// data word 0x00653588): clear bit 6 (0x40) of the flags dword [this+8], then hand the dword [this+0x72] to the stream object's 0x0042BFF0.
//
//   uint32_t __thiscall ZHM2WeaponsAllowed_Save(void* this, void* stream);   // RET 4; EAX = (0x0042BFF0's EAX & 0xFFFFFF00) | 1  (`mov al,1` after the call)
//
//   flags = [this+8]; v = [this+0x72]; [this+8] = flags & 0xFFFFFFBF;      // both loaded BEFORE the store, in this order
//   r = 0x0042BFF0(stream, v);                                             // __thiscall, ECX = stream (= the stack argument), one stack argument (RET 4); it ends `mov eax,esi`
//                                                                          // (EAX = its ECX = stream on every path: a full write, so no entry-EAX preload is needed)
//   return (r & 0xFFFFFF00) | 1;                                           // only AL is written: bits 8..31 are the callee's
//
// Convention from the asm: ECX = this is read, `RET 4`, EDX and EAX are written before they are read. No direct caller (data pointer only).
// Verified in the function lab (tests/lab/ZHM2WeaponsAllowed_Save.cpp), the callee mocked. Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZHM2WeaponsAllowed_Save(void* self, void* /*edx*/, void* stream) {
    const uint32_t flags = h2::rd<uint32_t>(self, 0x8);
    const uint32_t v = h2::rd<uint32_t>(self, 0x72);
    h2::wr<uint32_t>(self, 0x8, flags & 0xFFFFFFBFu);
    const uint32_t r = h2::callThis<uint32_t>(0x0042BFF0, stream, v);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
