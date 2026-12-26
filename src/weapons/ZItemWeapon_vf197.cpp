// ZItemWeapon vtable slot 197 -- 0x00476FF0 -- replace the dword at this->+0xA7 by what slot 206 of the object returned by slot 203 makes of it.
//
//   uint32_t __thiscall ZItemWeapon_vf197(ZItemWeapon* this);                // RET; the original leaves the result of the second call in EAX
//
// p = this.vf203();  v = this->+0xA7 (read AFTER the first call);  u = p.vf206(v);  this->+0xA7 = u;  return u;
//
// EAX AT THE CALLS: nothing in the original writes EAX between the calls and the store/RET, so (a) slot 203 is entered with EAX = the vtable pointer (`mov eax,[esi]`), and (b) slot 206 is
// entered with EAX = p (the slot-203 result; only `mov ecx,[esi+0xA7]` / `mov edx,[eax]` / `push ecx` / `mov ecx,eax` come between). A slot-206 method that returns without writing EAX
// (0x0047E180 is a bare `ret 8`, 0x00484B70 a bare `ret 4`; two of the thirteen methods known for that slot) therefore hands back p itself, and the original STORES that EAX in this->+0xA7 and
// returns it; a method that writes only AL leaves p's bits 8..31. A C++ call cannot choose EAX, so both virtual calls go through small naked thunks (ZItemWeapon_vf197_CallVf203 /
// _CallVf206) that read the vtable and load ECX/EAX/the stack argument exactly like the original.
// Verified in the function lab (tests/lab/ZItemWeapon_vf197.cpp), full EAX and the stored dword compared; both slot mocks are naked and log the EAX they are entered with, the slot-206 mock
// sometimes returns without writing EAX / writes only AL / writes all of it. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, self ; mov eax, [ecx] ; call [eax + 0x32C]   (vtable slot 203, no stack arguments; returns whatever EAX the callee leaves)
__declspec(naked) uint32_t __stdcall ZItemWeapon_vf197_CallVf203(void* self) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        call dword ptr [eax + 0x32C]
        ret  4
    }
}
// push a1 ; mov eax, obj ; mov edx, [eax] ; mov ecx, eax ; call [edx + 0x338]   (vtable slot 206 of obj, one stack argument that the callee pops; EAX at the call = obj)
__declspec(naked) uint32_t __stdcall ZItemWeapon_vf197_CallVf206(void* obj, uint32_t a1) {
    __asm {
        push dword ptr [esp + 8]        // a1
        mov  eax, [esp + 8]             // obj
        mov  edx, [eax]
        mov  ecx, eax
        call dword ptr [edx + 0x338]
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZItemWeapon_vf197(void* self, void* /*edx*/) {
    void* const p = reinterpret_cast<void*>(static_cast<uintptr_t>(ZItemWeapon_vf197_CallVf203(self)));
    const uint32_t v = rd<uint32_t>(self, 0xA7);
    const uint32_t u = ZItemWeapon_vf197_CallVf206(p, v);
    wr<uint32_t>(self, 0xA7, u);
    return u;
}

} // namespace h2::impl
