// ZTRACKLNKHM2 vtable slot 272 -- 0x0050C270 -- picks a constant (a pointer into .data: a name/sound table entry) from a record's type byte and two flags, asks vf130 about it, and returns it.
//
//   uint32_t __thiscall ZTRACKLNKHM2_vf272(ZTRACKLNKHM2* this, uint8_t* rec /*a1*/, uint32_t flagByte /*a2: only its low byte*/, ZObject* obj /*a3*/);   // RET 0xC; EAX: see below
//
//   if (obj) obj.vf196();                                   // [vtable+0x310], no stack arguments (receiver = a3, unknown class), result dead
//   al = this.vf115(0x80200014) & 0xFF;                     // [vtable+0x1CC], one argument; only AL is tested
//   f = al ? 0 : (uint8_t)flagByte;                         // AL: `test al,al; jz; xor al,al / mov al,[esp+0x14]`
//   t = rec[0];  esi = 0;  (EDI = rec; the type byte is read AFTER the two calls)
//   if (t <= 9) {                                           // the jump table at 0x0050C400 (10 entries, shared case bodies); b = rec[1] is read inside the case (not for types 2 and 3)
//       type 0:      f ? (b ? 0x687D70 : 0x68E250) : (b ? 0x68E280 : 0x68E268)
//       type 1:      f ? (b ? 0x687BF8 : 0x687BE4) : (b ? 0x68E204 : 0x68E1F4)
//       types 2, 3:  0x687BA8
//       types 4, 5:  f ? (b ? 0x687D70 : 0x68E250) : (b ? 0x687D40 : 0x687D28)
//       type 6:      f ? (b ? 0x687CAC : 0x687C98) : (b ? 0x687C80 : 0x687C68)
//       types 7, 8:  f ? (b ? 0x687D0C : 0x687CF0) : (b ? 0x68E234 : 0x68E218)
//       type 9:      f ? (b ? 0x687C50 : 0x687C3C) : (b ? 0x687C24 : 0x687C0C)
//   }
//   r = this.vf130(esi);                                    // [vtable+0x208], one argument; the FULL EAX is tested (`test eax,eax`)
//   if (r != 0) return esi;                                 // mov eax,esi
//   return rec[1] ? 0x687B9C : 0x687B90;                    // rec[1] RE-READ after the call; both are `mov eax,imm32`
//
// EAX AT THE RET: always a full write (`mov eax,esi` / `mov eax,imm32`): ESI (0 or one of the constants above) or 0x687B9C / 0x687B90. The only EAX that matters inside is the vf130 result tested in full:
// ZTRACKLNKHM2 is the only holder of this function and its slot 130 = 0x0047C630 (RET 4), slot 115 = 0x0043E880 (RET 4); neither leaky (tools/audit_callee_eax.py), but the vf130 call goes through a naked thunk
// that loads EAX = the vtable pointer first (as the original does: `mov eax,[ebx]`) so a callee that returned without writing EAX would be seen like in the original.
// The vf196 call receiver `a3` is any object (class unknown, result dead). Constants are addresses of data (they are returned/passed as numbers, never dereferenced here).
// Unchecked by the lab: the real callees (mocked).
// Verified in the function lab (tests/lab/ZTRACKLNKHM2_vf272.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,ecxv ; mov eax,eaxIn ; push a0 ; call fn  -- virtual method with ONE stack argument (RET 4) that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZTRACKLNKHM2_vf272_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a0) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}

uint32_t Pick(uint32_t t, bool f, const uint8_t* rec) {
    switch (t) {
        case 0: { const bool b = rec[1] != 0; return f ? (b ? 0x687D70u : 0x68E250u) : (b ? 0x68E280u : 0x68E268u); }
        case 1: { const bool b = rec[1] != 0; return f ? (b ? 0x687BF8u : 0x687BE4u) : (b ? 0x68E204u : 0x68E1F4u); }
        case 2:
        case 3: return 0x687BA8u;
        case 4:
        case 5: { const bool b = rec[1] != 0; return f ? (b ? 0x687D70u : 0x68E250u) : (b ? 0x687D40u : 0x687D28u); }
        case 6: { const bool b = rec[1] != 0; return f ? (b ? 0x687CACu : 0x687C98u) : (b ? 0x687C80u : 0x687C68u); }
        case 7:
        case 8: { const bool b = rec[1] != 0; return f ? (b ? 0x687D0Cu : 0x687CF0u) : (b ? 0x68E234u : 0x68E218u); }
        case 9: { const bool b = rec[1] != 0; return f ? (b ? 0x687C50u : 0x687C3Cu) : (b ? 0x687C24u : 0x687C0Cu); }
        default: return 0u;
    }
}
} // namespace

uint32_t __fastcall ZTRACKLNKHM2_vf272(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    if (a3 != 0u) h2::vcall<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(a3)), 196);
    const bool al = (h2::vcall<uint32_t>(self, 115, 0x80200014u) & 0xFFu) != 0u;
    const bool f = al ? false : ((a2 & 0xFFu) != 0u);
    const uint8_t* const rec = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(a1));
    const uint32_t t = rec[0];
    const uint32_t esi = Pick(t, f, rec);
    const uint32_t vtp = h2::rd<uint32_t>(self, 0);                                   // mov eax,[ebx]
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vtp)), 0x208);
    const uint32_t r = ZTRACKLNKHM2_vf272_CallEax1(fn, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), vtp, esi);
    if (r != 0u) return esi;
    return rec[1] != 0 ? 0x687B9Cu : 0x687B90u;
}

} // namespace h2::impl
