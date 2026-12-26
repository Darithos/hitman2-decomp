// CLevelControl24::Command -- 0x004FC140 -- level-script method (c2_4.cpp): when the low word of the command id equals the word at this+0x261, register a script message and post it to
// the level's box object through its virtual slot 72; then always run the shared base handler.
//
//   uint32_t __thiscall CLevelControl24_Command(void* this, uint32_t a1, uint32_t a2);   // RET 8; EAX = the base handler's EAX (0x005063E0: `xor eax,eax` on every path, i.e. 0)
//
//   if ((uint16_t)a1 == (uint16_t)[this+0x261]) {                 // `cmp bx,[esi+0x261]`: 16-bit compare, upper half ignored
//       eng = [[0x006A8C64]+0x98];  obj = [this+0x6E];  vt = [obj];                 // memory order of the original
//       id = 0x004206E0(eng, 0x0068CDEC, 0, 0x0068CDC0, 0x19);  // __thiscall, RET 16 (FOUR stack arguments); the `push 0` before `push 0x0068CDC0` belongs to the slot-72 call
//       obj->vf72(obj, id, 0);                                  // call [ebp+0x120], THREE stack arguments (obj, id, 0), RET 12; result dead (overwritten by the next call)
//   }
//   return 0x005063E0(this, a1, a2);                              // __thiscall, RET 8; full a1 (not truncated) and a2 are passed
//
// NESTED-CALL TRAP: the first `push 0` (before 0x19) is the third argument of the slot-72 call. Slot 72 arity = that of 0x0043E420 (ZBoxPrimitive family, RET 12), as in the siblings
// FUN_004fbe70 / CLevelControl23_CharacterHarmed. The vcall result is dead; the thunk only keeps the vtable read before the register call (the original's EBP) and ECX/EAX as at the call; 0x005063E0 writes EAX on every path (xor eax,eax before each of its RET 8).
// Globals: 0x006A8C64 (pointer, read once, only on the equal path). No direct caller (vtable slot only). Verified in tests/lab/CLevelControl24_Command.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov edx,vt (the original's EBP) ; mov eax,id ; push 0 ; push eax ; push obj(edi) ; call [edx+0x120]     (RET 12 callee, result dead)
__declspec(naked) void __stdcall CLevelControl24_Command_Call72(void* /*obj*/, uint32_t /*vt*/, uint32_t /*id*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [esp + 8]
        mov  eax, [esp + 12]
        push 0
        push eax
        push ecx
        call dword ptr [edx + 0x120]
        ret  12
    }
}
} // namespace

uint32_t __fastcall CLevelControl24_Command(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    if (static_cast<uint16_t>(a1) == h2::rd<uint16_t>(self, 0x261)) {
        void* const sys = h2::gp(0x006A8C64);
        void* const eng = h2::rdp(sys, 0x98);
        void* const obj = h2::rdp(self, 0x6E);
        const uint32_t vt = h2::rd<uint32_t>(obj, 0);
        const uint32_t id = h2::callThis<uint32_t>(0x004206E0, eng, 0x0068CDECu, 0u, 0x0068CDC0u, 0x19u);
        CLevelControl24_Command_Call72(obj, vt, id);
    }
    return h2::callThis<uint32_t>(0x005063E0, self, a1, a2);
}

} // namespace h2::impl
