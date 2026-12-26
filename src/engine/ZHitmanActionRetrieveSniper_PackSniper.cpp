// ZHitmanActionRetrieveSniper_PackSniper -- 0x00527150 -- ZHitmanActionRetrieveSniper helper (called from ZHitmanActionRetrieveSniper_CallBack at 0x00527072 with EAX = 0 and ECX = this; the PS2 twin
// names it differently, see that file): tell two linked objects about the converted reference this+8 and then call slot 171 on the object at this+8 with (0, 0).
//
//   uint32_t __thiscall ZHitmanActionRetrieveSniper_PackSniper(void* this);   // plain RET, no stack argument; EAX = the slot-171 result in full (the last call)
//
//   a   = this[+8];  c1 = this[+0xC];  vt1 = c1[0];  eng = [[g_pSysInterface 0x006A8C64]+0x98];
//   ref = 0x00424310(eng, a);                       // __thiscall, RET 4 (jmp 0x004283E0: writes EAX first)
//   c1->vf192(ref);                                 // call [vt1+0x300] (vtable read BEFORE the global call), one stack argument (RET 4), ECX = this[+0xC] re-read, EAX = ref; result dead
//   a = this[+8] (re-read);  eng = [[g_pSysInterface (re-read)]+0x98];  c2 = this[+0x10];  vt2 = c2[0];
//   ref = 0x00424310(eng, a);
//   c2->vf316(ref);                                 // call [vt2+0x4F0], ECX = this[+0x10] re-read, one stack argument (RET 4); result dead
//   o = this[+8] (re-read);
//   return o->vf171(0, 0);                          // call [[o]+0x2AC]: two stack arguments (RET 8), EAX = the vtable pointer at the call; the result is returned in full
//
// Callee-EAX: all three virtual calls go through naked preload thunks (a slot target may leave EAX untouched: the last one's result IS the return value, EAX = vtable pointer at the call; the dead
// ones get EAX = ref like the original). Globals: 0x006A8C64 (pointer, read twice: the original reloads it before the second 0x00424310 call).
// Verified in the function lab (tests/lab/ZHitmanActionRetrieveSniper_PackSniper.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov edx,vt ; mov eax,ref ; push eax ; call [edx+slotoff]       (the callee pops its 4 bytes)
__declspec(naked) uint32_t __stdcall PackSniper_Call300(void* /*obj*/, uint32_t /*vt*/, uint32_t /*ref*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [esp + 8]
        mov  eax, [esp + 12]
        push eax
        call dword ptr [edx + 0x300]
        ret  12
    }
}
__declspec(naked) uint32_t __stdcall PackSniper_Call4F0(void* /*obj*/, uint32_t /*vt*/, uint32_t /*ref*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [esp + 8]
        mov  eax, [esp + 12]
        push eax
        call dword ptr [edx + 0x4F0]
        ret  12
    }
}
// mov ecx,o ; mov eax,[ecx] ; push 0 ; push 0 ; call [eax+0x2AC]       (EAX = the vtable pointer at the call; the callee pops 8 bytes)
__declspec(naked) uint32_t __stdcall PackSniper_Call2AC(void* /*o*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push 0
        push 0
        call dword ptr [eax + 0x2AC]
        ret  4
    }
}
} // namespace

uint32_t __fastcall ZHitmanActionRetrieveSniper_PackSniper(void* self, void* /*edx*/) {
    void* const sys1 = h2::gp(0x006A8C64);
    const uint32_t a1 = h2::rd<uint32_t>(self, 0x08);
    void* const c1 = h2::rdp(self, 0x0C);
    const uint32_t vt1 = h2::rd<uint32_t>(c1, 0);
    const uint32_t ref1 = h2::callThis<uint32_t>(0x00424310, h2::rdp(sys1, 0x98), a1);
    PackSniper_Call300(h2::rdp(self, 0x0C), vt1, ref1);
    const uint32_t a2 = h2::rd<uint32_t>(self, 0x08);
    void* const sys2 = h2::gp(0x006A8C64);
    void* const c2 = h2::rdp(self, 0x10);
    const uint32_t vt2 = h2::rd<uint32_t>(c2, 0);
    const uint32_t ref2 = h2::callThis<uint32_t>(0x00424310, h2::rdp(sys2, 0x98), a2);
    PackSniper_Call4F0(h2::rdp(self, 0x10), vt2, ref2);
    return PackSniper_Call2AC(h2::rdp(self, 0x08));
}

} // namespace h2::impl
