// FUN_005b3a20 -- 0x005B3A20 -- zstring.cpp: ask the object at this+0x104 for an iterable object and walk its iterator to the end (the loop body is empty in the retail build: the original source
// printed / counted each element). The one stack argument is never read.
//
//   uint32_t __thiscall FUN_005b3a20(void* this, uint32_t unused);   // RET 4; EAX = 0 on every path
//
//   B  = [this+0x104];
//   it = B->vf4();                           // `mov ecx,[ecx+0x104] ; mov eax,[ecx] ; call [eax+0x10]`: EAX = vtable of B at the call, the result goes to ESI (callee-EAX rule: preload thunk)
//   if (it) {
//       uint32_t buf[3];                     // the original reserves 12 bytes (`sub esp,0xC`)
//       it->vf18(buf);                       // `call [edx+0x48]`
//       it->vf20(buf);                       // `call [edx+0x50]`
//       while (buf[0] != 0) it->vf20(buf);   // `mov eax,[esp+4] ; test eax,eax ; jnz`
//   }
//   return 0;                                // every exit leaves EAX = 0: `test esi,esi ; jz` with EAX = ESI = 0, or `test eax,eax ; jz` on buf[0]
//
// Slots 4 (0x10/4) of B and 18 / 20 (0x48/4, 0x50/4) of the iterated object `it` (the receivers are loaded pointers of unknown class: slot = (address read - the vtable the object holds) / 4).
// Verified in the function lab (tests/lab/FUN_005b3a20.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// fn(ecx = ecxv, eax = eaxv), no stack argument, plain RET; EDX = fn (the callee reads ECX only).
__declspec(naked) uint32_t __stdcall F5b3a20_Call0(uint32_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxv*/) {
    __asm {
        mov  ecx, dword ptr [esp + 8]
        mov  eax, dword ptr [esp + 12]
        mov  edx, dword ptr [esp + 4]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_005b3a20(void* self, void* /*edx*/, uint32_t /*unused*/) {
    void* const b = h2::rdp(self, 0x104);
    const uint32_t vt = h2::rd<uint32_t>(b, 0);
    void* const it = reinterpret_cast<void*>(static_cast<uintptr_t>(
        F5b3a20_Call0(h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x10), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(b)), vt)));
    if (it) {
        volatile uint32_t buf[3];
        h2::vcall<uint32_t>(it, 0x48 / 4, const_cast<uint32_t*>(buf));
        h2::vcall<uint32_t>(it, 0x50 / 4, const_cast<uint32_t*>(buf));
        while (buf[0] != 0) h2::vcall<uint32_t>(it, 0x50 / 4, const_cast<uint32_t*>(buf));
    }
    return 0u;
}

} // namespace h2::impl
