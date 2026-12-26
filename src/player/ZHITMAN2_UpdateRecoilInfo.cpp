// ZHITMAN2_UpdateRecoilInfo -- 0x0051E7E0 -- ZHITMAN2::UpdateRecoilInfo(ZItem*) of zhitman2.cpp (PS2 name): when the item is of the kind 0x1007D2 (item.vf115, +0x1CC, one stack
// argument, AL = yes), looks its template (item.vf203, +0x32C, the ZItemWeapon template getter) up by name (template+4, "<NONAME>" 0x00684A94 when null) in the global recoil table
// at 0x0068EA68 (24-byte records: name pointer + five dwords, ended by a null name) with _strcmpi (0x00619070, __cdecl, 2 args) and copies the matching record into
// this+0x119A..this+0x11B1. With no match it calls item.vf195 (+0x30C, result unused) and sets defaults by the template's kind (template.vf196, +0x310): a jump table of 7 cases
// (0..1, 2..4, 5..6; anything else = the default) written as a switch.
//
//   uint32_t __thiscall ZHITMAN2_UpdateRecoilInfo(void* this, ZItem* item);   // RET 4
//   EAX: item.vf115's EAX when that is false (callee-EAX: preloaded with the item's vtable pointer like the original, `mov eax,[esi]`), the record's last dword
//   (table[i]+0x14) after a match, 0 on the default paths.
//
// Slots read from ZItemWeapon's vtable 0x00649388 (vf195 = 0x00476FD0 and vf203 = 0x00475C10 pop 0; the original pushes nothing for them). jump table -> switch.
// pad 0051E81F(1 byte, executed): the original's `nop` before the loop is not reproduced. Globals: the recoil table 0x0068EA68 (read only; the name dword of a record is read twice,
// once for the end test and once as the _strcmpi argument, as in the original). Verified in the function lab (tests/lab/ZHITMAN2_UpdateRecoilInfo.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// mov eax,[item] ; push 0x1007D2 ; mov ecx,item ; call [eax+0x1CC]   (EAX = the item's vtable pointer at the call)
__declspec(naked) uint32_t __stdcall ZHITMAN2_UpdateRecoilInfo_Kind(void* /*item*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push 0x1007d2
        call dword ptr [eax + 0x1cc]
        ret  4
    }
}
} // namespace

uint32_t __fastcall ZHITMAN2_UpdateRecoilInfo(void* self, void* /*edx*/, void* item) {
    const uint32_t kind = ZHITMAN2_UpdateRecoilInfo_Kind(item);
    if ((kind & 0xFFu) == 0) return kind;
    void* const tmpl = h2::vcall<void*>(item, 203);
    if (h2::g<uint32_t>(0x0068EA68) != 0) {
        uint32_t idx = 0;
        uintptr_t rec = 0x0068EA68;
        do {
            uint32_t name = h2::rd<uint32_t>(tmpl, 4);
            if (name == 0) name = 0x00684A94;
            if (h2::callCdecl<uint32_t>(0x00619070, name, h2::g<uint32_t>(rec)) == 0) {
                const uintptr_t r = 0x0068EA68 + idx * 24;
                h2::wr<uint32_t>(self, 0x119A, h2::g<uint32_t>(r));
                h2::wr<uint32_t>(self, 0x119E, h2::g<uint32_t>(r + 4));
                h2::wr<uint32_t>(self, 0x11A2, h2::g<uint32_t>(r + 8));
                h2::wr<uint32_t>(self, 0x11A6, h2::g<uint32_t>(r + 12));
                h2::wr<uint32_t>(self, 0x11AA, h2::g<uint32_t>(r + 16));
                const uint32_t last = h2::g<uint32_t>(r + 20);
                h2::wr<uint32_t>(self, 0x11AE, last);
                return last;
            }
            ++idx;
            rec += 24;
        } while (h2::g<uint32_t>(rec) != 0);
    }
    h2::vcall<uint32_t>(item, 195);
    switch (h2::vcall<uint32_t>(tmpl, 196)) {
        case 0:
        case 1:
            h2::wr<uint32_t>(self, 0x11A6, 0x3E99999Au);     // 0.3f
            h2::wr<uint32_t>(self, 0x11A2, 0x3F800000u);     // 1.0f
            break;
        case 2:
        case 3:
        case 4:
            h2::wr<uint32_t>(self, 0x11A2, 0x3F000000u);     // 0.5f
            h2::wr<uint32_t>(self, 0x11A6, 0x3D4CCCCDu);     // 0.05f
            break;
        case 5:
        case 6:
            h2::wr<uint32_t>(self, 0x11A6, 0x3E4CCCCDu);     // 0.2f
            h2::wr<uint32_t>(self, 0x11A2, 0x3F800000u);     // 1.0f
            break;
        default:
            break;
    }
    h2::wr<uint32_t>(self, 0x119E, 0u);
    h2::wr<uint32_t>(self, 0x119A, 0u);
    h2::wr<uint32_t>(self, 0x11AA, 0x3F4CCCCDu);             // 0.8f
    h2::wr<uint32_t>(self, 0x11AE, 1u);
    return 0;
}

} // namespace h2::impl
