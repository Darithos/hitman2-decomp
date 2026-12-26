// ZCar_ClassInfo_init -- 0x0058FA20 -- registers the runtime class info (ZCar) by calling the ClassInfo constructor 0x0042CE60 on the static object 0x006B65EC.
//
//   uint32_t __cdecl ZCar_ClassInfo_init(void);    // no arguments, plain RET; ECX/EDX at entry are ignored (the original overwrites ECX)
//
// EAX = whatever 0x0042CE60 (__thiscall, RET 28 = 7 stack dwords) returns: it is the last thing the original does before RET (the function is NOT void).
// 0x0042CE60 ends with `mov eax,ecx` (EAX = its `this`) in the other ClassInfo_init functions, so EAX is 0x006B65EC in the real game; the lab scripts a random
// value to prove the pass-through.
//
// callThis(0x0042CE60, 0x006B65EC, a1..a7) with, in C argument order (the original pushes them in reverse):
//   a1=0x006962AC (class name string)  a2=0x103F  a3=0x006962B4 ("ZVehicle")  a4=0x00100BBF  a5=0  a6=0  a7=0x00591B80 (the create function ZCar_create)
// Nothing else is written or read. Verified in the function lab (tests/lab/ZCar_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZCar_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0042CE60, reinterpret_cast<void*>(0x006B65EC),
                                  0x006962ACu, 0x103Fu, 0x006962B4u, 0x00100BBFu, 0u, 0u, 0x00591B80u);
}

} // namespace h2::impl
