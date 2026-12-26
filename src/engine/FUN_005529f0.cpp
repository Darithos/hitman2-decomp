// FUN_005529f0 -- 0x005529F0 -- C++ static-initializer body: construct the global object at 0x006B09E8 by tail-jumping into its constructor 0x005528E0
// (census r1225 row; reached only by the tail jump of the __xc wrapper xcinit_005529E0 (`jmp 0x005529F0`), which the CRT's _initterm calls indirectly with
// nothing pushed).
//
//   uint32_t __cdecl FUN_005529f0(void);              // plain RET (the target's), no stack argument; ECX / EDX NOT read; EAX = the constructor's EAX
//
//   mov ecx,0x6b09e8 ; jmp 0x005528E0
//
// Tail jmp 0x005528E0 as call: the target takes no stack arguments (plain RET, reads only ECX: `push esi ; mov esi,ecx ; call 0x005529D0 ; mov eax,esi ;
// pop esi ; ret`, read from the exe bytes), so call + return gives the caller the same stack, and the target's EAX (= ECX, written on its only path) is returned.
// The global 0x006B09E8 is only passed as an address (the constructor's `this`).
// Verified in the function lab (tests/lab/FUN_005529f0.cpp; the target is mocked at the jmp site 0x005529F5). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005529f0(void* /*ecx*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x005528E0, h2::gaddr(0x006B09E8));
}

} // namespace h2::impl
