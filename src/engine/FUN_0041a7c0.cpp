// FUN_0041a7c0 -- 0x0041A7C0 -- pop the last pointer of the stack-like table at this+0x35 (count at this+0x45): destroy it with 0x005B93C0 and free it.
//
//   uint32_t __thiscall FUN_0041a7c0(void* this);   // plain RET, no stack arguments; EAX = the decremented count (empty slot) or the result of the free call
//
// n = this[0x45] - 1;  this[0x45] = n;  p = this[0x35 + n*4];
// if (p) { 0x005B93C0(p) [__thiscall, no stack args];  free(p) [0x004029D0, __cdecl, 1 arg, the caller pops]; }
// Fields sit at odd offsets (+0x35, +0x45 are not 4-aligned): h2::rd. The index is the 32-bit wrap-around value n (n = 0xFFFFFFFF for a count of 0 reads this+0x31).
// EAX AT THE RET: p == 0  -> n (`mov eax,edx` before the loads, no later write);  p != 0 -> the result of 0x004029D0. 0x004029D0 can return without writing EAX (see
// FUN_00416520); the original enters it with EAX = the result of 0x005B93C0 (full EAX), so the call goes through a naked thunk that preloads EAX (FreeEax).
// Verified in the function lab (tests/lab/FUN_0041a7c0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uintptr_t __cdecl FUN_0041a7c0_Resolve(uintptr_t a) { return h2::resolveCall(a); }
// __cdecl(p, eaxIn): mov eax,eaxIn ; push p ; call 0x004029D0 ; add esp,4 ; the callee's EAX is returned untouched.
__declspec(naked) uint32_t __cdecl FUN_0041a7c0_FreeEax(uint32_t /*p*/, uint32_t /*eaxIn*/) {
    __asm {
        push 0x004029D0
        call FUN_0041a7c0_Resolve
        add  esp, 4
        mov  edx, eax
        mov  eax, [esp + 8]
        push dword ptr [esp + 4]
        call edx
        add  esp, 4
        ret
    }
}
} // namespace

uint32_t __fastcall FUN_0041a7c0(void* self, void* /*edx*/) {
    const uint32_t n = h2::rd<uint32_t>(self, 0x45) - 1u;
    h2::wr<uint32_t>(self, 0x45, n);
    const uint32_t p = h2::rd<uint32_t>(self, 0x35 + static_cast<uintptr_t>(n) * 4u);
    if (p == 0) return n;
    const uint32_t r = h2::callThis<uint32_t>(0x005B93C0, reinterpret_cast<void*>(static_cast<uintptr_t>(p)));
    return FUN_0041a7c0_FreeEax(p, r);
}

} // namespace h2::impl
