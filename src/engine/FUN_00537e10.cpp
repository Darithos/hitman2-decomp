// FUN_00537e10 -- 0x00537E10 -- guimain.cpp: resets the main GUI (mission screen) state: tells the sound object 0x00441300 about this[0x12E], sends the string
// 0x006915BC to [g_pSysInterface+0x1704] (vf27), 0x00539220(this, 0), sends two text messages to the menu window [this+0x6E] (slot 71: string ids 0x4B2 / 0x4B3 of 0x004206E0 with
// this[0xC04] / this[0xBFC], the frame cell `&cell` as third argument), clears bits 1 and 2 of the byte this[0xD69], 0x0053BFE0(this, 0); for the geometry of this[0x72]
// (GeomRefToPtr): its child (vf309, else vf308) is shown in the list [this+0xC28] (0x005633D0 / 0x005633B0) unless bit 2 of this[0xD6A] is set; clears that bit, resets the
// sub-object this+0xCDA (0x005462F0), [this+0xC18]->vf48(1), [this+0xC1C]->vf142(), asks the engine object for a value (0x00422270 -> vf34(0x00688A04, &cell2)), sends it as a third
// message (string id 0x4D3), shows the geometry of this[0x164] (vf50(1)) and last calls 0x0041D0A0(engine, 0).
//
//   uint32_t __thiscall FUN_00537e10(void* this);   // plain RET, no stack argument (ECX read first)
//   EAX AT THE RET: the result of 0x0041D0A0 (ECX = [g_pSysInterface+0x98], one argument 0, RET 4). 0x0041D0A0 can return with only AL written (`mov al,[ecx+0xB9C]` ... `je ret`),
//   so it is entered through a naked preload thunk with the original's EAX at the call (the g_pSysInterface pointer just loaded: `mov eax,[0x006A8C64]`).
//
// Calls: 0x00441300 (RET 4, reads no ECX itself; ECX = [[sys+0x98]+0xAD8]; entered with EAX = its argument like the original, its result is dead); 0x00539220 / 0x0053BFE0
// (__thiscall RET 4); 0x004206E0 (__thiscall on [sys+0x98], four arguments, RET 16); slot 71 (+0x11C) of [this+0x6E] takes THREE arguments: the first push before 0x004206E0
// (`&cell`, or 0 for the third message) is its third argument (a nested call), pops 3 by the original's stack balance; the window's vtable is read BEFORE 0x004206E0 and the window
// pointer re-read after it for the first two messages (not for the third: `mov ecx,edi`), as in the original. 0x00424330 GeomRefToPtr (__thiscall RET 4); 0x005633D0 / 0x005633B0
// (__thiscall tail jumps through [[ecx+0x621]]+0xC8 / +0xC0: 0 / 1 stack argument by the original's stack balance); 0x005462F0 (__thiscall, plain RET); 0x00422270 (plain RET).
// Virtual calls (receivers unknown, pops from the original's stack balance): [sys+0x1704] slot 27 (1), window slot 71 (3), geometry slots 309 / 308 (0), child slot 115 (1, AL
// tested), [this+0xC18] slot 48 (1), [this+0xC1C] slot 142 (0), engine-result slot 34 (2), geometry slot 50 (1). No virtual result reaches EAX.
// Globals: g_pSysInterface 0x006A8C64 (pointer, re-read 9 times like the original, unchecked).
// Verified in the function lab (tests/lab/FUN_00537e10.cpp). Not hooked.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// ECX = obj, EAX = eaxIn, one stack argument, call target (lab-resolvable direct callee)
__declspec(naked) uint32_t __stdcall FUN_00537e10_CallEax1(uintptr_t /*target*/, void* /*obj*/, uint32_t /*eaxIn*/, uint32_t /*a*/) {
    __asm {
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 16]
        call dword ptr [esp + 8]
        ret  16
    }
}
void* FUN_00537e10_Eng() { return h2::rdp(h2::gp(0x006A8C64), 0x98); }
} // namespace

uint32_t __fastcall FUN_00537e10(void* self, void* /*edx*/) {
    uint8_t* const p = (uint8_t*)self;
    uint32_t cell2;   // frame+0
    uint32_t cell;    // frame+4
    {
        void* const sys = h2::gp(0x006A8C64);
        const uint32_t a = h2::rd<uint32_t>(self, 0x12E);
        FUN_00537e10_CallEax1(h2::resolveCall(0x00441300), h2::rdp(h2::rdp(sys, 0x98), 0xAD8), a, a);
    }
    h2::vcall<uint32_t>(h2::rdp(h2::gp(0x006A8C64), 0x1704), 27, 0x006915BCu);
    h2::callThis<uint32_t>(0x00539220, self, 0u);
    {
        void* const sys = h2::gp(0x006A8C64);
        void* const vt = h2::rdp(h2::rdp(self, 0x6E), 0);
        const uint32_t r = h2::callThis<uint32_t>(0x004206E0, h2::rdp(sys, 0x98), 0x00691638u, 0u, 0x00691548u, 0x4B2u);
        void* const win = h2::rdp(self, 0x6E);
        h2::callThis<uint32_t>(h2::rd<uint32_t>(vt, 0x11C), win, h2::rd<uint32_t>(self, 0xC04), r, &cell);
    }
    {
        void* const vt = h2::rdp(h2::rdp(self, 0x6E), 0);
        const uint32_t r = h2::callThis<uint32_t>(0x004206E0, FUN_00537e10_Eng(), 0x00691638u, 0u, 0x00691548u, 0x4B3u);
        const uint32_t a = h2::rd<uint32_t>(self, 0xBFC);
        void* const win = h2::rdp(self, 0x6E);
        h2::callThis<uint32_t>(h2::rd<uint32_t>(vt, 0x11C), win, a, r, &cell);
    }
    h2::wr<uint8_t>(self, 0xD69, (uint8_t)(h2::rd<uint8_t>(self, 0xD69) & 0xF9u));
    h2::callThis<uint32_t>(0x0053BFE0, self, 0u);
    {
        const uint32_t ref = h2::rd<uint32_t>(self, 0x72);
        void* const geom = (void*)(uintptr_t)h2::callThis<uint32_t>(0x00424330, FUN_00537e10_Eng(), ref);
        if (geom != nullptr) {
            void* child = h2::vcall<void*>(geom, 309);
            if (child == nullptr) child = h2::vcall<void*>(geom, 308);
            if (child != nullptr) {
                const uint8_t shown = (uint8_t)h2::vcall<uint32_t>(child, 115, 0x001007D2u);
                if ((h2::rd<uint8_t>(self, 0xD6A) & 4u) == 0) {
                    if (shown == 0) h2::callThis<uint32_t>(0x005633D0, h2::rdp(self, 0xC28));
                    h2::callThis<uint32_t>(0x005633B0, h2::rdp(self, 0xC28), child);
                }
            }
        }
    }
    h2::wr<uint8_t>(self, 0xD6A, (uint8_t)(h2::rd<uint8_t>(self, 0xD6A) & 0xFBu));
    h2::callThis<uint32_t>(0x005462F0, p + 0xCDA);
    h2::vcall<uint32_t>(h2::rdp(self, 0xC18), 48, 1u);
    h2::vcall<uint32_t>(h2::rdp(self, 0xC1C), 142);
    {
        void* const e = (void*)(uintptr_t)h2::callThis<uint32_t>(0x00422270, FUN_00537e10_Eng());
        cell2 = 0;
        h2::vcall<uint32_t>(e, 34, 0x00688A04u, &cell2);
    }
    {
        void* const sys = h2::gp(0x006A8C64);
        void* const win = h2::rdp(self, 0x6E);
        void* const vt = h2::rdp(win, 0);
        const uint32_t r = h2::callThis<uint32_t>(0x004206E0, h2::rdp(sys, 0x98), 0x0068DDE8u, 0u, 0x00691548u, 0x4D3u);
        h2::callThis<uint32_t>(h2::rd<uint32_t>(vt, 0x11C), win, cell2, r, 0u);
    }
    {
        const uint32_t ref = h2::rd<uint32_t>(self, 0x164);
        void* const g = (void*)(uintptr_t)h2::callThis<uint32_t>(0x00424330, FUN_00537e10_Eng(), ref);
        if (g != nullptr) h2::vcall<uint32_t>(g, 50, 1u);
    }
    void* const sys = h2::gp(0x006A8C64);
    return FUN_00537e10_CallEax1(h2::resolveCall(0x0041D0A0), h2::rdp(sys, 0x98), (uint32_t)(uintptr_t)sys, 0u);
}

} // namespace h2::impl
