// ZHM2MovementStand_GetAnims -- 0x0052AF60 -- zhitman2movements.cpp (ZHM2MovementStand::GetAnims): look up the seven stand-movement animations by name (this->vf22(name), stored at +0x248 / +0x260 /
// +0x278 / +0x290 / +0x2A8 / +0x2C0 / +0x2D8), register each field with this->vf21(&field), run the base GetAnims (0x00458520) and configure the four blend slots of the embedded object at this+0x2F0.
//
//   uint32_t __thiscall ZHM2MovementStand_GetAnims(void* this);                // plain RET; EAX = the result of the last embedded vcall (callee-EAX: its entry EAX = the previous embedded call's result)
//
//   [+0x248] = vf22("Crawl_begin" 0x00690798);  [+0x260] = vf22("Crawl_end" 0x0069078C);  [+0x278] = vf22("Crouch_Ambient" 0x0069046C);  [+0x290] = vf22("Lean_Out_Left" 0x00685F78);
//   [+0x2A8] = vf22("Lean_Out_Right" 0x00685F68);  [+0x2C0] = vf22("LeanOut_Left_Shoot" 0x00690778);  [+0x2D8] = vf22("LeanOut_Right_Shoot" 0x00690764);      // [[this]+0x58], one argument
//   vf21(&[+0x248]) ... vf21(&[+0x2D8]) in the same order;                                                                                              // [[this]+0x54], one argument
//   0x00458520(this);                                                                                                                                    // __thiscall, plain RET, result ignored
//   e = this+0x2F0 (an embedded object): e->vf0(this+0x34, 0, 1.0f); e->vf0(this+0x4C, 1, 0.1f); e->vf0(this+0x64, 2, 0.1f); return e->vf0(this+0x94, 3, 0.2f);   // [[e]+0], three arguments (floats pushed as dwords)
//
// Callee-EAX: every vf22 result is stored AND the next vf22's entry EAX is the previous result (`mov edx,[esi]` calls) or the vtable pointer (`mov eax,[esi]` calls), and the final embedded call's result is
// the function's EAX, entered with the previous embedded call's result (calls 2 / 3 enter with `lea eax,[esi+0x4c / 0x64]`, call 1 with the vtable): all of these calls go through naked thunks that enter with the original's EAX; the lab mocks are naked pass-throughs.
// Receivers: this (slots 22 / 21, pops 4 / 4 from the pushes) and the embedded object (slot 0, pops 12). The slot-0 receiver is the embedded sub-object, not a destructor of `this`.
// Verified in the function lab (tests/lab/ZHM2MovementStand_GetAnims.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,eaxIn ; mov edx,[ecx] ; push a ; call [edx+slotOff]    (one stack argument)
__declspec(naked) uint32_t __stdcall GetAnims_CallV22(void* /*obj*/, uint32_t /*a*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 12]
        mov  edx, [ecx]
        push dword ptr [esp + 8]
        call dword ptr [edx + 58h]
        ret  12
    }
}
// embedded object: mov ecx,obj ; mov eax,eaxIn ; mov edx,[ecx] ; push f ; push idx ; push p ; call [edx]
__declspec(naked) uint32_t __stdcall GetAnims_CallEmb(void* /*obj*/, uint32_t /*p*/, uint32_t /*idx*/, uint32_t /*f*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 20]
        mov  edx, [ecx]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        call dword ptr [edx]
        ret  20
    }
}
} // namespace

uint32_t __fastcall ZHM2MovementStand_GetAnims(void* self, void* /*edx*/) {
    uint8_t* const me = static_cast<uint8_t*>(self);
    const uint32_t vt = h2::rd<uint32_t>(self, 0);
    uint32_t r;
    r = GetAnims_CallV22(self, 0x00690798u, vt);                                    // mov eax,[esi] ; call [eax+0x58]: EAX = vtable pointer
    h2::wr<uint32_t>(self, 0x248, r);
    r = GetAnims_CallV22(self, 0x0069078Cu, r);                                     // mov edx,[esi] ; call [edx+0x58]: EAX = previous result
    h2::wr<uint32_t>(self, 0x260, r);
    r = GetAnims_CallV22(self, 0x0069046Cu, h2::rd<uint32_t>(self, 0));
    h2::wr<uint32_t>(self, 0x278, r);
    r = GetAnims_CallV22(self, 0x00685F78u, r);
    h2::wr<uint32_t>(self, 0x290, r);
    r = GetAnims_CallV22(self, 0x00685F68u, h2::rd<uint32_t>(self, 0));
    h2::wr<uint32_t>(self, 0x2A8, r);
    r = GetAnims_CallV22(self, 0x00690778u, r);
    h2::wr<uint32_t>(self, 0x2C0, r);
    r = GetAnims_CallV22(self, 0x00690764u, h2::rd<uint32_t>(self, 0));
    h2::wr<uint32_t>(self, 0x2D8, r);
    h2::vcall<uint32_t>(self, 21, static_cast<void*>(me + 0x248));
    h2::vcall<uint32_t>(self, 21, static_cast<void*>(me + 0x260));
    h2::vcall<uint32_t>(self, 21, static_cast<void*>(me + 0x278));
    h2::vcall<uint32_t>(self, 21, static_cast<void*>(me + 0x290));
    h2::vcall<uint32_t>(self, 21, static_cast<void*>(me + 0x2A8));
    h2::vcall<uint32_t>(self, 21, static_cast<void*>(me + 0x2C0));
    h2::vcall<uint32_t>(self, 21, static_cast<void*>(me + 0x2D8));
    h2::callThis<uint32_t>(0x00458520, self);
    void* const emb = me + 0x2F0;
    GetAnims_CallEmb(emb, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(me + 0x34)), 0u, 0x3F800000u, h2::rd<uint32_t>(emb, 0));                // mov eax,[esi+0x2f0] (the vtable) ; call [eax]
    GetAnims_CallEmb(emb, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(me + 0x4C)), 1u, 0x3DCCCCCDu, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(me + 0x4C)));   // lea eax,[esi+0x4c]
    const uint32_t r3 = GetAnims_CallEmb(emb, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(me + 0x64)), 2u, 0x3DCCCCCDu, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(me + 0x64)));   // lea eax,[esi+0x64]
    return GetAnims_CallEmb(emb, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(me + 0x94)), 3u, 0x3E4CCCCDu, r3);                             // EAX = the previous call's result
}

} // namespace h2::impl
