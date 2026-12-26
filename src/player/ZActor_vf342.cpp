// ZActor vtable slot 342 -- 0x00469A40 -- if the argument is non-zero, subtract the engine's field 0x40 from it.
//
//   uint32_t __thiscall ZActor_vf342(ZActor* this, uint32_t arg);     // RET 4; EAX = arg when arg == 0, else arg - [[0x006A8C64]+0x98]+0x40
//
// if (arg == 0) return arg;                                      // EAX = arg (the TEST; the global is not read)
// return arg - [[0x006A8C64]->0x98]->0x40;                       // g_pSysInterface (global POINTER, used unchecked)
//
// Globals read (only when arg != 0): 0x006A8C64 (pointer; the test gives it the engine fixture of tests/lab/sysif.h). No calls.
// Verified in the function lab (tests/lab/ZActor_vf342.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZActor_vf342(void* /*self*/, void* /*edx*/, uint32_t arg) {
    if (arg == 0) return arg;
    const void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    return arg - h2::rd<uint32_t>(engine, 0x40);
}

} // namespace h2::impl
