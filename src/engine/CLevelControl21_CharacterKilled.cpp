// CLevelControl21::CharacterKilled -- 0x004FB190 -- level-script method (c2_1.cpp): run the shared base handler; when the killed id equals the id stored at this+0x271, set the flag
// this+0x279 and post a registered script message to the level's box object through its virtual slot 70.
//
//   uint32_t __thiscall CLevelControl21_CharacterKilled(void* this, uint32_t a1, uint32_t a2);   // RET 8; EAX = the base handler's EAX (id differs) or the slot-70 call's EAX (id equal)
//
//   r = 0x00506FB0(this, a1, a2);                                  // __thiscall, RET 8 (two stack arguments); its every path ends in a virtual call: EAX is always written
//   if (a1 != [this+0x271]) return r;                              // `cmp edi,[esi+0x271]` 32-bit compare, jnz to the epilogue (EAX = r)
//   obj = [this+0x6E];  [this+0x279] = 1;  sys = [0x006A8C64];  vt = [obj];  eng = [sys+0x98];   // memory order of the original
//   id = 0x004206E0(eng, 0x0068CBE8, 0, 0x0068CB98, 0x6F);         // __thiscall, RET 16 (FOUR stack arguments); the two `push 0` before `push 0x6F` belong to the slot-70 call
//   return [this+0x6E]->vf70(id, 0, 0);                            // `mov ecx,[esi+0x6e] ; push eax ; call [edi+0x118]`: THREE stack arguments (id, 0, 0), RET 12 (0x0043E4A0, ZBoxPrimitive family)
//
// NESTED-CALL TRAP: the two `push 0` belong to the slot-70 call (its 2nd and 3rd arguments), not to 0x004206E0. Confirmed by the sibling CLevelControl_HitmanChangedClothes (same shape, slot 70).
// Callee-EAX: slot 70's result is returned and a subclass may leave EAX untouched: naked thunk with ECX = the re-read object, EAX = id, EDX = the vtable read before the register call (the original's EDI).
// Stored vtable of the box object is not visible here. Globals: 0x006A8C64 (pointer, unchecked, read once). No direct caller (vtable slot only): convention from the asm (`ret 8`).
// Verified in the function lab (tests/lab/CLevelControl21_CharacterKilled.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov edx,vt ; mov eax,id ; push 0 ; push 0 ; push eax ; call [edx+0x118]        (RET 12 callee)
__declspec(naked) uint32_t __stdcall CLevelControl21_CharacterKilled_Call70(void* /*obj*/, uint32_t /*vt*/, uint32_t /*id*/) {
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

uint32_t __fastcall CLevelControl21_CharacterKilled(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    const uint32_t r = h2::callThis<uint32_t>(0x00506FB0, self, a1, a2);
    if (a1 != h2::rd<uint32_t>(self, 0x271)) return r;
    void* const obj = h2::rdp(self, 0x6E);
    h2::wr<uint8_t>(self, 0x279, 1);
    void* const sys = h2::gp(0x006A8C64);
    const uint32_t vt = h2::rd<uint32_t>(obj, 0);
    void* const eng = h2::rdp(sys, 0x98);
    const uint32_t id = h2::callThis<uint32_t>(0x004206E0, eng, 0x0068CBE8u, 0u, 0x0068CB98u, 0x6Fu);
    void* const obj2 = h2::rdp(self, 0x6E);
    return CLevelControl21_CharacterKilled_Call70(obj2, vt, id);
}

} // namespace h2::impl
