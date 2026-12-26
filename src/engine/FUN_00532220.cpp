// FUN_00532220 -- 0x00532220 -- (source module given as inline:sysmemnew.h): virtual method (entry 11 of vtable 0x00659D10, xref 0x00659D3C; the class is not named in
// data/classes.json; no direct caller). Per-frame update of an object that toggles between two buffers:
//   if (this+0x7A != 1.0f (raw dword compare)) { 0x0054C590(this) (thiscall plain RET); this->slot22(0x10) }
//   if (this+0x248) { EAX0 = 0x00533080(this) (thiscall plain RET) }
//   else {
//     M = [g_pSysInterface+0x1704];
//     if (M->slot14(0x00690D6C, 0) (AL)) {                                        // a key-state query by name
//       lim = [this+0x22C]->slot217();                                           // no argument
//       E = 0x00422270([g_pSysInterface+0x98]) (`lea eax,[ecx+0x1C4B] ; ret`); v = 0; E->slot34(0x00684EB4, &v); if (v) lim = 0x22F;
//       W = [this+0x22C]; if (ftol(W->[0xB8]) + ftol(W->[0xB4]) < lim - 1 (signed)) 0x005337E0(this, 1) (thiscall RET 4)
//     }
//     M = [g_pSysInterface+0x1704] (re-read);
//     if (M->slot14(0x00690D60, 0) (AL)) { if (ftol([this+0x22C]->[0xB8]) > 0) 0x005337E0(this, -1) }
//     copy [this+0x240] bytes from [[g_pSysInterface+0x1704]+0x1324] to [this+0x238] (byte this+0x278 != 0) or [this+0x23C] (== 0): `rep movsd` + `rep movsb`, forward
//     EAX0 = the 0x1704 pointer (byte != 0) / the byte count (byte == 0), as the original's registers leave it
//   }
//   b = [this+0x278] (re-read after the copy); [this+0x278] = (b == 0); return (EAX0 & 0xFFFFFF00) | b;
//
//   uint32_t __thiscall FUN_00532220(void* this);   // plain RET, no stack argument (callers: the vtable slot only)
//   EAX AT THE RET: AL = the old byte this+0x278, bits 8..31 from EAX0 above (the 0x00533080 result: that callee is entered with EAX = [this+0x248] like the original,
//   through the naked preload thunk, so a path that leaves EAX untouched hands the same value back).
//
// x87: ftol (0x005A145C, plain RET) takes its input in ST0: the `fld dword ptr [..]` + call stay x87 in the naked helper FUN_00532220_Ftol (the original's instructions);
// the integer sum and the signed compare are C++.
// Virtual calls: slot 22 of this (vtable 0x00659D10 family, 1 argument: the audit's exact set {1}); M's slot 14 pops 2 and [this+0x22C]'s slot 217 pops 0: the receiver classes are
// not named by the code (receiver unknown slot 217: the audit's candidates ZItemWeapon {0} vs ZItemContainer {2}); the original balances only if slot 14 pops both of its pushes
// (the second slot-14 call at 0x005322FE is followed by nothing that could consume a leftover before the RET), so slot 217 pops 0 for every receiver that reaches it; E's slot 34 pops 2
// (the out value is read back at the same [esp+0xC]). Global g_pSysInterface 0x006A8C64 read five times (each read as in the original).
// Size 369. Verified in the function lab (tests/lab/FUN_00532220.cpp) at FNLAB_PC=24 and 53. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
uint32_t FUN_00532220_tgt;
uintptr_t __cdecl H_Resolve_FUN_00532220(uintptr_t a) { return h2::resolveCall(a); }
// __stdcall(addr): resolves a (lab-mockable) original address into FUN_00532220_tgt; EVERY register is preserved, the x87 stack untouched.
__declspec(naked) void __stdcall FUN_00532220_Resolve(uintptr_t /*a*/) {
    __asm {
        pushad
        push dword ptr [esp + 36]
        call H_Resolve_FUN_00532220
        add  esp, 4
        mov  dword ptr [FUN_00532220_tgt], eax
        popad
        ret  4
    }
}
// __fastcall(p): `fld dword ptr [p] ; call 0x005A145C` (float-to-int64 helper, ST0 input, EDX:EAX result); returns EAX.
__declspec(naked) uint32_t __fastcall FUN_00532220_Ftol(const void* /*p*/) {
    __asm {
        fld  dword ptr [ecx]
        push 0x005A145C
        call FUN_00532220_Resolve
        call dword ptr [FUN_00532220_tgt]
        ret
    }
}
// __fastcall(self, eax0): 0x00533080(self) entered with EAX = eax0 (the original's EAX at the call: [this+0x248]); returns that callee's EAX as it leaves it.
__declspec(naked) uint32_t __fastcall FUN_00532220_Call3080(void* /*self*/, uint32_t /*eax0*/) {
    __asm {
        mov  eax, edx
        push 0x00533080
        call FUN_00532220_Resolve
        call dword ptr [FUN_00532220_tgt]
        ret
    }
}
} // namespace

uint32_t __fastcall FUN_00532220(void* self, void* /*edx*/) {
    if (h2::rd<uint32_t>(self, 0x7A) != 0x3F800000u) {
        h2::callThis<uint32_t>(0x0054C590, self);
        h2::vcall<uint32_t>(self, 22, 0x10u);
    }
    uint32_t eax0;
    const uint32_t pending = h2::rd<uint32_t>(self, 0x248);
    if (pending != 0) {
        eax0 = FUN_00532220_Call3080(self, pending);
    } else {
        void* m = h2::rdp(h2::gp(0x006A8C64), 0x1704);
        if ((h2::vcall<uint32_t>(m, 14, 0x00690D6Cu, 0u) & 0xFFu) != 0) {
            int32_t lim = (int32_t)h2::vcall<uint32_t>(h2::rdp(self, 0x22C), 217);
            void* e = (void*)(uintptr_t)h2::callThis<uint32_t>(0x00422270, h2::rdp(h2::gp(0x006A8C64), 0x98));
            uint32_t v = 0;
            h2::vcall<uint32_t>(e, 34, 0x00684EB4u, &v);
            if (v != 0) lim = 0x22F;
            const uint8_t* w = static_cast<const uint8_t*>(h2::rdp(self, 0x22C));
            const int32_t a = (int32_t)FUN_00532220_Ftol(w + 0xB8);
            const int32_t b = (int32_t)FUN_00532220_Ftol(w + 0xB4);
            if ((int32_t)((uint32_t)a + (uint32_t)b) < (int32_t)((uint32_t)lim - 1u)) h2::callThis<uint32_t>(0x005337E0, self, 1u);
        }
        m = h2::rdp(h2::gp(0x006A8C64), 0x1704);
        if ((h2::vcall<uint32_t>(m, 14, 0x00690D60u, 0u) & 0xFFu) != 0) {
            const uint8_t* w = static_cast<const uint8_t*>(h2::rdp(self, 0x22C));
            if ((int32_t)FUN_00532220_Ftol(w + 0xB8) > 0) h2::callThis<uint32_t>(0x005337E0, self, 0xFFFFFFFFu);
        }
        const uint8_t sel = h2::rd<uint8_t>(self, 0x278);
        const uint32_t n = h2::rd<uint32_t>(self, 0x240);
        void* const m2 = h2::rdp(h2::gp(0x006A8C64), 0x1704);
        const uint8_t* src = static_cast<const uint8_t*>(h2::rdp(m2, 0x1324));
        uint8_t* dst = static_cast<uint8_t*>(h2::rdp(self, sel ? 0x238 : 0x23C));
        for (uint32_t i = 0; i < n / 4; ++i) h2::wr<uint32_t>(dst, 4 * i, h2::rd<uint32_t>(src, 4 * i));   // rep movsd (forward)
        for (uint32_t i = n & ~3u; i < n; ++i) h2::wr<uint8_t>(dst, i, h2::rd<uint8_t>(src, i));           // rep movsb
        eax0 = sel ? (uint32_t)(uintptr_t)m2 : n;
    }
    const uint8_t b = h2::rd<uint8_t>(self, 0x278);
    h2::wr<uint8_t>(self, 0x278, (uint8_t)(b == 0));
    return (eax0 & 0xFFFFFF00u) | b;
}

} // namespace h2::impl
