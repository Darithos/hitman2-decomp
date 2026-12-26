// ZTrackLnkHM2If_addMethodDefinitions -- 0x00570480 -- tracklnk_hm2_if.cpp (ZTrackLnkHM2If::addMethodDefinitions): registers the 88 script method handlers of the HM2 track-link interface one after the
// other through 0x00570440 (registerCallMethod), stopping as soon as the flag byte a1+0xC reads 0, then clears the flag and finishes through the parent class's addMethodDefinitions 0x00584DB0.
//
//   uint32_t __thiscall ZTrackLnkHM2If_addMethodDefinitions(void* this, uint8_t* a1);   // RET 4; ECX = this (`mov edi,ecx`), one stack argument
//
//   for (h in kHandlers[0..87]) { if (a1[0xC] == 0) break; 0x00570440(ecx = this, h); }   // __thiscall RET 4 (appends h to the table [0x006B5968], count [0x006B5AD0]; reads ECX only when the table is full)
//   a1[0xC] = 0;  return 0x00584DB0(ecx = this, a1);                                    // __thiscall RET 4
//
// EAX: the original's EAX at the final call is a chain: the CALLER's EAX (entryEax) until the first registration, then the full result of 0x00570440 (both of its RET paths write all of EAX: `mov eax,[0x6B5AD0]; inc eax`
// or `mov eax,[0x006A8C88]`), with AL replaced by the flag byte each time it is re-read (`mov al,[esi+0xc]`); after the 88th registration the flag is not re-read. 0x00584DB0 is the same kind of function (it can hand the
// EAX it was entered with back through its own chain), so the final call goes through a naked thunk that enters it with that exact EAX (callee-EAX rule), and the function takes `entryEax` (the hook stub copies the
// caller's EAX into EDX). The first registration keeps the entry ECX (no `mov ecx,edi`): it is the same value as this.
// Written as a C++ loop over the handler table (script draft of the table from the capstone listing + hand review of every block: push h ; mov ecx,edi ; call 0x570440 ; mov al,[esi+0xc] ; test al,al ; je 0x570c52).
// Verified in the function lab (tests/lab/ZTrackLnkHM2If_addMethodDefinitions.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
const uint32_t kZTrackLnkHM2If_amd_Handlers[88] = {
    0x005713E0, 0x005710B0, 0x00571340, 0x00571370, 0x00571570, 0x00571450, 0x00571750, 0x00572920,
    0x005716F0, 0x00571730, 0x005717D0, 0x00571B10, 0x00571BE0, 0x005725C0, 0x00572930, 0x00574440,
    0x00572B70, 0x00574500, 0x00574800, 0x00574920, 0x00574A40, 0x00574AA0, 0x00574BF0, 0x00574B60,
    0x00574CA0, 0x00574FF0, 0x00575340, 0x005758E0, 0x00575E90, 0x0047E340, 0x005760E0, 0x00576150,
    0x00576290, 0x005762A0, 0x005762B0, 0x005781A0, 0x005763B0, 0x005765F0, 0x00576650, 0x00576760,
    0x00576780, 0x00576820, 0x00576870, 0x005769E0, 0x00576BF0, 0x00576EA0, 0x00578C10, 0x00576FB0,
    0x005770A0, 0x00577C10, 0x00577D70, 0x005770B0, 0x005771D0, 0x005772E0, 0x005774A0, 0x00577690,
    0x00577750, 0x005777B0, 0x00577820, 0x00577930, 0x00577A30, 0x00577AF0, 0x00577B50, 0x00571040,
    0x00577F20, 0x00578030, 0x00577F90, 0x005780A0, 0x00578120, 0x00578210, 0x00578230, 0x00570CB0,
    0x00570E70, 0x00570EF0, 0x005720F0, 0x00571E90, 0x00571C10, 0x00571C80, 0x00571D30, 0x00571DE0,
    0x00578250, 0x00578480, 0x005784B0, 0x00578540, 0x005767B0, 0x005786C0, 0x005787C0, 0x00578830,
};

// mov ecx, self ; mov eax, eaxIn ; push a1 ; call fn   -- 0x00584DB0 may return the EAX it was entered with.
__declspec(naked) uint32_t __stdcall ZTrackLnkHM2If_amd_CallEax(uintptr_t /*fn*/, void* /*self*/, uint32_t /*eaxIn*/, void* /*a1*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 16]
        call edx
        ret  16
    }
}
} // namespace

uint32_t __fastcall ZTrackLnkHM2If_addMethodDefinitions(void* self, uint32_t entryEax, uint8_t* a1) {
    uint32_t eax = entryEax;                                   // the EAX the original carries into the final call
    for (uint32_t h : kZTrackLnkHM2If_amd_Handlers) {
        const uint8_t flag = h2::rd<uint8_t>(a1, 0xC);        // mov al,[esi+0xc] (re-read after every registration)
        eax = (eax & 0xFFFFFF00u) | flag;
        if (flag == 0) break;
        eax = h2::callThis<uint32_t>(0x00570440, self, h);   // registerCallMethod: writes all of EAX
    }
    h2::wr<uint8_t>(a1, 0xC, 0);
    return ZTrackLnkHM2If_amd_CallEax(h2::resolveCall(0x00584DB0), self, eax, a1);
}

} // namespace h2::impl
