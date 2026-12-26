// ZHM2CameraClass vtable slot 5 -- 0x004ED440 -- save the camera: the base class saves itself to the stream, then this class appends two values (this->0x19A converted by
// 0x00424310, and this->0x196).
//
//   uint32_t __thiscall ZHM2CameraClass_vf005(ZHM2CameraClass* this, void* stream);          // RET 4; EAX: see below
//
// if (!(AL = 0x00435730(this /*ECX*/, stream))) return <EAX of 0x00435730>;       // __thiscall, 1 stack arg (RET 4); only AL is tested
// v = 0x00424310(sys->0x98 /*ECX*/, this->0x19A);                                 // __thiscall, 1 stack arg; a full-EAX writer (0x4283e0 -> 0x428370)
// 0x0042BDC0(stream /*ECX*/, v);                                                  // __thiscall, 1 stack arg (RET 4): writes a dword; returns ECX (mov eax,esi)
// r = 0x0042BDC0(stream /*ECX*/, this->0x196);
// return (r & 0xFFFFFF00) | 1;                                                    // `mov al,1`: the upper 24 bits are the result of the last 0x0042BDC0 call
//
// EAX AT THE RET: the success path ends in `mov al,1` after the last call to 0x0042BDC0, so EAX = (that call's EAX & ~0xFF) | 1 (the real callee returns its ECX = the stream pointer: `mov eax,esi`
// on its only path, a full-EAX writer). The early path returns 0x00435730's EAX as it is. 0x00435730 never returns the caller's EAX: both of its exits sit behind its first call (0x0043BBF0, whose
// first instruction writes EAX), so a plain call keeps its value (its real fail path is dead: 0x0043BBF0 always returns AL = 1, but the branch is kept and tested with a mock).
// Global read: 0x006A8C64 (pointer, read once).
// Verified in the function lab (tests/lab/ZHM2CameraClass_vf005.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZHM2CameraClass_vf005(void* self, void* /*edx*/, void* stream) {
    const uint32_t ok = h2::callThis<uint32_t>(0x00435730, self, stream);
    if ((ok & 0xFFu) == 0) return ok;
    const uint32_t ref = h2::rd<uint32_t>(self, 0x19A);
    const void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t v = h2::callThis<uint32_t>(0x00424310, eng, ref);
    h2::callThis<uint32_t>(0x0042BDC0, stream, v);
    const uint32_t w = h2::rd<uint32_t>(self, 0x196);
    const uint32_t r = h2::callThis<uint32_t>(0x0042BDC0, stream, w);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
