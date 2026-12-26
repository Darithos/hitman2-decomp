// FUN_0041bab0 -- 0x0041BAB0 -- C++ static-initializer body: construct the global object at 0x006A8370 by tail-jumping into its constructor 0x004243A0
// (census r1225 row; reached only by the tail jump of the __xc wrapper xcinit_0041BAA0 (`jmp 0x0041BAB0`), which the CRT's _initterm calls indirectly with
// nothing pushed).
//
//   uint32_t __cdecl FUN_0041bab0(void);              // plain RET (the target's), no stack argument; ECX / EDX NOT read; EAX = the constructor's EAX
//
//   mov ecx,0x6a8370 ; jmp 0x004243A0
//
// Tail jmp 0x004243A0 as call: the target takes no stack arguments (plain RET, reads only ECX: `mov eax,ecx ; mov [eax],0x63f570 ; mov [eax+0xcc],0 ; ret`,
// read from the exe bytes), so call + return gives the caller the same stack, and the target's EAX (= ECX = 0x006A8370, written on its only path) is returned.
// The global 0x006A8370 is only passed as an address (the constructor's `this`).
// Verified in the function lab (tests/lab/FUN_0041bab0.cpp; the target is mocked at the jmp site 0x0041BAB5). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0041bab0(void* /*ecx*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x004243A0, h2::gaddr(0x006A8370));
}

} // namespace h2::impl
