// FUN_004d3960 -- 0x004D3960 -- elevator-panel command handler (vtable slot at 0x006530EC; no direct caller): when the 16-bit id argument equals the word at this+0x76, ask the object
// that g_pSysInterface->engine holds at +0xAE0 (vtable slot 0) for a value from (&0x006A537C, [this+0x72]) and store it through the pointer argument.
//
//   uint32_t __thiscall FUN_004d3960(void* this, uint32_t id /* low word used */, uint32_t* out);   // RET 8; EAX = 0 on every path (`xor eax,eax`)
//
//   if ((uint16_t)id == *(uint16_t*)(this+0x76)) {
//       obj = [[[g_pSysInterface 0x006A8C64] + 0x98] + 0xAE0];
//       *out = obj->vf0(0x006A537C /* address of a global */, [this+0x72]);       // `call [edx]` (slot 0 of whatever vtable obj has), two stack arguments, the callee pops 8
//   }
//   return 0;
//
// The slot target is a method of an object reached through a loaded pointer (class not fixed by anything in this function): its arity is taken from the pushes (two) and the stack
// discipline of the original (a callee that popped another amount would unbalance the caller). The stored value is the callee's EAX in full and the original's EAX at the call is the object
// pointer (`mov eax,[eax+0xAE0]` ; `mov ecx,eax`), so the call goes through a naked thunk (F3960_Call) that loads ECX = EAX = obj and EDX = [obj] like the original; the lab mock is a naked
// pass-through that sometimes returns its entry EAX (the stored dword then shows whether EAX was preloaded).
// Convention from the asm: ECX = this read first, `RET 8`, `[esp+4]` word compared, `[esp+8]` the out pointer (read after the call: the callee has popped its own arguments).
// Verified in the function lab (tests/lab/FUN_004d3960.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,ecx ; mov edx,[ecx] ; push a1 ; push a0 ; call [edx]     -- slot 0, two stack arguments (callee pops 8), EAX = obj at the call
__declspec(naked) uint32_t __stdcall F3960_Call(void* /*obj*/, uint32_t /*a0*/, uint32_t /*a1*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, ecx
        mov  edx, [ecx]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        call dword ptr [edx]
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_004d3960(void* self, void* /*edx*/, uint32_t id, uint32_t* out) {
    if (static_cast<uint16_t>(id) != h2::rd<uint16_t>(self, 0x76)) return 0u;
    const void* sys = h2::gp(0x006A8C64);
    const void* engine = h2::rdp(sys, 0x98);
    const uint32_t arg1 = h2::rd<uint32_t>(self, 0x72);
    void* obj = h2::rdp(engine, 0xAE0);
    const uint32_t r = F3960_Call(obj, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x006A537C))), arg1);
    h2::wr<uint32_t>(out, 0, r);
    return 0u;
}

} // namespace h2::impl
