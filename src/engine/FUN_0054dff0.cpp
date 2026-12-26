// FUN_0054dff0 -- 0x0054DFF0 -- mainmenu.cpp: select a menu list item (same body as 0x0054D960 with the vf183 argument read from this[0xA0] and the final store to this[0xA4]). obj = this.vf33(); obj.vf204(1, {0, this[0x6E], 10.0f, 0}) with a four-dword local record built by 0x004BE970; then
// this.vf33().vf183(this[0xA0]); finally this[0xA4] = a1.
//
//   uint32_t __thiscall FUN_0054dff0(void* this, uint32_t a1);   // RET 4; EAX = the result of the vf183 call (the last call; the store and the pops leave EAX alone)
//
//   obj = this.vf33();                                   // call [vt+0x84], slot 33, no argument; EAX = vtable pointer at the call, result used as a pointer
//   local[4] = { this[0x6E], this[0x6E], 0x41200000 (10.0f), 0 };     // push 0 ; push 0x41200000 ; push ecx ; push ecx (this[0x6E] read once into ECX)
//   f4BE970(&local, 0);                                  // 0x004BE970: __thiscall, RET 4: mov eax,ecx ; mov ecx,[esp+4] ; mov [eax],ecx  -> local[0] = 0
//   obj.vf204(1, local[0], local[1], local[2], local[3]);   // call [vt+0x330], slot 204; the vtable of obj was read BEFORE the 0x004BE970 call; arity from the pushes: 5 dwords
//   obj2 = this.vf33();  obj2.vf183(this[0xA0]);         // call [vt+0x2DC], slot 183, one argument read AFTER the vf33 call; EAX = obj2 at the call: naked preload thunk (callee-EAX rule)
//   this[0xA4] = a1;  return the vf183 result;
//
// No vtable data exists for the receivers' classes; slot numbers are displacement/4 and the arities of slots 204 (5 dwords) and 183 (1) come from the pushes, not from a callee RET n.
// Verified in the function lab (tests/lab/FUN_0054dff0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,[this+0xA0] ; mov edx,[eax] ; push ecx ; mov ecx,eax ; call [edx+0x2DC]     (EAX = obj at the call)
__declspec(naked) uint32_t __stdcall F54DFF0_Vf183(void* /*obj*/, uint32_t /*arg*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, ecx
        mov  edx, dword ptr [ecx]
        push dword ptr [esp + 8]
        call dword ptr [edx + 0x2DC]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_0054dff0(void* self, void* /*edx*/, uint32_t a1) {
    void* const obj = h2::vcall<void*>(self, 33u);
    const uint32_t v = h2::rd<uint32_t>(self, 0x6Eu);
    uint32_t local[4] = {v, v, 0x41200000u, 0u};
    h2::callThis<uint32_t>(0x004BE970u, &local[0], 0u);
    h2::vcall<uint32_t>(obj, 204u, 1u, local[0], local[1], local[2], local[3]);
    void* const obj2 = h2::vcall<void*>(self, 33u);
    const uint32_t arg = h2::rd<uint32_t>(self, 0xA0u);
    const uint32_t r = F54DFF0_Vf183(obj2, arg);
    h2::wr<uint32_t>(self, 0xA4u, a1);
    return r;
}

} // namespace h2::impl
