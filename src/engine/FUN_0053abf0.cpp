// FUN_0053abf0 -- 0x0053ABF0 -- guimain.cpp: shows the main GUI (mission screen) page: asks the engine object for a value (0x00422270 -> vf34(0x00688A04, &cell)) and sends it to the
// menu window [this+0x6E] (slot 71, string id 0x90A of 0x004206E0); shows the geometry of this[0x164] (vf50(0)); tells the sound object 0x00441300 about this[0x12A]; then, depending
// on this[0xC08] == 0, sets bit 1 (else bit 2) of the byte this[0xD69], copies this[0xBFC] (else this[0xC04]) into this[0xBF8] and sends two texts (ids 0x917 / 0x919, else 0x921 /
// 0x923, string 0x00691724) with this[0xBFC] / this[0xC04] (else swapped) and the ADDRESS of a frame flag byte (1 for the first, 0 for the second); then 0x005461E0(this+0xCDA),
// [this+0xC18]->vf48(0), [this+0xC1C]->vf141(), 0x0041D0A0(engine, 1), a last text (id 0x92C, string 0x00691660) with this[0xBF8] and the address of a zeroed frame cell, and when the
// window filled that cell: 0x00545BA0(this+0xCDA, GeomRefToPtr(*cell)).
//
//   uint32_t __thiscall FUN_0053abf0(void* this);   // plain RET, no stack argument (ECX read first)
//   EAX AT THE RET: 0 when the last cell is 0 (`mov eax,[esp+0x18] ; cmp eax,ebx ; jz`); else the result of 0x00545BA0 (callee-EAX: entered through a naked preload thunk with the
//   original's EAX at the call, the GeomRefToPtr result just pushed).
//
// Slot 141 (+0x234) of [this+0xC1C] is a candidate mixed-pop site (ZGateLightSpot pops 0 / ZOMNILIGHT pops 1): the object at this+0xC1C is a geometry (GeomRefToPtr of this[0xC10]
// in CGuiMain_Load) that FUN_00537e10 deactivates with vf142 and this function activates with vf141, both with no argument pushed; the only class family whose slots 141 AND 142
// both pop 0 and fit activate / deactivate is ZCAMERA (0x00435430 / 0x00435460; ZHM2OverlayCamera and the other cameras), and the original's stack balance requires pops 0
// (nothing is pushed and the epilogue relies on it). Written normally with a pop-0 call; receiver class taken as the ZCAMERA family (not proven from a constructor store).
// Calls: 0x00422270 (__thiscall on [sys+0x98], plain RET, writes EAX); 0x004206E0 (__thiscall on [sys+0x98], four arguments, RET 16); the window slot 71 (+0x11C): THREE
// arguments, the push made before 0x004206E0 (1, the flag address, the cell address) is its third argument (a nested call), pops 3 by the original's stack balance (receiver unknown
// slot 71); its vtable is read BEFORE 0x004206E0, the window pointer re-read after it except for the first message (`mov ecx,edi`), as in the original. 0x00424330 GeomRefToPtr
// (RET 4); 0x00441300 / 0x0041D0A0 (RET 4; results dead; entered with the original's EAX: this[0x12A] / the g_pSysInterface pointer); 0x005461E0 (__thiscall, plain RET);
// 0x00545BA0 (__thiscall RET 4). Virtual (receivers unknown, pops from the stack balance): engine-result slot 34 (2), geometry slot 50 (1), [this+0xC18] slot 48 (1).
// Globals: g_pSysInterface 0x006A8C64 (pointer, re-read before every use like the original, unchecked).
// Verified in the function lab (tests/lab/FUN_0053abf0.cpp). Not hooked.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// ECX = obj, EAX = eaxIn, one stack argument, call target (lab-resolvable direct callee)
__declspec(naked) uint32_t __stdcall FUN_0053abf0_CallEax1(uintptr_t /*target*/, void* /*obj*/, uint32_t /*eaxIn*/, uint32_t /*a*/) {
    __asm {
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 16]
        call dword ptr [esp + 8]
        ret  16
    }
}
void* FUN_0053abf0_Eng() { return h2::rdp(h2::gp(0x006A8C64), 0x98); }
// text message: vt read by the caller before 0x004206E0; the window pointer re-read after it
void FUN_0053abf0_Send(void* self, void* vt, uint32_t name, uint32_t id, uint32_t aOff, uint32_t third) {
    const uint32_t r = h2::callThis<uint32_t>(0x004206E0, FUN_0053abf0_Eng(), name, 0u, 0x00691548u, id);
    const uint32_t a = h2::rd<uint32_t>(self, aOff);
    void* const win = h2::rdp(self, 0x6E);
    h2::callThis<uint32_t>(h2::rd<uint32_t>(vt, 0x11C), win, a, r, third);
}
} // namespace

uint32_t __fastcall FUN_0053abf0(void* self, void* /*edx*/) {
    uint8_t* const p = (uint8_t*)self;
    uint32_t cell;      // frame+4
    uint32_t cell2;     // frame+8
    uint8_t flag;       // frame+3
    {
        void* const e = (void*)(uintptr_t)h2::callThis<uint32_t>(0x00422270, FUN_0053abf0_Eng());
        cell = 0;
        h2::vcall<uint32_t>(e, 34, 0x00688A04u, &cell);
    }
    {
        void* const sys = h2::gp(0x006A8C64);
        void* const win = h2::rdp(self, 0x6E);
        void* const vt = h2::rdp(win, 0);
        const uint32_t r = h2::callThis<uint32_t>(0x004206E0, h2::rdp(sys, 0x98), 0x0068DDE8u, 0u, 0x00691548u, 0x90Au);
        h2::callThis<uint32_t>(h2::rd<uint32_t>(vt, 0x11C), win, cell, r, 1u);
    }
    {
        const uint32_t ref = h2::rd<uint32_t>(self, 0x164);
        void* const g = (void*)(uintptr_t)h2::callThis<uint32_t>(0x00424330, FUN_0053abf0_Eng(), ref);
        if (g != nullptr) h2::vcall<uint32_t>(g, 50, 0u);
    }
    {
        void* const sys = h2::gp(0x006A8C64);
        const uint32_t a = h2::rd<uint32_t>(self, 0x12A);
        FUN_0053abf0_CallEax1(h2::resolveCall(0x00441300), h2::rdp(h2::rdp(sys, 0x98), 0xAD8), a, a);
    }
    {
        const uint32_t c08 = h2::rd<uint32_t>(self, 0xC08);
        void* const win = h2::rdp(self, 0x6E);
        const uint8_t d69 = h2::rd<uint8_t>(self, 0xD69);
        flag = 1;
        uint32_t first, second, id1, id2;
        if (c08 == 0) {
            h2::wr<uint8_t>(self, 0xD69, (uint8_t)(d69 | 2u));
            h2::wr<uint32_t>(self, 0xBF8, h2::rd<uint32_t>(self, 0xBFC));
            first = 0xBFC; second = 0xC04; id1 = 0x917; id2 = 0x919;
        } else {
            h2::wr<uint8_t>(self, 0xD69, (uint8_t)(d69 | 4u));
            h2::wr<uint32_t>(self, 0xBF8, h2::rd<uint32_t>(self, 0xC04));
            first = 0xC04; second = 0xBFC; id1 = 0x921; id2 = 0x923;
        }
        FUN_0053abf0_Send(self, h2::rdp(win, 0), 0x00691724u, id1, first, (uint32_t)(uintptr_t)&flag);
        void* const vt2 = h2::rdp(h2::rdp(self, 0x6E), 0);
        flag = 0;
        FUN_0053abf0_Send(self, vt2, 0x00691724u, id2, second, (uint32_t)(uintptr_t)&flag);
    }
    uint8_t* const sub = p + 0xCDA;
    h2::callThis<uint32_t>(0x005461E0, sub);
    h2::vcall<uint32_t>(h2::rdp(self, 0xC18), 48, 0u);
    h2::vcall<uint32_t>(h2::rdp(self, 0xC1C), 141);
    {
        void* const sys = h2::gp(0x006A8C64);
        FUN_0053abf0_CallEax1(h2::resolveCall(0x0041D0A0), h2::rdp(sys, 0x98), (uint32_t)(uintptr_t)sys, 1u);
    }
    {
        void* const vt = h2::rdp(h2::rdp(self, 0x6E), 0);
        cell2 = 0;
        FUN_0053abf0_Send(self, vt, 0x00691660u, 0x92Cu, 0xBF8, (uint32_t)(uintptr_t)&cell2);
    }
    if (cell2 == 0) return 0u;
    const uint32_t x = h2::callThis<uint32_t>(0x00424330, FUN_0053abf0_Eng(), h2::rd<uint32_t>((void*)(uintptr_t)cell2, 0));
    return FUN_0053abf0_CallEax1(h2::resolveCall(0x00545BA0), sub, x, x);
}

} // namespace h2::impl
