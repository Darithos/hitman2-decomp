// FUN_005f1ce0 -- 0x005F1CE0 -- sound.cpp: unload the sound library: FreeLibrary the module handle kept in the global 0x006CD26C (when set) and clear the global.
//
//   uint32_t __cdecl FUN_005f1ce0(void);                 // plain RET, no stack argument, ECX not read (a free function; its only known entry is the tail jmp of 0x005F2610)
//
//   h = [0x006CD26C] ; if (h) h = FreeLibrary(h) ;       // call [0x0063B0D8] = IAT slot of KERNEL32!FreeLibrary (__stdcall, 1 argument)
//   [0x006CD26C] = 0 ; return h ;
// EAX AT THE RET: the handle read from the global (0 when it is 0) or FreeLibrary's full EAX (a BOOL: an API, writes all of EAX).
// No Ghidra function (main 4bdd4651: the tail target of 0x005F2610); the authoritative listing is the capstone .asm.
// Verified in the function lab (tests/lab/FUN_005f1ce0.cpp; the IAT slot is patched with a logging __stdcall mock and restored: FreeLibrary never runs). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __cdecl FUN_005f1ce0() {
    typedef uint32_t(__stdcall * FreeLibraryFn)(uint32_t);
    uint32_t h = h2::g<uint32_t>(0x006CD26C);
    if (h != 0) {
        h = reinterpret_cast<FreeLibraryFn>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B0D8)))(h);
    }
    h2::gset<uint32_t>(0x006CD26C, 0u);
    return h;
}

} // namespace h2::impl
