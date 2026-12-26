// Routine_ZGEOM_Action -- 0x0048AA70 -- ask the engine's geometry object to do something with `this`, then run a post-step on the result.
//
//   uint32_t __thiscall Routine_ZGEOM_Action(ZGEOM* this);         // plain RET; EAX = the result of the virtual call (ESI keeps it across the second call)
//
// sys = [0x006A8C64];                                            // g_pSysInterface (global POINTER, used unchecked)
// obj = sys->0x98->0x04;                                         // object stored in the engine object
// r = obj.vf17(this);                                            // vtable +0x44, __thiscall, 1 stack arg (the ECX of this function); EAX at the call = obj (mov ecx,eax)
// 0x0048ADD0(r /*ECX*/);                                         // __thiscall, no stack args; result ignored
// return r;                                                      // mov eax,esi
// Callee-EAX: obj is a loaded pointer (any class) and its method may return without writing EAX, in which case the original returns obj (EAX at the call): the call goes through a
// naked thunk that preloads ECX and EAX = obj; the lab mock sometimes returns its entry EAX (or only AL).
// Global read: 0x006A8C64 (pointer). Verified in the function lab (tests/lab/Routine_ZGEOM_Action.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
__declspec(naked) uint32_t __stdcall Routine_ZGEOM_Action_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall Routine_ZGEOM_Action(void* self, void* /*edx*/) {
    const void* const sys = h2::gp(0x006A8C64);
    const void* const obj = h2::rdp(h2::rdp(sys, 0x98), 0x04);
    const uint32_t vtbl = h2::rd<uint32_t>(obj, 0);
    const uint32_t r = Routine_ZGEOM_Action_CallEax1(static_cast<uintptr_t>(h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vtbl)), 17 * 4)), ptrBits(obj), ptrBits(obj), ptrBits(self));
    h2::callThis<uint32_t>(0x0048ADD0, reinterpret_cast<const void*>(static_cast<uintptr_t>(r)));
    return r;
}

} // namespace h2::impl
