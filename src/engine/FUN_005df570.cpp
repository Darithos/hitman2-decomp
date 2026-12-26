// FUN_005df570 -- 0x005DF570 -- getter of the global 0x006C6EA4 (hostinterface.cpp: the "current host interface" pointer set to 0 by the ScriptHostInterface_t destructor body 0x005DF550).
//
//   uint32_t __cdecl FUN_005df570(void);     // plain RET, no stack argument, ECX/EDX not read; EAX = [0x006C6EA4] (all of EAX)
//
//   return [0x006C6EA4] ;
//
// ~25 direct callers (loadDependencies, patchPrecompiledBinary, fromDisk, ...), all `call` with no argument. Global read: 0x006C6EA4 (declared in the lab test).
// Verified in the function lab (tests/lab/FUN_005df570.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __cdecl FUN_005df570() {
    return h2::g<uint32_t>(0x006C6EA4);
}

} // namespace h2::impl
