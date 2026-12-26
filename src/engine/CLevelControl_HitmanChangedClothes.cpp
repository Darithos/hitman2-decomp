// CLevelControl::HitmanChangedClothes -- 0x00507B30 -- vtable slot 55 of the CLevelControl vtables: register the message "hitman changed clothes" with the engine and post it to the
// level's box object: `box->vf70(engine->RegisterZMsg(0x68DFB0, 0, 0x68DE9C, 0x34B), 0, 0)`.
//
//   uint32_t __thiscall CLevelControl_HitmanChangedClothes(void* this);   // plain RET (no stack argument); EAX = the virtual call's EAX (the callee's, see below)
//
//   sys = [0x006A8C64];  obj = [this+0x6E];  eng = [sys+0x98];  vt = [obj];                   // vtable read BEFORE the register call (edi), the object re-read after it
//   id = 0x004206E0(eng, 0x68DFB0, 0, 0x68DE9C, 0x34B);                                         // __thiscall, RET 16 (four stack arguments); `push 0 ; push 0` pushed EARLIER stay on the stack
//   return [this+0x6E]->vf70(id, 0, 0);                                                         // `mov ecx,[esi+0x6e] ; push eax ; call [edi+0x118]`: THREE stack arguments (id, 0, 0)
//
// NESTED-CALL TRAP: the two `push 0` before `push 0x34B` belong to the OUTER call (vf70's 2nd and 3rd arguments), not to 0x004206E0 (RET 16, four arguments: 0x68DFB0, 0, 0x68DE9C,
// 0x34B). Confirmed by the PS2 twin (`vf(obj, RegisterZMsg(...), 0, 0)`) and by the receiver's slot 70 = 0x0043E4A0 (ZBoxPrimitive family), RET 0xC.
// Callee-EAX: 0x004206E0 is not leaky (tools/audit_callee_eax.py), its result is passed on in EAX; vf70's result is returned and the slot can be any subclass: naked thunk entering with
// ECX = the re-read object, EAX = the register call's result, EDX = the vtable read earlier, three stack arguments.
// Globals: 0x006A8C64 read once (pointer, unchecked); the strings at 0x0068DE9C / 0x0068DFB0 are passed as addresses.
// Verified in the function lab (tests/lab/CLevelControl_HitmanChangedClothes.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov edx,vt ; mov eax,id ; push 0 ; push 0 ; push eax ; call [edx+0x118]        (RET 12 callee)
__declspec(naked) uint32_t __stdcall CLevelControl_HitmanChangedClothes_Call70(void* /*obj*/, uint32_t /*vt*/, uint32_t /*id*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [esp + 8]
        mov  eax, [esp + 12]
        push 0
        push 0
        push eax
        call dword ptr [edx + 0x118]
        ret  12
    }
}
} // namespace

uint32_t __fastcall CLevelControl_HitmanChangedClothes(void* self, void* /*edx*/) {
    void* const sys = h2::gp(0x006A8C64);
    void* const obj = h2::rdp(self, 0x6E);
    void* const eng = h2::rdp(sys, 0x98);
    const uint32_t vt = h2::rd<uint32_t>(obj, 0);
    const uint32_t id = h2::callThis<uint32_t>(0x004206E0, eng, 0x0068DFB0u, 0u, 0x0068DE9Cu, 0x34Bu);
    void* const obj2 = h2::rdp(self, 0x6E);
    return CLevelControl_HitmanChangedClothes_Call70(obj2, vt, id);
}

} // namespace h2::impl
