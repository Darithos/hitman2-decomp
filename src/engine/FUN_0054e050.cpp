// FUN_0054e050 -- 0x0054E050 -- mainmenu.cpp: reset a menu list item (same body as 0x0054D9C0, the final store goes to this[0xA4]). obj = this.vf33(); obj.vf205(1, {0, this[0x6E]}) with a two-dword local record built by 0x004BE970; then this.vf33().vf185();
// finally this[0xA4] = -1.
//
//   uint32_t __thiscall FUN_0054e050(void* this);   // plain RET, no stack argument; EAX = the result of the vf185 call (the last call; `mov [esi+0xbd],-1` and the pops leave EAX alone)
//
//   obj = this.vf33();                                   // call [vt+0x84], slot 33, no argument; EAX = vtable pointer at the call (`mov eax,[esi]`), result used as a pointer
//   local[2] = { this[0x6E], this[0x6E] };               // push ecx ; push ecx (two dwords, the original reads this[0x6E] once into ECX)
//   f4BE970(&local, 0);                                  // 0x004BE970: __thiscall, RET 4: mov eax,ecx ; mov ecx,[esp+4] ; mov [eax],ecx  -> local[0] = 0
//   obj.vf205(1, local[0], local[1]);                    // call [vt+0x334], slot 205; the vtable of obj was read BEFORE the 0x004BE970 call (`mov ebx,[edi]`); arity from the pushes: 3 dwords
//   this.vf33().vf185();                                 // call [vt+0x2E4], slot 185, no argument; EAX = obj at the call: naked preload thunk (callee-EAX rule)
//   this[0xA4] = 0xFFFFFFFF;  return the vf185 result;
//
// No vtable data exists for the receivers' classes; slot numbers are displacement/4 and the arities of slots 205 (3 dwords) and 185 (0) come from the pushes, not from a callee RET n.
// Verified in the function lab (tests/lab/FUN_0054e050.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov edx,[eax] ; mov ecx,eax ; call [edx+0x2E4]     (EAX = obj at the call)
__declspec(naked) uint32_t __stdcall F54E050_Vf185(void* /*obj*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, ecx
        mov  edx, dword ptr [ecx]
        call dword ptr [edx + 0x2E4]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_0054e050(void* self, void* /*edx*/) {
    void* const obj = h2::vcall<void*>(self, 33u);
    const uint32_t v = h2::rd<uint32_t>(self, 0x6Eu);
    uint32_t local[2] = {v, v};
    h2::callThis<uint32_t>(0x004BE970u, &local[0], 0u);
    h2::vcall<uint32_t>(obj, 205u, 1u, local[0], local[1]);
    void* const obj2 = h2::vcall<void*>(self, 33u);
    const uint32_t r = F54E050_Vf185(obj2);
    h2::wr<uint32_t>(self, 0xA4u, 0xFFFFFFFFu);
    return r;
}

} // namespace h2::impl
