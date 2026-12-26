// CLevelControl21_Command -- 0x004FAFF0 -- CLevelControl21::Command(command, param) (c2_1.cpp): when LOWORD(command) == word[this+0x27A] and byte[this+0x279] != 0, register a script message with the
// engine and post it to the level's box object [this+0x6E] through its virtual slot 72; then in every case run the shared base handler 0x005063E0(this, command, param) and return its EAX.
//
//   uint32_t __thiscall CLevelControl21_Command(void* this, uint32_t command, void* param);   // RET 8; EAX = what 0x005063E0 leaves
//
//   if ((uint16_t)command == word[this+0x27A] && byte[this+0x279] != 0) {
//       eng = [[0x006A8C64]+0x98];  obj = [this+0x6E];  vt = [obj];                          // memory read order of the original
//       id  = 0x004206E0(eng, 0x0068CBD4, 0, 0x0068CB98, 0x3C);                                // __thiscall, RET 16 (FOUR stack arguments)
//       obj->vf72(obj, id, 0);                                                                  // `call [ebp+0x120]`, THREE stack arguments, RET 12; result dead
//   }
//   return 0x005063E0(this, command, param);                                                    // __thiscall, RET 8: writes EAX on every path (xor eax,eax before each RET 8), so no entryEax
//
// NESTED-CALL TRAP: the leading `push 0` sits before the 0x004206E0 pushes but is the THIRD argument of the slot-72 call; 0x004206E0 takes only the four pushes next to it (RET 16). The PS2 twin
// shows `vf(obj, obj, RegisterZMsg(...), 0)` (the same shape: 3 arguments). The slot-72 pops the 12 bytes the pushes provide; a thunk keeps the vtable read BEFORE the register call (the original's EBP),
// like the verified sibling CLevelControl23_CharacterHarmed (c2_3.cpp: receiver = ZBoxPrimitive family, slot 72 = +0x120 = 0x0043E420, RET 12). The receiver of THIS function (the field this+0x6E of
// a c2_1 level control) is not independently proven to be the same class; the sibling reads the same field with the same call shape. Stored vtable not visible here.
// Globals: 0x006A8C64 (pointer, read once on the taken path, unchecked). Local buffers: none. No direct caller (vtable slot only). Size 99.
// Verified in tests/lab/CLevelControl21_Command.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov edx,vt ; mov eax,id ; push a3 ; push eax ; push ecx ; call [edx+0x120]       (RET 12 callee)
__declspec(naked) uint32_t __stdcall CLC21Cmd_Call72(void* /*obj*/, uint32_t /*vt*/, uint32_t /*id*/, uint32_t /*a3*/) {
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

uint32_t __fastcall CLevelControl21_Command(void* self, void* /*edx*/, uint32_t command, void* param) {
    if (static_cast<uint16_t>(command) == h2::rd<uint16_t>(self, 0x27A) && h2::rd<uint8_t>(self, 0x279) != 0) {
        void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
        void* const obj = h2::rdp(self, 0x6E);
        const uint32_t vt = h2::rd<uint32_t>(obj, 0);
        const uint32_t id = h2::callThis<uint32_t>(0x004206E0, eng, 0x0068CBD4u, 0u, 0x0068CB98u, 0x3Cu);
        CLC21Cmd_Call72(obj, vt, id, 0u);
    }
    return h2::callThis<uint32_t>(0x005063E0, self, command, reinterpret_cast<uint32_t>(param));
}

} // namespace h2::impl
