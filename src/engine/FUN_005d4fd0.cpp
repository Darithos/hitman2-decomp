// FUN_005d4fd0 -- 0x005D4FD0 -- operator new / allocate(size): ask the global allocator object (0x006A8C58) through its vtable slot 1, or fall back to malloc.
//
//   uint32_t __cdecl FUN_005d4fd0(uint32_t size);                     // plain RET, one stack argument popped by the caller (`push size ; call ; add esp,4`, e.g. 0x005D79D3, 0x005D7403)
//
//   p     = [0x006643CC]                  ; .rdata constant = 0x006A8C58 (the address of the allocator pointer global), read once
//   alloc = [p]
//   if (alloc) return alloc->vf1(size);                       // `mov edx,[ecx]; push eax; call [edx+4]; ret`: ECX = alloc, EAX = size at the call; the callee pops its one argument
//   return malloc(size & 0x1FFFFFFF);                         // `and ecx,0x1FFFFFFF ; mov [esp+4],ecx ; jmp 0x005A0D7B` (_malloc, cdecl: a tail jump)
//
// Callee-EAX (R1, stricter wave rule): the vf1 receiver is a loaded pointer (any class), so its target may return without writing EAX; EAX at the call is the size argument
// (`mov eax,[esp+4]`), so the call goes through a naked preload thunk (ECX = alloc, EAX = size, EDX = vtable pointer). The lab mocks slot 1 with a naked pass-through that sometimes
// returns its entry EAX. _malloc ends in `pop ecx; pop ecx; ret` after its inner call: its EAX is the inner call's result (a full EAX); returned as is.
// LIMIT: on the malloc path the original overwrites its own argument slot ([esp+4] = masked size) before the tail jump; a reimplementation cannot touch the caller's pushed argument
// (the compiled callers do not reuse it after the call). The lab compares EAX, the call log and the allocator global; _malloc itself is mocked.
// Verified in the function lab (tests/lab/FUN_005d4fd0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// mov ecx,alloc ; mov eax,size ; mov edx,[ecx] ; push eax ; call [edx+4]   (the callee pops the argument)
__declspec(naked) uint32_t __stdcall F5D4FD0_Call(void* /*alloc*/, uint32_t /*size*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push eax
        call dword ptr [edx + 4]
        ret  8
    }
}
} // namespace

uint32_t __cdecl FUN_005d4fd0(uint32_t size) {
    const uint32_t p = h2::g<uint32_t>(0x006643CC);          // .rdata: the address of the allocator pointer global
    void* alloc = h2::gp(p);
    if (alloc) return F5D4FD0_Call(alloc, size);
    return h2::callCdecl<uint32_t>(0x005A0D7B, size & 0x1FFFFFFFu);
}

} // namespace h2::impl
