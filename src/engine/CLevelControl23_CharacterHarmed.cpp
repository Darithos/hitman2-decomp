// CLevelControl23::CharacterHarmed -- 0x004FB970 -- level-script method (c2_3.cpp): run the shared base handler, then register a script message with the engine and post it to the level's
// box object through its virtual slot 72.
//
//   uint32_t __thiscall CLevelControl23_CharacterHarmed(void* this, uint32_t a1, uint32_t a2);   // RET 8; EAX = the slot-72 call's EAX (the callee's, see below)
//
//   0x00507080(this, a1, a2);                                                                  // __thiscall, RET 8 (two stack arguments); result dead
//   obj = [this+0x6E];  sys = [0x006A8C64];  vt = [obj];  eng = [sys+0x98];                    // memory read order of the original
//   id = 0x004206E0(eng, 0x0068CCC4, 0, 0x0068CC98, 0x58);                                      // __thiscall, RET 16 (FOUR stack arguments)
//   return obj->vf72(obj, id, a1);                                                              // `push ebx(a1)` is pushed BEFORE the register call but belongs to this call; then push eax, push edi:
//                                                                                               // THREE stack arguments (obj, id, a1), RET 12 (receiver = ZBoxPrimitive family, slot 72 = 0x0043E420)
//
// NESTED-CALL TRAP: the push of a1 (EBX) sits before the 0x004206E0 pushes but is the THIRD argument of the slot-72 call; 0x004206E0 takes only the four pushes next to it. The PS2 twin shows
// `vf(obj, obj, RegisterZMsg(...), a1)` (the same shape). Callee-EAX: the slot-72 result is returned and a subclass may leave EAX untouched: naked thunk entering with ECX = obj, EAX = id,
// EDX = the vtable read BEFORE the register call (the original's ESI). Vtable slot 72 = +0x120 (stored vtable of the box object not visible here; the arity is that of 0x0043E420, RET 12).
// Globals: 0x006A8C64 (g_pSysInterface), pointer, read once, unchecked. No direct caller (vtable slot only): convention from the asm (ECX = this, `ret 8`).
// Verified in the function lab (tests/lab/CLevelControl23_CharacterHarmed.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov edx,vt ; mov eax,id ; push a1 ; push eax ; push obj(edi) ; call [edx+0x120]       (RET 12 callee)
__declspec(naked) uint32_t __stdcall CLevelControl23_CharacterHarmed_Call72(void* /*obj*/, uint32_t /*vt*/, uint32_t /*id*/, uint32_t /*a1*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 16]
        push eax
        push ecx
        call dword ptr [edx + 0x120]
        ret  16
    }
}
} // namespace

uint32_t __fastcall CLevelControl23_CharacterHarmed(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    h2::callThis<uint32_t>(0x00507080, self, a1, a2);
    void* const obj = h2::rdp(self, 0x6E);
    void* const sys = h2::gp(0x006A8C64);
    const uint32_t vt = h2::rd<uint32_t>(obj, 0);
    void* const eng = h2::rdp(sys, 0x98);
    const uint32_t id = h2::callThis<uint32_t>(0x004206E0, eng, 0x0068CCC4u, 0u, 0x0068CC98u, 0x58u);
    return CLevelControl23_CharacterHarmed_Call72(obj, vt, id, a1);
}

} // namespace h2::impl
