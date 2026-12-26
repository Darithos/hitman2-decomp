// ZActor vtable slot 387 -- 0x0046AC30 -- ask the helper at g_pSysInterface+0x189C to resolve this->0x53B and the first argument, then forward the result to 0x00471E40.
//
//   uint32_t __thiscall ZActor_vf387(ZActor* this, uint32_t arg1, uint32_t arg2);   // RET 8; EAX = 0 on the early exits, else the result of 0x00471E40
//
// helper = [[0x006A8C64] + 0x189C];                                   // g_pSysInterface (global POINTER, unchecked); the helper may be null
// a = this->0x53B (unaligned dword);
// if (!helper || !a) return 0;                                        // `xor eax,eax`
// r = helper.vf24(a, arg1);                                           // call [vtable+0x60], 2 stack args (RET 8), entered with EAX = a; arg1 is NOT tested here
// if (!r) return 0;
// return 0x00471E40(this /*ECX*/, r, arg2, this->0x53F);              // __thiscall, 3 stack args (RET 12); this->0x53F is read AFTER the virtual call
// Callee-EAX: 0x00471E40 ends in `mov eax,[esi+0x130]` / `xor eax,eax` (full EAX on both exits), so a plain call returns it. The virtual result r is used as a value (argument), the callee
// is an unknown class: the call goes through a naked preload thunk that reproduces EAX = a.
// Global read: 0x006A8C64 (pointer, used unchecked). Verified in the function lab (tests/lab/ZActor_vf387.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push a2 ; push a1 ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method with TWO stack arguments (RET 8) that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZActor_vf387_CallEax2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    __asm {
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        mov  edx, [esp + 12]
        mov  ecx, [esp + 16]
        mov  eax, [esp + 20]
        call edx
        ret  20
    }
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
uintptr_t slotFn(const void* obj, unsigned slot) {
    return static_cast<uintptr_t>(h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::rd<uint32_t>(obj, 0))), slot * 4));
}
} // namespace

uint32_t __fastcall ZActor_vf387(void* self, void* /*edx*/, uint32_t arg1, uint32_t arg2) {
    void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x189C);
    if (!helper) return 0u;
    const uint32_t a = h2::rd<uint32_t>(self, 0x53B);
    if (a == 0) return 0u;
    const uint32_t r = ZActor_vf387_CallEax2(slotFn(helper, 24), ptrBits(helper), a, a, arg1);
    if (r == 0) return 0u;
    const uint32_t f = h2::rd<uint32_t>(self, 0x53F);
    return h2::callThis<uint32_t>(0x00471E40, self, r, arg2, f);
}

} // namespace h2::impl
