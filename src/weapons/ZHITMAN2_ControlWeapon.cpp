// ZHITMAN2_ControlWeapon -- 0x0051C7A0 -- zhitman2.cpp: ZHITMAN2::ControlWeapon(): per frame, drives the item in Hitman's hands.
//   item = this->vf309() (+0x4D4, the active item; nothing to do without one); same = (item == this->vf309()); tmpl = item->vf177() (+0x2C4);
//   when item->vf115(0x1007D2) (+0x1CC, "is a weapon"): weapon = item, wt = item->vf203() (+0x32C, its ZItemTemplateWeapon) and, when
//   wt->vf194() (+0x308) and [this+0x1182] > 0, item->vf206() (+0x338). Then ControlCrosshair 0x0051C360(weapon, wt) and
//   ControlSpecialItems 0x0051CD00(item, tmpl, weapon, wt) (stops when it returns AL != 0), item->vf115(0x1007D2) again (stops when not a weapon);
//   other = this->vf310() (+0x4D8). Unless this->vf239(-1) (+0x3BC): UpdateRecoilInfo 0x0051E7E0(item) when the weapon changed ([this+0x11B3]),
//   ReloadWeapon 0x0051D6D0(weapon) (and [this+0x1176] = 0, and ReloadWeapon(other) when other is the same kind and loadable) when wt->vf193 / vf194
//   (+0x304 / +0x308) and ([this+0x1182] > 0 or the byte [[g_pSysInterface+0x98]+0xB98]). Then, with this->vf239(-1): ZTARGET::IsEnabled(this+0x293)
//   0x0046FE10 -> this->vf291(1.0f, TIMETYPE{0,0,0,-1}) (+0x48C, five dwords); otherwise UseWeapon 0x0051D880(weapon) when [this+0x1170], else the
//   fire / aim logic on [this+0xD7A] (fire time), [this+0x11F0] (fire mode 1), weapon / other ->vf170() == 3 -> ->vf171(0, 0) (+0x2A8 / +0x2AC),
//   [g_pSysInterface+0x38] (now) against [this+0xD7A] + 0x800, this->vf239(0x1000000A / 0xA), SetFireAimPos 0x0051CBE0, or the aim vf291 and
//   [this+0xD7A] = 0; finally [this+0x1175] = 0 when [this+0xD7A] + 0xC00 < now, and UpdateWeaponInfo 0x0051DCC0(weapon) when there is a weapon.
//
//   void __thiscall ZHITMAN2::ControlWeapon();   // plain RET, no stack argument
//
// EAX AT THE RET (R1, callee-EAX rule): never set by the function as a whole: it is the EAX of the last call (0 when vf309 returns no item; the
// result of 0x0051CD00, of item->vf115, of 0x0051DCC0, of vf291, of 0x0046FE10 whose AL lands over the EAX of this->vf239), or the computed
// [this+0xD7A] + 0xC00 with AL = the byte [this+0x1175]. Several callees write only AL (0x0046FE10 `mov al,[ecx]`; ZItemTemplateWeapon slots
// 193 / 194 = 0x00475620 / 0x00475610 `mov al,[ecx+0xE1/0xE0]`; this->vf239 0x004709E0 is a known partial-EAX callee), so the function tracks
// the original's EAX in `eax` and makes EVERY call through a naked preload thunk (CW51_Call0..5) that enters the callee with that EAX and hands
// back the callee's full EAX; the AL-only writes of the original (`mov al,[esp+0x13]`, `mov al,[ecx+0xB98]`, `mov al,[esi+0x1170]`,
// `mov al,[esi+0x1175]`) are done on `eax` too.
// Convention from the asm: ECX = this (moved to ESI), no stack argument, plain RET; only caller ZHITMAN2::ControlHands 0x0051C470 (call at
// 0x0051C55A, ignores EAX). Slots from ZHITMAN2's vtable 0x00658B60 (data/vtables_raw.json): 309 = 0x00481070, 310 = 0x004810B0 (RET 0),
// 239 = 0x004709E0 (1 arg), 291 = 0x0051F620 (five dwords: a float and a 16-byte TIMETYPE by value). Item slots read in ZItemWeapon 0x00649388 /
// ZHM2ItemWeapon 0x00656E68 (115: 1 arg; 177 / 203 / 206 / 170: 0 args; 171: 2 args); template slots 193 / 194 in ZItemTemplateWeapon 0x00649000 /
// ZHM2ItemTemplateWeapon 0x00656AE0 (0 args). Each call pops exactly the dwords pushed right before it (the frame's later ESP-relative reads of the
// locals [esp+0x14] / [esp+0x18] / [esp+0x1C] depend on it); no leftover push. Direct callees (thiscall, RET n from their code): 0x0051C360 (8),
// 0x0051CD00 (16), 0x0051E7E0 / 0x0051D6D0 / 0x0051D880 / 0x0051DCC0 (4), 0x0051CBE0 / 0x0046FE10 (0). Global 0x006A8C64 (pointer) read three times
// (re-read each time like the original). The `this+0xD7A != &local` self-assignment test of the inlined TIMETYPE copy at 0x0051CAA6 is always
// true for a stack local and is not reproduced as a compare.
// Verified in the function lab (tests/lab/ZHITMAN2_ControlWeapon.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// Preload thunks: ECX = obj, EAX = eaxIn (passed in EDX), call fn with the given stack args (the callee pops them), return the callee's full EAX.
__declspec(naked) uint32_t __fastcall CW51_Call0(void* /*obj*/, uint32_t /*eaxIn*/, uint32_t /*fn*/) {
    __asm {
        mov  eax, edx
        call dword ptr [esp + 4]
        ret  4
    }
}
__declspec(naked) uint32_t __fastcall CW51_Call1(void* /*obj*/, uint32_t /*eaxIn*/, uint32_t /*fn*/, uint32_t /*a1*/) {
    __asm {
        mov  eax, edx
        push dword ptr [esp + 8]
        call dword ptr [esp + 8]
        ret  8
    }
}
__declspec(naked) uint32_t __fastcall CW51_Call2(void* /*obj*/, uint32_t /*eaxIn*/, uint32_t /*fn*/, uint32_t /*a1*/, uint32_t /*a2*/) {
    __asm {
        mov  eax, edx
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        call dword ptr [esp + 12]
        ret  12
    }
}
__declspec(naked) uint32_t __fastcall CW51_Call4(void* /*obj*/, uint32_t /*eaxIn*/, uint32_t /*fn*/, uint32_t /*a1*/, uint32_t /*a2*/, uint32_t /*a3*/,
                                                 uint32_t /*a4*/) {
    __asm {
        mov  eax, edx
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        call dword ptr [esp + 20]
        ret  20
    }
}
__declspec(naked) uint32_t __fastcall CW51_Call5(void* /*obj*/, uint32_t /*eaxIn*/, uint32_t /*fn*/, uint32_t /*a1*/, uint32_t /*a2*/, uint32_t /*a3*/,
                                                 uint32_t /*a4*/, uint32_t /*a5*/) {
    __asm {
        mov  eax, edx
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        call dword ptr [esp + 24]
        ret  24
    }
}
// the vtable pointer of obj (what the original has in EAX after `mov eax,[obj]`) and the target of its slot at byte offset off
inline uint32_t CW51_Vt(const void* obj) { return h2::rd<uint32_t>(obj, 0); }
inline uint32_t CW51_Fn(const void* obj, uint32_t off) { return h2::rd<uint32_t>(h2::rdp(obj, 0), off); }
inline uint32_t CW51_Dir(uintptr_t addr) { return static_cast<uint32_t>(h2::resolveCall(addr)); }
inline uint32_t CW51_Al(uint32_t eax, uint8_t al) { return (eax & 0xFFFFFF00u) | al; }
} // namespace

uint32_t __fastcall ZHITMAN2_ControlWeapon(void* self, void* /*edx*/) {
    uint8_t* const t = static_cast<uint8_t*>(self);
    void* weapon = nullptr;   // [esp+0x14] (EBX from 0x0051C882 on)
    void* wt = nullptr;       // [esp+0x18] the weapon's template

    uint32_t eax = CW51_Call0(t, CW51_Vt(t), CW51_Fn(t, 0x4D4));                   // vf309: the active item
    void* const item = reinterpret_cast<void*>(static_cast<uintptr_t>(eax));      // EDI
    if (!item) return eax;
    eax = CW51_Call0(t, eax, CW51_Fn(t, 0x4D4));
    const uint8_t same = (item == reinterpret_cast<void*>(static_cast<uintptr_t>(eax))) ? 1 : 0;   // [esp+0x13]
    const uint32_t tmpl = CW51_Call0(item, CW51_Vt(item), CW51_Fn(item, 0x2C4));  // [esp+0x1C]
    eax = CW51_Call1(item, tmpl, CW51_Fn(item, 0x1CC), 0x1007D2u);
    if (static_cast<uint8_t>(eax)) {
        weapon = item;
        eax = CW51_Call0(item, CW51_Vt(item), CW51_Fn(item, 0x32C));
        wt = reinterpret_cast<void*>(static_cast<uintptr_t>(eax));
        eax = CW51_Call0(wt, eax, CW51_Fn(wt, 0x308));
        if (static_cast<uint8_t>(eax)) {
            eax = h2::rd<uint32_t>(t, 0x1182);
            if (static_cast<int32_t>(eax) > 0) eax = CW51_Call0(item, CW51_Vt(item), CW51_Fn(item, 0x338));
        }
    }
    const uint32_t uWeapon = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(weapon));
    const uint32_t uWt = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(wt));
    eax = CW51_Call2(t, eax, CW51_Dir(0x0051C360), uWeapon, uWt);                                     // ControlCrosshair
    eax = CW51_Call4(t, eax, CW51_Dir(0x0051CD00), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(item)), tmpl, uWeapon, uWt);   // ControlSpecialItems
    if (static_cast<uint8_t>(eax)) return eax;
    eax = CW51_Call1(item, eax, CW51_Fn(item, 0x1CC), 0x1007D2u);
    if (!static_cast<uint8_t>(eax)) return eax;
    eax = CW51_Call0(t, CW51_Vt(t), CW51_Fn(t, 0x4D8));                            // vf310: the other weapon (EBP)
    void* const other = reinterpret_cast<void*>(static_cast<uintptr_t>(eax));
    eax = CW51_Call1(t, eax, CW51_Fn(t, 0x3BC), 0xFFFFFFFFu);

    if (!static_cast<uint8_t>(eax) && weapon) {
        eax = CW51_Al(eax, same);
        if (same && h2::rd<uint32_t>(t, 0x11B3) != uWeapon) {
            h2::wr<uint32_t>(t, 0x11B3, uWeapon);
            eax = CW51_Call1(t, eax, CW51_Dir(0x0051E7E0), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(item)));   // UpdateRecoilInfo
        }
        if (wt) {
            eax = CW51_Call0(wt, CW51_Vt(wt), CW51_Fn(wt, 0x304));
            if (static_cast<uint8_t>(eax)) {
                eax = CW51_Call0(wt, eax, CW51_Fn(wt, 0x308));
                if (static_cast<uint8_t>(eax)) {
                    eax = h2::rd<uint32_t>(t, 0x1182);
                    bool reload = static_cast<int32_t>(eax) > 0;
                    if (!reload) {
                        eax = h2::g<uint32_t>(0x006A8C64);
                        void* const eng = h2::rdp(reinterpret_cast<void*>(static_cast<uintptr_t>(eax)), 0x98);
                        eax = CW51_Al(eax, h2::rd<uint8_t>(eng, 0xB98));
                        reload = static_cast<uint8_t>(eax) != 0;
                    }
                    if (reload) {
                        eax = CW51_Call1(t, eax, CW51_Dir(0x0051D6D0), uWeapon);                 // ReloadWeapon(weapon)
                        h2::wr<uint8_t>(t, 0x1176, 0);
                        if (other) {
                            eax = CW51_Call0(other, eax, CW51_Fn(other, 0x2C4));
                            const uint32_t kindOther = eax;
                            eax = CW51_Call0(weapon, CW51_Vt(weapon), CW51_Fn(weapon, 0x2C4));
                            if (kindOther == eax) {
                                eax = CW51_Call0(other, eax, CW51_Fn(other, 0x32C));
                                void* const ot = reinterpret_cast<void*>(static_cast<uintptr_t>(eax));   // [esp+0x1C]
                                if (ot) {
                                    eax = CW51_Call0(ot, eax, CW51_Fn(ot, 0x304));
                                    if (static_cast<uint8_t>(eax)) {
                                        eax = CW51_Call0(ot, CW51_Vt(ot), CW51_Fn(ot, 0x308));
                                        if (static_cast<uint8_t>(eax))
                                            eax = CW51_Call1(t, eax, CW51_Dir(0x0051D6D0), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(other)));
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    // this->vf291(1.0f, TIMETYPE{0, 0, 0, -1}) when ZTARGET::IsEnabled(this+0x293) (0x0046FE10); EAX = its result (or IsEnabled's when off).
    auto aimIfEnabled = [&]() {
        eax = CW51_Call0(t + 0x293, eax, CW51_Dir(0x0046FE10));
        if (static_cast<uint8_t>(eax))
            eax = CW51_Call5(t, 0u, CW51_Fn(t, 0x48C), 0x3F800000u, 0u, 0u, 0u, 0xFFFFFFFFu);
    };
    // weapon / other ->vf170() == 3 -> ->vf171(0, 0); `preloadVt` = the original loads the vtable into EAX (`mov eax,[obj]`) before the call.
    auto stopBurst = [&](void* obj, bool preloadVt170, bool preloadVt171) {
        eax = CW51_Call0(obj, preloadVt170 ? CW51_Vt(obj) : eax, CW51_Fn(obj, 0x2A8));
        if (eax == 3u) eax = CW51_Call2(obj, preloadVt171 ? CW51_Vt(obj) : eax, CW51_Fn(obj, 0x2AC), 0u, 0u);
    };

    eax = CW51_Call1(t, eax, CW51_Fn(t, 0x3BC), 0xFFFFFFFFu);
    if (static_cast<uint8_t>(eax)) {
        aimIfEnabled();                                                               // 0x0051CB85
    } else {
        eax = CW51_Al(eax, h2::rd<uint8_t>(t, 0x1170));
        if (static_cast<uint8_t>(eax)) {
            if (weapon) eax = CW51_Call1(t, eax, CW51_Dir(0x0051D880), uWeapon);      // UseWeapon
        } else if (weapon) {
            eax = CW51_Call0(wt, CW51_Vt(wt), CW51_Fn(wt, 0x308));
            if (!static_cast<uint8_t>(eax)) {
                aimIfEnabled();                                                       // 0x0051CB1E
            } else {
                const uint32_t fireTime = h2::rd<uint32_t>(t, 0xD7A);
                const uint32_t mode = h2::rd<uint32_t>(t, 0x11F0);
                eax = 1;
                if (fireTime != 0 && mode != 1u) {
                    // 0x0051C9D8: firing in a mode other than 1
                    stopBurst(weapon, false, true);
                    if (other) stopBurst(other, false, true);
                    const uint32_t until = h2::rd<uint32_t>(t, 0xD7A) + 0x800u;
                    const uint32_t now = h2::rd<uint32_t>(h2::gp(0x006A8C64), 0x38);
                    eax = now;
                    bool setAim = false;
                    if (static_cast<int32_t>(until) > static_cast<int32_t>(now)) {
                        eax = CW51_Call1(t, CW51_Vt(t), CW51_Fn(t, 0x3BC), 0x1000000Au);
                        if (!static_cast<uint8_t>(eax)) setAim = true;
                        else {
                            eax = CW51_Call1(t, eax, CW51_Fn(t, 0x3BC), 0xAu);
                            setAim = static_cast<uint8_t>(eax) != 0;
                        }
                    }
                    if (setAim) {
                        eax = CW51_Call0(t, eax, CW51_Dir(0x0051CBE0));                // SetFireAimPos
                    } else {
                        aimIfEnabled();
                        h2::wr<uint32_t>(t, 0xD7A, 0);                                // fire time = TIMETYPE(0)
                    }
                } else if (mode == 1u) {
                    // 0x0051CAC1: fire mode 1
                    eax = CW51_Call1(t, eax, CW51_Fn(t, 0x3BC), 0xFFFFFFFFu);
                    if (!static_cast<uint8_t>(eax)) {
                        stopBurst(weapon, true, false);
                        if (other) stopBurst(other, true, false);
                        eax = CW51_Call0(t, eax, CW51_Dir(0x0051CBE0));                // SetFireAimPos
                    }
                }
            }
        }
        // 0x0051CB5A
        eax = h2::rd<uint32_t>(t, 0xD7A) + 0xC00u;
        if (static_cast<int32_t>(eax) < static_cast<int32_t>(h2::rd<uint32_t>(h2::gp(0x006A8C64), 0x38))) {
            eax = CW51_Al(eax, h2::rd<uint8_t>(t, 0x1175));
            if (static_cast<uint8_t>(eax)) h2::wr<uint8_t>(t, 0x1175, 0);
        }
    }
    if (weapon) eax = CW51_Call1(t, eax, CW51_Dir(0x0051DCC0), uWeapon);              // UpdateWeaponInfo
    return eax;
}

} // namespace h2::impl
