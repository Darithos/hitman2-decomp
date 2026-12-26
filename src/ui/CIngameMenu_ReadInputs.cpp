// CIngameMenu_ReadInputs -- 0x00543BE0 -- ingamemenu.cpp: read the in-game menu's saved state from a DBREAD stream, register three messages and activate the referenced geom.
//
//   uint32_t __thiscall CIngameMenu_ReadInputs(void* this, void* stream);     // RET 4; EAX = the result of the last call (see below)
//
//   R(s)   = 0x005C1430(s)                 DBREAD::operator uint(): __thiscall, no stack argument (RET)
//   eng    = [[g_pSysInterface 0x006A8C64] + 0x98]                (re-read from the global before every use)
//   this+0x9C = R; this+0xA0 = R; this+0xA4 = R; this+0xA8 = R;
//   0x005C10C0(stream, this+0xB4)          DBREAD::GetRefTab-like, __thiscall, one stack argument, RET 4
//   this+0xAC = R; this+0xB0 = R;
//   word this+0x164 = 0x004206E0(eng, 0x68DEC8, 0, 0x691DE8, 0x68);      // RegisterZMsg, __thiscall, RET 16; only AX is stored
//   word this+0x166 = 0x004206E0(eng, 0x68DF38, 0, 0x691DE8, 0x69);
//   word this+0x168 = 0x004206E0(eng, 0x68C918, 0, 0x691DE8, 0x6A);
//   g = 0x00424330(eng, [this+0xAC]);       // GeomRefToPtr, __thiscall, RET 4 (tail jmp 0x00428470); the field is read BEFORE the global
//   if (g) g->vf48(1);                      // [[g]+0xC0], one stack argument (receiver unknown: any geom class, slot 48; the pop count of 1 is the original's own balance)
//   byte this+0x16B = 1;
//   return g ? (vf48 result) : 0;
//
// EAX at the RET: nothing writes EAX after the last call (`pop edi ; mov byte [esi+0x16b],1 ; pop esi ; ret 4`), so it is the vf48 result, or 0 (the GeomRefToPtr result) when g == 0. The virtual
// slot's callee may return without writing EAX, then EAX = EAX at the call = g (the original does `mov edx,[eax] ; push 1 ; mov ecx,eax ; call [edx+0xC0]`): the call goes through a naked preload
// thunk (CIngameMenu_ReadInputs_VCall48) that enters with ECX = EAX = g and EDX = the vtable like the original.
// Verified in the function lab (tests/lab/CIngameMenu_ReadInputs.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,obj ; mov edx,[eax] ; push arg ; call [edx+0xC0] -- entry EAX = the receiver, as in the original
__declspec(naked) uint32_t __stdcall CIngameMenu_ReadInputs_VCall48(void* /*obj*/, uint32_t /*arg*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, ecx
        mov  edx, dword ptr [eax]
        push dword ptr [esp + 8]
        call dword ptr [edx + 0C0h]
        ret  8
    }
}
} // namespace

uint32_t __fastcall CIngameMenu_ReadInputs(void* self, void* /*edx*/, void* stream) {
    auto R = [&]() { return h2::callThis<uint32_t>(0x005C1430, stream); };
    auto eng = []() { return h2::rdp(h2::gp(0x006A8C64), 0x98); };

    h2::wr<uint32_t>(self, 0x9C, R());
    h2::wr<uint32_t>(self, 0xA0, R());
    h2::wr<uint32_t>(self, 0xA4, R());
    h2::wr<uint32_t>(self, 0xA8, R());
    h2::callThis<uint32_t>(0x005C10C0, stream, reinterpret_cast<uintptr_t>(self) + 0xB4u);
    h2::wr<uint32_t>(self, 0xAC, R());
    h2::wr<uint32_t>(self, 0xB0, R());
    h2::wr<uint16_t>(self, 0x164, static_cast<uint16_t>(h2::callThis<uint32_t>(0x004206E0, eng(), 0x0068DEC8u, 0u, 0x00691DE8u, 0x68u)));
    h2::wr<uint16_t>(self, 0x166, static_cast<uint16_t>(h2::callThis<uint32_t>(0x004206E0, eng(), 0x0068DF38u, 0u, 0x00691DE8u, 0x69u)));
    h2::wr<uint16_t>(self, 0x168, static_cast<uint16_t>(h2::callThis<uint32_t>(0x004206E0, eng(), 0x0068C918u, 0u, 0x00691DE8u, 0x6Au)));
    const uint32_t ref = h2::rd<uint32_t>(self, 0xAC);
    uint32_t r = h2::callThis<uint32_t>(0x00424330, eng(), ref);
    if (r != 0) r = CIngameMenu_ReadInputs_VCall48(reinterpret_cast<void*>(static_cast<uintptr_t>(r)), 1u);
    h2::wr<uint8_t>(self, 0x16B, 1);
    return r;
}

} // namespace h2::impl
