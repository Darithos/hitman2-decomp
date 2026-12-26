// ZWINGROUP::vf082 -- 0x004B9040 -- call the (empty) hook 0x00425D50 on this, then hand a 36-byte identity-like record to virtual slot 28 (this->vtable + 0x70).
//
//   uint32_t __thiscall ZWINGROUP_vf082(ZWINGROUP* this);        // plain RET, no stack arguments
//
// 1. 0x00425D50 (ZGEOM::CheckAndMakeStaticContainer: `jmp 0x00404C80`, which is a bare `ret`) is called with ECX = this; it does nothing and its EAX is not used.
//    It is still called, as in the original (a mod could hook it).
// 2. A 9-dword local record (the original reserves exactly 0x24 bytes for it) is filled with { 0, 0, 1.0f, 0, 1.0f, 0, 1.0f, 0, 0 } (0x3F800000 = 1.0f).
// 3. EAX = the result of this->vf28(&record), read from the vtable AFTER step 1 (the original loads [ESI] after the call). That is the last thing before the RET, so the
//    function is NOT void. The real slot-28 target (for ZWINGROUP: 0x0043D170 -> 0x005BC4B0, RET 4) always writes EAX itself, so no caller-EAX leaks through.
// The whole 36-byte record is handed to game code (the callee may write all of it); the local is sized from the original's frame (R2).
// Verified in the function lab (tests/lab/ZWINGROUP_vf082.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWINGROUP_vf082(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x00425D50, self);
    uint32_t rec[9];
    rec[0] = 0;
    rec[1] = 0;
    rec[2] = 0x3F800000u;
    rec[3] = 0;
    rec[4] = 0x3F800000u;
    rec[5] = 0;
    rec[6] = 0x3F800000u;
    rec[7] = 0;
    rec[8] = 0;
    return h2::vcall<uint32_t>(self, 28, rec);
}

} // namespace h2::impl
