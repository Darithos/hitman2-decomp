// FUN_00410840 -- 0x00410840 -- "get element a1 of the vector at this+0x0C and ask it": bounds check against the vector's count, then element->vf8().
//
//   uint32_t __thiscall FUN_00410840(void* this, uint32_t index);   // RET 4: one stack argument; callers: FUN_00408470 / 00410630 / 004108B0 / 004109A0 / 00411FD0 (`push 0 ; mov ecx,this ; call 0x00410840`, EAX tested as a pointer afterwards)
//
//   count = [this+0x0C].vf5();                                       // call [vt+0x14], ECX = [this+0x0C], no stack argument (0x005AE990: `mov eax,[ecx+0x14] ; ret`, the vector class created at 0x004104C0 by 0x005ADE50)
//   if (index > count) return 0;                                     // unsigned `jbe` falls through when index <= count; EAX = 0 in full
//   elem = [this+0x0C].vf12(index);                                  // [this+0x0C] RE-READ from memory; call [vt+0x30], 1 stack argument (0x005AE180: element pointer or 0, writes all of EAX)
//   return elem.vf8();                                               // call [vt+0x20], ECX = elem, no stack argument; its EAX is the function's EAX; elem is dereferenced unchecked (0 would crash)
//
// Callee-EAX (R1): the element's class is not known (it is whatever the vector holds), so the slot-8 callee may return without writing EAX; EAX at that call is `elem` (`mov edx,[eax] ; mov ecx,eax ; call`).
// The last call therefore goes through a naked thunk that loads ECX and EAX with `elem` first (F840_CallVt8). The first two calls go to the vector class (known targets, both write all of EAX).
// Verified in the function lab (tests/lab/FUN_00410840.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,[esp+4] ; mov eax,ecx ; mov edx,[ecx] ; call [edx+0x20] ; ret 4   -- ECX = EAX = elem at the call, like the original
__declspec(naked) uint32_t __stdcall F840_CallVt8(void* /*elem*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, ecx
        mov  edx, [ecx]
        call dword ptr [edx + 0x20]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_00410840(void* self, void* /*edx*/, uint32_t index) {
    const uint32_t count = h2::vcall<uint32_t>(h2::rdp(self, 0x0C), 5);
    if (index > count) return 0u;
    void* const elem = h2::vcall<void*>(h2::rdp(self, 0x0C), 12, index);
    return F840_CallVt8(elem);
}

} // namespace h2::impl
