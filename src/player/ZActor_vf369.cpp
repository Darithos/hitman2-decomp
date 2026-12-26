// ZActor vtable slot 369 -- 0x00469FC0 -- fetch a 48-byte frame via vf368, run vf357(b) and vf355(&frame, a), then call 0x005C4090 on the frame's third dword group with b.
//
//   uint32_t __thiscall ZActor_vf369(ZActor* this, uint32_t a, uint32_t b);     // RET 8; EAX = the result of 0x005C4090 (the last call)
//
// uint32_t frame[12];                                   // the original's local area is exactly 0x30 bytes: the callees may write all of it (R2)
// this.vf368(&frame);                                   // writes a vector (12 bytes) at frame[0..2] in the real game
// this.vf357(b);
// this.vf355(&frame, a);
// return 0x005C4090(ECX = &frame[3], EDX = b, 0);       // custom register convention (ECX, EDX) + one stack argument (RET 4) = __fastcall(void*, uint32_t, uint32_t)
// Pointers to the local frame are passed to game code, so the lab mocks write the whole frame and log its contents by value.
// Verified in the function lab (tests/lab/ZActor_vf369.cpp), direct call 0x005C4090 mocked. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZActor_vf369(void* self, void* /*edx*/, uint32_t a, uint32_t b) {
    uint32_t frame[12];                                   // 0x30 bytes, as in the original
    h2::vcall<void>(self, 368, &frame[0]);
    h2::vcall<void>(self, 357, b);
    h2::vcall<void>(self, 355, &frame[0], a);
    return reinterpret_cast<uint32_t(__fastcall*)(void*, uint32_t, uint32_t)>(h2::resolveCall(0x005C4090))(&frame[3], b, 0u);
}

} // namespace h2::impl
