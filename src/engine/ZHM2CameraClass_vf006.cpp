// ZHM2CameraClass vtable slot 6 -- 0x004ED490 -- load the camera: the base class loads itself from the stream, then this class reads two values (a converted reference stored at
// this->0x19A, and a raw dword stored at this->0x196).
//
//   uint32_t __thiscall ZHM2CameraClass_vf006(ZHM2CameraClass* this, void* stream);          // RET 4; EAX: see below
//
// if (!(AL = 0x00435940(this /*ECX*/, stream))) return <EAX of 0x00435940>;       // __thiscall, 1 stack arg (RET 4); only AL is tested
// uint32_t slot;                                                                  // the function's OWN stack argument slot ([esp+0xc]) is reused as the buffer (4 bytes)
// 0x0042BDE0(stream /*ECX*/, &slot);                                              // __thiscall, 1 stack arg (RET 4): reads a dword into *slot; result ignored
// 0x0042BDE0(stream /*ECX*/, &this->0x196);                                       // reads a dword straight into this+0x196
// r = 0x00424330(sys->0x98 /*ECX*/, slot);                                        // __thiscall, 1 stack arg; a full-EAX writer (0x00428470: mov eax,[esp+4] ... mov eax,[eax+0x54] / xor eax,eax)
// this->0x19A = r;  return (r & 0xFFFFFF00) | 1;                                  // `mov al,1`
//
// EAX AT THE RET: success path = (result of 0x00424330 & ~0xFF) | 1 (`mov al,1` after the store). The early path returns 0x00435940's EAX as it is; 0x00435940 never returns the caller's EAX
// (both its exits sit behind its first call 0x0043BC30, whose first reaches `mov eax,[esp+0xc]`; its real fail path is dead: 0x0043BC30 always returns AL = 1, but the branch is kept).
// Stack buffer: the original passes the address of its own 4-byte argument slot; `slot` is 4 bytes (the callee is asked for exactly 4: `push 4` inside 0x0042BDE0).
// Global read: 0x006A8C64 (pointer, read once, after the two reads).
// Verified in the function lab (tests/lab/ZHM2CameraClass_vf006.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZHM2CameraClass_vf006(void* self, void* /*edx*/, void* stream) {
    const uint32_t ok = h2::callThis<uint32_t>(0x00435940, self, stream);
    if ((ok & 0xFFu) == 0) return ok;
    uint32_t slot = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream));            // the argument slot still holds the stream pointer until the first read overwrites it
    h2::callThis<uint32_t>(0x0042BDE0, stream, &slot);
    h2::callThis<uint32_t>(0x0042BDE0, stream, static_cast<uint8_t*>(self) + 0x196);
    const uint32_t v = slot;
    const void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r = h2::callThis<uint32_t>(0x00424330, eng, v);
    h2::wr<uint32_t>(self, 0x19A, r);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
