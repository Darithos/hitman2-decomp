// FUN_00417830 -- 0x00417830 -- sysinterfaceps2.cpp: lazily create an object by name into the slot `*a` (when still empty and `b` names something), initialise it, and release it again when it ends up unusable.
//
//   uint32_t __thiscall FUN_00417830(void* this, uint32_t* a, const char* b);   // RET 8; EAX per path (below); the first path returns the CALLER's EAX -> second parameter `entryEax`
//
//   if (*a != 0) return entryEax;                       // `cmp [edi],0 ; jnz epilogue`: EAX untouched
//   if (b == 0) return 0;  if (*b == 0) return b;       // `mov eax,[esp+0x10] ; test eax,eax ; jz` / `cmp byte [eax],0 ; jz`: EAX = b
//   r = this.vf15(b);  *a = r;  if (r == 0) return 0;  // call [vt+0x3C], one stack arg (RET 4 assumed from the push)
//   r.vf3();                                            // call [vt+0xC], ECX = r, no stack arg, result ignored
//   e = *a;  if ([e+8] != 0) return e;                  // `mov eax,[edi]` re-read, EAX = e
//   res = this.vf16(e);  *a = 0;  return res;           // call [vt+0x40], one stack arg, EAX = e at the call (callee-EAX: preload thunk)
//
// Slots are those of the vtable of this's class (not named here; slot = offset/4). Mock arities are read from the pushes, not from real slot targets.
// Verified in the function lab (tests/lab/FUN_00417830.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov edx,[ecx] ; push eax(arg) ; call [edx+0x40]   (ECX = obj, EAX = arg at the call)
__declspec(naked) uint32_t __stdcall F7830_Call16(void* /*obj*/, uint32_t /*arg*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push eax
        call dword ptr [edx + 0x40]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_00417830(void* self, uint32_t entryEax, uint32_t* a, const char* b) {
    if (h2::rd<uint32_t>(a, 0) != 0u) return entryEax;
    if (b == nullptr) return 0u;
    if (*b == 0) return reinterpret_cast<uint32_t>(b);
    const uint32_t r = h2::vcall<uint32_t>(self, 15, b);
    h2::wr<uint32_t>(a, 0, r);
    if (r == 0u) return 0u;
    h2::vcall<uint32_t>(reinterpret_cast<void*>(r), 3);
    const uint32_t e = h2::rd<uint32_t>(a, 0);
    if (h2::rd<uint32_t>(reinterpret_cast<void*>(e), 8) != 0u) return e;
    const uint32_t res = F7830_Call16(self, e);
    h2::wr<uint32_t>(a, 0, 0u);
    return res;
}

} // namespace h2::impl
