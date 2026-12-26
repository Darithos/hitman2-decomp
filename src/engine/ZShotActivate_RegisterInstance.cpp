// ZShotActivate::RegisterInstance -- 0x004B7900 -- vtable slot 6 (vtable 0x0064EDD8): if the argument is null, clear the two global registration dwords.
//
//   uint32_t __stdcall ZShotActivate_RegisterInstance(void* instance);   // RET 4; ECX is never read (the `__fastcall(ecx, edx, arg)` form keeps the stack layout); EAX = 0 (`xor eax,eax`, all of EAX)
//
//   if (instance == 0) { [0x006A834C] = 0 ; [0x006A8348] = 0 ; }       // stores in this order, both dwords
//   return 0 ;
// Globals written: 0x006A834C, 0x006A8348 (declared in the lab test with Scene::global). Verified in tests/lab/ZShotActivate_RegisterInstance.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall ZShotActivate_RegisterInstance(void* /*ecx*/, void* /*edx*/, uint32_t instance) {
    if (instance == 0u) {
        h2::gset<uint32_t>(0x006A834C, 0u);
        h2::gset<uint32_t>(0x006A8348, 0u);
    }
    return 0u;
}

} // namespace h2::impl
