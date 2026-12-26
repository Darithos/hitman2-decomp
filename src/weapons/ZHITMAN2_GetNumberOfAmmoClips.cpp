// ZHITMAN2_GetNumberOfAmmoClips -- 0x0051DB40 -- zhitman2.cpp: ZHITMAN2::GetNumberOfAmmoClips(ZItemWeapon* weapon): gets an inventory iterator
// (this->vf72(this, word [this+0xFAA], &iter), +0x120); when iter->vf5() (+0x14) is non-zero, the weapon's template (weapon->vf203, +0x32C) exists and
// tmpl->vf193() (+0x304) says so (AL), takes the ammo type tmpl->vf200(0) (+0x320) and walks the iterator (vf18(&ref) +0x48 first, vf20(&ref) +0x50
// next, until ref == 0): for the first ammo item (GeomRefToPtr(next) 0x00424330 on [g_pSysInterface+0x98]; obj->vf115(0x1007D8) +0x1CC, AL) whose
// obj->vf177() (+0x2C4) equals the ammo type: [this+0x118E] = obj->vf191() (+0x2FC, the round count); returns 1 when 0 < rounds < weapon->vf208()
// (+0x340, the clip size), else rounds / clip size (`cdq ; idiv`). 0 when nothing matches or a test fails.
//
//   int __thiscall ZHITMAN2::GetNumberOfAmmoClips(ZItemWeapon* weapon);   // RET 4
//
// EAX AT THE RET: all of EAX on every path: iter->vf5()'s 0 (tested with `test eax,eax`), weapon->vf203()'s 0, `xor eax,eax`, the result variable 0,
// 1, or the quotient. The original keeps its result variable in its own argument slot (writes own arg slot: `mov [esp+0x24],esi`; RET 4, callee-pop);
// a local here. pad 0x0051DBEF (1 byte `nop`, executed) is not reproduced.
// Convention from the asm: ECX = this, one stack argument, RET 4. Slots from data/vtables_raw.json: ZHITMAN2 72 = 0x0043E420 (RET 12); ZItemWeapon
// 203 = 0x00475C10 / 208 = 0x00476F20 (RET 0); ZItemTemplateWeapon 193 = 0x00475620 (RET 0), 200 = 0x00475650 (tail jump to 0x00424330, 1 arg: the
// PS2 twin's vf(0x324)(tmpl, 0) agrees); ZItemAmmo 115 = 0x0043E880 (RET 4), 177 = 0x004742F0 / 191 = 0x00478460 (RET 0); receiver unknown slots 5 /
// 18 / 20 of the iterator (0 / 1 / 1 args from the pushes; the PS2 twin's +0x18 / +0x4C / +0x54 calls have the same shape). Global 0x006A8C64
// (pointer, read once per loop pass).
// Verified in the function lab (tests/lab/ZHITMAN2_GetNumberOfAmmoClips.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZHITMAN2_GetNumberOfAmmoClips(void* self, void* /*edx*/, void* weapon) {
    void* iter = nullptr;
    h2::vcall<uint32_t>(self, 72, self, static_cast<uint32_t>(rd<uint16_t>(self, 0xFAA)), &iter);
    const uint32_t ok = h2::vcall<uint32_t>(iter, 5);
    if (ok == 0) return ok;
    void* tmpl = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::vcall<uint32_t>(weapon, 203)));
    if (tmpl == nullptr) return 0;
    if (static_cast<uint8_t>(h2::vcall<uint32_t>(tmpl, 193)) == 0) return 0;
    const uint32_t ammoType = h2::vcall<uint32_t>(tmpl, 200, 0u);
    const uint32_t result = 0;
    if (iter == nullptr) return result;
    // RefRun: the REFTAB iterator is 12 bytes (slot 18 0x005AE270 writes [it]=head [it+4]=0 [it+8]=1; docs/ENGINE_NOTES.md); the original reserves 12
    uint32_t ref[3];
    h2::vcall<uint32_t>(iter, 18, ref);
    uint32_t next = h2::vcall<uint32_t>(iter, 20, ref);
    while (ref[0] != 0) {
        void* obj = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x00424330, rdp(h2::gp(0x006A8C64), 0x98), next)));
        if (static_cast<uint8_t>(h2::vcall<uint32_t>(obj, 115, 0x1007D8u)) != 0 && h2::vcall<uint32_t>(obj, 177) == ammoType) {
            wr<uint32_t>(self, 0x118E, h2::vcall<uint32_t>(obj, 191));
            if (static_cast<int32_t>(h2::vcall<uint32_t>(obj, 191)) > 0) {
                const int32_t rounds = static_cast<int32_t>(h2::vcall<uint32_t>(obj, 191));
                if (rounds < static_cast<int32_t>(h2::vcall<uint32_t>(weapon, 208))) return 1;
            }
            const int32_t rounds = static_cast<int32_t>(h2::vcall<uint32_t>(obj, 191));
            const int32_t clip = static_cast<int32_t>(h2::vcall<uint32_t>(weapon, 208));
            return static_cast<uint32_t>(rounds / clip);
        }
        next = h2::vcall<uint32_t>(iter, 20, ref);
    }
    return result;
}

} // namespace h2::impl
