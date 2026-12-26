// ZHM2MovementBaseMove_GetAnims -- 0x00529CA0 -- zhitman2movements.cpp (ZHM2MovementBaseMove::GetAnims, vtable 0x006596B8 slot 8): runs the base ZMovementBaseMove::GetAnims (0x00458F70),
// then in five groups looks up animations by name (this->vf22(name), [[this]+0x58]), stores each handle in its field, registers the fields (this->vf21(&field), [[this]+0x54]) and adds them
// to one of the four embedded anim-def lists at this+0x20 / +0x94 / +0x4E0 / +0x108 (list->vf0(&field, index, 1.0f), [[list]+0], ZAnimDefsList::Add in the PS2 twin).
//
//   uint32_t __thiscall ZHM2MovementBaseMove_GetAnims(void* this);     // plain RET, no stack arguments; EAX = the result of the last vf22 call (name 0x0069046C, stored at +0x7F4)
//
// Callee-EAX: every call's result reaches the next call as its entry EAX where the original does not reload EAX (`mov edx,[esi]` / `mov edx,[edi]` calls), the others enter with the
// vtable pointer (`mov eax,[esi]` / `mov eax,[edi]`) or a field address (`lea eax,[esi+X] ; push eax`); the last call's result is the function's EAX. So every virtual call goes through the
// naked thunks V1 / V3, which enter the slot with the original's EAX; the lab mocks are naked pass-throughs that sometimes return their entry EAX (whole or partly).
// Pop counts: this = ZHM2MovementBaseMove or a subclass (vtables 0x006596B8 (stored by the constructor at 0x00529340), 0x00659728, 0x00659798, 0x006597F8, 0x00659858, 0x006598C0, 0x00659920
// share slots 21 = 0x004583D0 and 22 = 0x004583C0: `mov ecx,[ecx+4] ; mov eax,[ecx] ; jmp [eax+0x5AC / 0x338]`, the owner actor's slot 363 / 206; for ZHITMAN2 (vtable 0x00658B60) those are
// RET 4 / (jmp slot 130) RET 4: one argument each); the lists are ZAnimDefsList (vtable 0x00646600 stored by its constructor 0x00457860, called for +0x20 / +0x94 / +0x108 by 0x00458720 and for
// +0x4E0 by the constructor 0x005292C0): slot 0 = 0x00457900, RET 12 (three arguments). The frame gives only the sum (no ESP-relative read after any call; the four POPs and RET at the end
// balance only when all calls together pop every pushed dword); the split is from those RET n and the PS2 twin's call shapes (Add(list, &field, index) with the float, GetAnim(this, name)).
// Straight-line call list: script draft + hand review against the .asm.
// Verified in the function lab (tests/lab/ZHM2MovementBaseMove_GetAnims.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov edx,[ecx] ; mov eax,eaxIn ; push a ; call [edx+off]    (one stack argument, the callee pops it)
__declspec(naked) uint32_t __stdcall ZHM2MoveBase_GetAnims_V1(void* /*obj*/, uint32_t /*off*/, uint32_t /*a*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        add  edx, [esp + 8]
        mov  eax, [esp + 16]
        push dword ptr [esp + 12]
        call dword ptr [edx]
        ret  16
    }
}
// mov ecx,obj ; mov edx,[ecx] ; mov eax,eaxIn ; push c ; push b ; push a ; call [edx+off]    (three stack arguments, the callee pops them)
__declspec(naked) uint32_t __stdcall ZHM2MoveBase_GetAnims_V3(void* /*obj*/, uint32_t /*off*/, uint32_t /*a*/, uint32_t /*b*/, uint32_t /*c*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        add  edx, [esp + 8]
        mov  eax, [esp + 24]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        call dword ptr [edx]
        ret  24
    }
}
} // namespace

uint32_t __fastcall ZHM2MovementBaseMove_GetAnims(void* self, void* /*edx*/) {
    uint8_t* const me = static_cast<uint8_t*>(self);
    auto vt = [&]() { return h2::rd<uint32_t>(self, 0); };                                         // mov eax,[esi]: EAX = the vtable pointer at the call
    auto at = [&](uint32_t off) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(me + off)); };
    auto V1 = [](void* obj, uint32_t off, uint32_t a, uint32_t eaxIn) { return ZHM2MoveBase_GetAnims_V1(obj, off, a, eaxIn); };
    auto V3 = [](void* obj, uint32_t off, uint32_t a, uint32_t b, uint32_t c, uint32_t eaxIn) { return ZHM2MoveBase_GetAnims_V3(obj, off, a, b, c, eaxIn); };
    uint32_t r;
    h2::callThis<uint32_t>(0x00458F70, self);   // 00529CA6  ZMovementBaseMove::GetAnims (RET, result overwritten)
    // group 1: list this+0x20
    r = V1(self, 0x58, 0x0069074Cu, vt());   // 00529CBA
    h2::wr<uint32_t>(self, 0x68C, r);
    r = V1(self, 0x58, 0x00690730u, r);   // 00529CCE
    h2::wr<uint32_t>(self, 0x6A4, r);
    r = V1(self, 0x58, 0x00690714u, vt());   // 00529CE3
    h2::wr<uint32_t>(self, 0x6D4, r);
    r = V1(self, 0x58, 0x006906F8u, r);   // 00529CF1
    h2::wr<uint32_t>(self, 0x6BC, r);
    r = V1(self, 0x54, at(0x68C), vt());   // 00529CFF
    r = V1(self, 0x54, at(0x6A4), r);   // 00529D07
    r = V1(self, 0x54, at(0x6D4), vt());   // 00529D0F
    r = V1(self, 0x54, at(0x6BC), at(0x6BC));   // 00529D1D
    r = V3(me + 0x20, 0x0, at(0x68C), 0x4u, 0x3F800000u, h2::rd<uint32_t>(self, 0x20));   // 00529D30
    r = V3(me + 0x20, 0x0, at(0x6A4), 0x5u, 0x3F800000u, r);   // 00529D3E
    r = V3(me + 0x20, 0x0, at(0x6D4), 0x6u, 0x3F800000u, at(0x6D4));   // 00529D52
    r = V3(me + 0x20, 0x0, at(0x6BC), 0x7u, 0x3F800000u, at(0x6BC));   // 00529D66
    r = V3(me + 0x20, 0x0, at(0x284), 0x8u, 0x3F800000u, h2::rd<uint32_t>(self, 0x20));   // 00529D7A
    r = V3(me + 0x20, 0x0, at(0x29C), 0x9u, 0x3F800000u, at(0x29C));   // 00529D8E
    r = V3(me + 0x20, 0x0, at(0x23C), 0xAu, 0x3F800000u, r);   // 00529DA2
    r = V3(me + 0x20, 0x0, at(0x23C), 0xBu, 0x3F800000u, h2::rd<uint32_t>(self, 0x20));   // 00529DB0
    // group 2: registered only
    r = V1(self, 0x58, 0x006906E8u, r);   // 00529DC1
    h2::wr<uint32_t>(self, 0x644, r);
    r = V1(self, 0x58, 0x006906D4u, vt());   // 00529DD5
    h2::wr<uint32_t>(self, 0x65C, r);
    r = V1(self, 0x58, 0x006906BCu, r);   // 00529DE9
    h2::wr<uint32_t>(self, 0x194, r);
    r = V1(self, 0x58, 0x006906A4u, vt());   // 00529DF8
    h2::wr<uint32_t>(self, 0x1AC, r);
    r = V1(self, 0x58, 0x00690698u, r);   // 00529E0A
    h2::wr<uint32_t>(self, 0x674, r);
    r = V1(self, 0x58, 0x00690680u, vt());   // 00529E1C
    h2::wr<uint32_t>(self, 0x6EC, r);
    r = V1(self, 0x58, 0x00690664u, r);   // 00529E2E
    h2::wr<uint32_t>(self, 0x704, r);
    r = V1(self, 0x54, at(0x644), vt());   // 00529E3C
    r = V1(self, 0x54, at(0x65C), r);   // 00529E44
    r = V1(self, 0x54, at(0x194), vt());   // 00529E4C
    r = V1(self, 0x54, at(0x1AC), at(0x1AC));   // 00529E5A
    r = V1(self, 0x54, at(0x674), at(0x674));   // 00529E68
    r = V1(self, 0x54, at(0x6EC), at(0x6EC));   // 00529E76
    r = V1(self, 0x54, at(0x704), at(0x704));   // 00529E84
    // group 3: list this+0x94
    r = V1(self, 0x58, 0x00690648u, vt());   // 00529E96
    h2::wr<uint32_t>(self, 0x480, r);
    r = V1(self, 0x58, 0x0069062Cu, r);   // 00529EAA
    h2::wr<uint32_t>(self, 0x498, r);
    r = V1(self, 0x58, 0x00690610u, vt());   // 00529EBF
    h2::wr<uint32_t>(self, 0x4B0, r);
    r = V1(self, 0x58, 0x006905F4u, r);   // 00529ECD
    h2::wr<uint32_t>(self, 0x4C8, r);
    r = V1(self, 0x58, 0x006905E0u, vt());   // 00529EDF
    h2::wr<uint32_t>(self, 0x468, r);
    r = V1(self, 0x58, 0x006905CCu, r);   // 00529EF1
    h2::wr<uint32_t>(self, 0x450, r);
    r = V1(self, 0x54, at(0x450), vt());   // 00529F01
    r = V1(self, 0x54, at(0x468), at(0x468));   // 00529F0F
    r = V1(self, 0x54, at(0x480), vt());   // 00529F17
    r = V1(self, 0x54, at(0x498), r);   // 00529F1F
    r = V1(self, 0x54, at(0x4B0), vt());   // 00529F27
    r = V1(self, 0x54, at(0x4C8), at(0x4C8));   // 00529F35
    r = V3(me + 0x94, 0x0, at(0x480), 0x4u, 0x3F800000u, h2::rd<uint32_t>(self, 0x94));   // 00529F4E
    r = V3(me + 0x94, 0x0, at(0x498), 0x5u, 0x3F800000u, r);   // 00529F5C
    r = V3(me + 0x94, 0x0, at(0x4B0), 0x7u, 0x3F800000u, at(0x4B0));   // 00529F70
    r = V3(me + 0x94, 0x0, at(0x4C8), 0x6u, 0x3F800000u, at(0x4C8));   // 00529F84
    r = V3(me + 0x94, 0x0, at(0x38C), 0x8u, 0x3F800000u, h2::rd<uint32_t>(self, 0x94));   // 00529F98
    r = V3(me + 0x94, 0x0, at(0x38C), 0x9u, 0x3F800000u, r);   // 00529FA6
    r = V3(me + 0x94, 0x0, at(0x3A4), 0xAu, 0x3F800000u, h2::rd<uint32_t>(self, 0x94));   // 00529FBA
    r = V3(me + 0x94, 0x0, at(0x3A4), 0xBu, 0x3F800000u, r);   // 00529FC8
    // group 4: list this+0x4E0
    r = V1(self, 0x58, 0x006905BCu, vt());   // 00529FD9
    h2::wr<uint32_t>(self, 0x554, r);
    r = V1(self, 0x58, 0x006905A8u, r);   // 00529FE7
    h2::wr<uint32_t>(self, 0x584, r);
    r = V1(self, 0x58, 0x00690594u, vt());   // 00529FF9
    h2::wr<uint32_t>(self, 0x56C, r);
    r = V1(self, 0x58, 0x00690580u, r);   // 0052A011
    h2::wr<uint32_t>(self, 0x59C, r);
    r = V1(self, 0x58, 0x0069056Cu, vt());   // 0052A01F
    h2::wr<uint32_t>(self, 0x5B4, r);
    r = V1(self, 0x58, 0x00690558u, r);   // 0052A037
    h2::wr<uint32_t>(self, 0x5CC, r);
    r = V1(self, 0x58, 0x0069053Cu, vt());   // 0052A046
    h2::wr<uint32_t>(self, 0x5E4, r);
    r = V1(self, 0x58, 0x00690520u, r);   // 0052A058
    h2::wr<uint32_t>(self, 0x5FC, r);
    r = V1(self, 0x58, 0x00690504u, vt());   // 0052A06A
    h2::wr<uint32_t>(self, 0x614, r);
    r = V1(self, 0x58, 0x006904E8u, r);   // 0052A07C
    h2::wr<uint32_t>(self, 0x62C, r);
    r = V1(self, 0x54, at(0x554), vt());   // 0052A08A
    r = V1(self, 0x54, at(0x5CC), r);   // 0052A092
    r = V1(self, 0x54, at(0x584), at(0x584));   // 0052A0A0
    r = V1(self, 0x54, at(0x56C), at(0x56C));   // 0052A0AE
    r = V1(self, 0x54, at(0x59C), vt());   // 0052A0B6
    r = V1(self, 0x54, at(0x5B4), at(0x5B4));   // 0052A0C4
    r = V1(self, 0x54, at(0x5E4), at(0x5E4));   // 0052A0D2
    r = V1(self, 0x54, at(0x5FC), at(0x5FC));   // 0052A0E0
    r = V1(self, 0x54, at(0x614), at(0x614));   // 0052A0EE
    r = V1(self, 0x54, at(0x62C), at(0x62C));   // 0052A0FC
    r = V3(me + 0x4E0, 0x0, at(0x554), 0x0u, 0x3F800000u, h2::rd<uint32_t>(self, 0x4E0));   // 0052A115
    r = V3(me + 0x4E0, 0x0, at(0x5E4), 0x4u, 0x3F800000u, at(0x5E4));   // 0052A129
    r = V3(me + 0x4E0, 0x0, at(0x5FC), 0x5u, 0x3F800000u, at(0x5FC));   // 0052A13D
    r = V3(me + 0x4E0, 0x0, at(0x59C), 0x2u, 0x3F800000u, at(0x59C));   // 0052A151
    r = V3(me + 0x4E0, 0x0, at(0x5B4), 0x3u, 0x3F800000u, at(0x5B4));   // 0052A165
    r = V3(me + 0x4E0, 0x0, at(0x5CC), 0x1u, 0x3F800000u, h2::rd<uint32_t>(self, 0x4E0));   // 0052A173
    r = V3(me + 0x4E0, 0x0, at(0x614), 0x7u, 0x3F800000u, at(0x614));   // 0052A187
    r = V3(me + 0x4E0, 0x0, at(0x62C), 0x6u, 0x3F800000u, at(0x62C));   // 0052A19B
    r = V3(me + 0x4E0, 0x0, at(0x554), 0x8u, 0x3F800000u, h2::rd<uint32_t>(self, 0x4E0));   // 0052A1A9
    r = V3(me + 0x4E0, 0x0, at(0x554), 0x9u, 0x3F800000u, r);   // 0052A1B7
    r = V3(me + 0x4E0, 0x0, at(0x5CC), 0xAu, 0x3F800000u, h2::rd<uint32_t>(self, 0x4E0));   // 0052A1C5
    r = V3(me + 0x4E0, 0x0, at(0x5CC), 0xBu, 0x3F800000u, r);   // 0052A1D3
    // group 5: list this+0x108
    r = V1(self, 0x58, 0x006904D0u, vt());   // 0052A1E4
    h2::wr<uint32_t>(self, 0x71C, r);
    r = V1(self, 0x58, 0x006904B4u, r);   // 0052A1F8
    h2::wr<uint32_t>(self, 0x734, r);
    r = V1(self, 0x58, 0x00690498u, vt());   // 0052A20D
    h2::wr<uint32_t>(self, 0x74C, r);
    r = V1(self, 0x58, 0x0069047Cu, r);   // 0052A21B
    h2::wr<uint32_t>(self, 0x764, r);
    r = V1(self, 0x58, 0x00685EE0u, vt());   // 0052A22D
    h2::wr<uint32_t>(self, 0x77C, r);
    r = V1(self, 0x58, 0x00685ED4u, r);   // 0052A23F
    h2::wr<uint32_t>(self, 0x794, r);
    r = V1(self, 0x54, at(0x71C), vt());   // 0052A24D
    r = V1(self, 0x54, at(0x734), r);   // 0052A255
    r = V1(self, 0x54, at(0x74C), vt());   // 0052A25D
    r = V1(self, 0x54, at(0x764), at(0x764));   // 0052A26B
    r = V3(me + 0x108, 0x0, at(0x71C), 0x4u, 0x3F800000u, h2::rd<uint32_t>(self, 0x108));   // 0052A284
    r = V3(me + 0x108, 0x0, at(0x734), 0x5u, 0x3F800000u, r);   // 0052A292
    r = V3(me + 0x108, 0x0, at(0x74C), 0x7u, 0x3F800000u, at(0x74C));   // 0052A2A6
    r = V3(me + 0x108, 0x0, at(0x764), 0x6u, 0x3F800000u, at(0x764));   // 0052A2BA
    r = V3(me + 0x108, 0x0, at(0x3EC), 0x8u, 0x3F800000u, h2::rd<uint32_t>(self, 0x108));   // 0052A2CE
    r = V3(me + 0x108, 0x0, at(0x3EC), 0x9u, 0x3F800000u, r);   // 0052A2DC
    r = V3(me + 0x108, 0x0, at(0x404), 0xAu, 0x3F800000u, h2::rd<uint32_t>(self, 0x108));   // 0052A2F0
    r = V3(me + 0x108, 0x0, at(0x404), 0xBu, 0x3F800000u, r);   // 0052A2FE
    // group 6: looked up and stored only
    r = V1(self, 0x58, 0x00685E88u, vt());   // 0052A309
    h2::wr<uint32_t>(self, 0x7AC, r);
    r = V1(self, 0x58, 0x00685E44u, r);   // 0052A31B
    h2::wr<uint32_t>(self, 0x7C4, r);
    r = V1(self, 0x58, 0x00685E34u, vt());   // 0052A32D
    h2::wr<uint32_t>(self, 0x7DC, r);
    r = V1(self, 0x58, 0x0069046Cu, r);   // 0052A33F
    h2::wr<uint32_t>(self, 0x7F4, r);
    return r;                               // EAX = the last call's result
}

} // namespace h2::impl
