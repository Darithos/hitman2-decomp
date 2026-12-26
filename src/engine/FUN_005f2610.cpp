// FUN_005f2610 -- 0x005F2610 -- sound.cpp: shut the sound device down through five function pointers the sound code filled at run time (.bss), then unload the library.
//
//   uint32_t __cdecl FUN_005f2610(void);                 // plain RET (through the tail target), no stack argument, ECX not read
//
//   ctx = (*[0x006CD234])() ;                            // the shape of an OpenAL shutdown (current context -> its device -> unset -> destroy -> close);
//   dev = (*[0x006CD244])(ctx) ;                         // the pointers are filled at run time (pristine value 0), so the names are a reading only
//   (*[0x006CD1E4])(0) ;
//   (*[0x006CD1DC])(ctx) ;
//   (*[0x006CD1F0])(dev) ;
//   jmp 0x005F1CE0                                       // tail jump: FreeLibrary the module handle 0x006CD26C and clear it
//
// The five targets are __cdecl: the original pushes 4 dwords over the five calls and removes all of them with ONE `add esp,0x10` before `pop edi ; pop esi`, so no
// target pops its argument (the frame evidence; the targets are unknown at compile time). Each pointer is read at its call, as in the original.
// EAX AT THE RET: the tail target 0x005F1CE0's EAX (it always writes EAX first: `mov eax,[0x006CD26C]`).
// tail jmp 0x005F1CE0 as call: target takes no stack args (RET).
// No Ghidra function of its own (main 4bdd4651 resized it to its real 51 bytes); the authoritative listing is the capstone .asm.
// Verified in the function lab (tests/lab/FUN_005f2610.cpp; the five .bss pointers are declared globals pointed at logging mocks). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __cdecl FUN_005f2610() {
    typedef uint32_t(__cdecl * Fn0)();
    typedef uint32_t(__cdecl * Fn1)(uint32_t);
    const uint32_t ctx = reinterpret_cast<Fn0>(static_cast<uintptr_t>(h2::g<uint32_t>(0x006CD234)))();
    const uint32_t dev = reinterpret_cast<Fn1>(static_cast<uintptr_t>(h2::g<uint32_t>(0x006CD244)))(ctx);
    reinterpret_cast<Fn1>(static_cast<uintptr_t>(h2::g<uint32_t>(0x006CD1E4)))(0u);
    reinterpret_cast<Fn1>(static_cast<uintptr_t>(h2::g<uint32_t>(0x006CD1DC)))(ctx);
    reinterpret_cast<Fn1>(static_cast<uintptr_t>(h2::g<uint32_t>(0x006CD1F0)))(dev);
    return h2::callCdecl<uint32_t>(0x005F1CE0);
}

} // namespace h2::impl
