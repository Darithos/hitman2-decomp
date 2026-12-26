// ZItemSpawn_TimeUpdate -- 0x0049D870 -- per-frame time update (vtable slot at 0x0064CEB0; it never reads `this`): when the system interface holds an object at +0x170C, ask it for a value
// (virtual slot 33 with 0) and convert that value with the engine object via GeomRefToPtr 0x00424330.
//
//   uint32_t __thiscall ZItemSpawn_TimeUpdate(void* this);        // plain RET, no stack argument; `this` and EDX are never read; EAX see below
//
//   sys = [0x006A8C64];                                  // g_pSysInterface (pointer global, read unchecked)
//   o = [sys + 0x170C];
//   if (o == 0) return sys;                              // EAX = the pointer loaded from the global
//   v = o->vf33(0);                                      // [edx+0x84]: push 0 ; ECX = o ; RET 4 (any class: loaded pointer)
//   return 0x00424330([[0x006A8C64] + 0x98] /*ECX*/, v); // the global is RE-READ after the call; GeomRefToPtr: __thiscall, 1 stack argument (jmp 0x00428470, RET 4, writes all of EAX)
//
// EAX AT THE VIRTUAL CALL (callee-EAX rule): vf33's result is the argument of the next call and the receiver is a loaded pointer (any class), so a slot target that returns without writing EAX
// hands back the EAX it was called with = the g_pSysInterface pointer (`mov eax,[0x6A8C64]` is the last write to EAX before `call [edx+0x84]`). The call goes through a naked thunk that enters it
// with ECX = o, EAX = sys and the argument 0. The last callee, 0x00424330 -> 0x00428470, ends `mov eax,[esp+4]` ... `ret 4` (every path writes EAX): a plain call.
// No direct caller (vtable slot only; `this` is not read, so __fastcall(void*, void*) is the safe shape).
// Verified in the function lab (tests/lab/ZItemSpawn_TimeUpdate.cpp): the slot-33 mock is a naked EAX pass-through. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push a1 ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall method with ONE stack argument (RET 4) that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZItemSpawn_TimeUpdate_CallThisEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
inline uint32_t u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZItemSpawn_TimeUpdate(void* /*self*/, void* /*edx*/) {
    const void* const sys = h2::gp(0x006A8C64);
    const void* const o = h2::rdp(sys, 0x170C);
    if (o == nullptr) return u32(sys);
    const uint32_t vptr = h2::rd<uint32_t>(o, 0);
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vptr)), 0x84);
    const uint32_t v = ZItemSpawn_TimeUpdate_CallThisEax1(fn, u32(o), u32(sys), 0u);
    return h2::callThis<uint32_t>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), v);
}

} // namespace h2::impl
