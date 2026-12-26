// ZActor vtable slot 386 -- 0x0046ABD0 -- ask the helper at g_pSysInterface+0x189C to resolve this->0x53B and the argument, then forward the result through this.vf9() to 0x00441320.
//
//   uint32_t __thiscall ZActor_vf386(ZActor* this, uint32_t arg);      // RET 4; EAX = 0 on every early exit, else the result of 0x00441320
//
// helper = [[0x006A8C64] + 0x189C];                                   // g_pSysInterface (global POINTER, unchecked); the helper may be null
// a = this->0x53B (unaligned dword);
// if (!helper || !a || !arg) return 0;                                // `xor eax,eax`
// r = helper.vf24(a, arg);                                            // call [vtable+0x60], 2 stack args (RET 8), entered with EAX = a
// if (!r) return 0;
// owner = this->0x08;
// e = this.vf9();                                                     // call [vtable+0x24], NO stack args (plain RET): the original has already pushed (owner, owner+0x24, r, 0, 0, 0)
//                                                                     // for the next call; entered with EAX = the vtable pointer; the result is the ECX of that call
// return 0x00441320(e /*ECX*/, owner, owner + 0x24, r, 0, 0, 0);      // 6 stack args, RET 0x18 (its arguments are the six dwords pushed before vf9)
// Callee-EAX: 0x00441320 writes the full EAX on every path (`xor eax,eax` / tested-zero EAX / `mov eax,ebp`), so a plain call returns it. The two virtual results are USED as values
// (r as an argument, e as ECX) and the callees are unknown classes / ZActor's vf9 (0x0043EDE0, a ZGEOM method that may tail-jump): both calls go through naked preload thunks that
// reproduce the EAX the original had at the call (a, and the vtable pointer).
// Global read: 0x006A8C64 (pointer, used unchecked). Verified in the function lab (tests/lab/ZActor_vf386.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method without stack arguments that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZActor_vf386_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
// push a2 ; push a1 ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method with TWO stack arguments (RET 8) that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZActor_vf386_CallEax2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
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
const void* asPtr(uint32_t v) { return reinterpret_cast<const void*>(static_cast<uintptr_t>(v)); }
uintptr_t slotFn(uint32_t vtable, unsigned slot) { return static_cast<uintptr_t>(h2::rd<uint32_t>(asPtr(vtable), slot * 4)); }
} // namespace

uint32_t __fastcall ZActor_vf386(void* self, void* /*edx*/, uint32_t arg) {
    void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x189C);
    if (!helper) return 0u;
    const uint32_t a = h2::rd<uint32_t>(self, 0x53B);
    if (a == 0) return 0u;
    if (arg == 0) return 0u;
    const uint32_t r = ZActor_vf386_CallEax2(slotFn(h2::rd<uint32_t>(helper, 0), 24), ptrBits(helper), a, a, arg);
    if (r == 0) return 0u;
    const uint32_t owner = h2::rd<uint32_t>(self, 8);
    const uint32_t vt = h2::rd<uint32_t>(self, 0);                                    // mov eax,[esi]: EAX at the call
    const uint32_t e = ZActor_vf386_CallEax0(slotFn(vt, 9), ptrBits(self), vt);
    return h2::callThis<uint32_t>(0x00441320, asPtr(e), owner, owner + 0x24u, r, 0u, 0u, 0u);
}

} // namespace h2::impl
