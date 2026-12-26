// ZTRACKLNKHM2 vtable slot 400 -- 0x0050B9D0 ("DamageToResult") -- turn a damage event a2 into a hit result a1, by event type a2[0] (1..9; anything else = plain damage):
// the hit zone comes from this->vf217(&zone, a2+8, a2+0x14) (a 2-byte record; its first byte selects a per-zone float factor via 0x00484990), the damage is
// ftol(factor * a2.f[0x21] (+0.5 for type 1)) or ftol(a2.f[0x21]); a1 gets the damage [0x18], a kind code [0x24], the event position [0x0C..0x14] (some types) and the
// "lethal" byte a2[0x20] (set when the damage > 9, or by the cheat bytes g_6AFB6D / g_6AFB6E) at [0x30].
//
//   uint32_t __thiscall ZTRACKLNKHM2_vf400(ZTRACKLNKHM2* this, Result* a1, Event* a2);       // RET 8; EAX per type:
//     1: d = ftol(0x00484990(zone) * f + 0.5) -> [0x18] = d, [0x24] = 0, d > 9 -> lethal;      EAX = d
//     2: pos;  d = ftol(f) -> [0x18];  [0x18] > 9 -> lethal;  [0x24] = 0x7FFFFFFF;  if (g_6AFB6D) { [0x18] = 100; lethal; a2[0] = 7; [0x2C] = 1; }   EAX = 1
//     3 / other: d = ftol(f) -> [0x24] = 0, [0x18] = d;                                     EAX = d
//     4: [0x24] = [0x18] = -1;                                                               EAX = -1
//     5: d = ftol(0x00484990(zone) * f) -> [0x18] = d, [0x24] = -2, pos;                     EAX = a2[0x18] (the last dword of the position copy)
//     6: [0x18] = -2, [0x24] = -1;                                                           EAX = 5 (the jump-table index)
//     7: d = ftol(0x00484990(zone) * f) -> as type 1 without the +0.5;                       EAX = d
//     8: pos;  [0x18] = g_6AFB6E ? 100 : 7, [0x24] = 7, lethal;                              EAX = 7
//     9: pos;  [0x18] = g_6AFB6E ? 100 : 10, [0x24] = 9, lethal;                             EAX = (a2[0x14] & 0xFFFFFF00) | g_6AFB6E (`mov al,[g]` after `mov eax,[ebp]`)
//     always: a1[0x30] = (uint32_t)a2.byte[0x20]
//   pos = a1[0x0C..0x14] = a2[0x14..0x20);  f = a2.f[0x21] (unaligned);  vf217 is called on every typed path (types 2/8/9 ignore its result).
//
// Callee-EAX: vf217 (0x00470AD0; ZTRACKLNKHM2 has no subclasses) returns its first argument in all of EAX; the zone word is read through that pointer. 0x00484990 takes the zone
// record's dword and reads only its low byte (`movzx eax, byte ptr [esp+4]`); the original pushes a dword whose upper half is uninitialised stack, ours is zero.
// x87: FMUL [a2+0x21] (+ FADD [0.5f]) on 0x00484990's ST0 and the real __ftol 0x005A145C, in naked helpers (same instructions, same precision).
// Frame (R2): `sub esp,0x10`; the zone records are 2-byte locals (type 5 uses the original's own dead argument slot of a2; here a local).
// Verified in the function lab (tests/lab/ZTRACKLNKHM2_vf400.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// push arg ; mov ecx, self ; call zoneFactor ; FMUL [f] ; (FADD [0.5f]) ; call ftol   -> EAX
__declspec(naked) uint32_t __stdcall ZTRACKLNKHM2_vf400_Prod(uintptr_t fn, const void* self, uint32_t arg, const void* f, uint32_t addHalf, uintptr_t ftol) {
    __asm {
        push  dword ptr [esp + 12]
        mov   ecx, [esp + 12]
        call  dword ptr [esp + 8]
        mov   ecx, [esp + 16]
        fmul  dword ptr [ecx]
        cmp   dword ptr [esp + 20], 0
        je    LNOHALF
        fadd  dword ptr ds:[63B864h]
    LNOHALF:
        call  dword ptr [esp + 24]
        ret   24
    }
}
// FLD [f] ; call ftol   -> EAX
__declspec(naked) uint32_t __fastcall ZTRACKLNKHM2_vf400_Trunc(const void* /*f*/, uintptr_t /*ftol*/) {
    __asm {
        fld   dword ptr [ecx]
        call  edx
        ret
    }
}
void ZTRACKLNKHM2_vf400_Pos(uint8_t* a1, const uint8_t* a2) {
    wr<uint32_t>(a1, 0x0C, rd<uint32_t>(a2, 0x14));
    wr<uint32_t>(a1, 0x10, rd<uint32_t>(a2, 0x18));
    wr<uint32_t>(a1, 0x14, rd<uint32_t>(a2, 0x1C));
}
} // namespace

uint32_t __fastcall ZTRACKLNKHM2_vf400(void* self, void* /*edx*/, uint8_t* a1, uint8_t* a2) {
    uint8_t frame[0x10];                        // the original's `sub esp,0x10`: 2-byte zone records at +2..+0xB, the pushed dword at +0xC
    const uintptr_t ftol = h2::resolveCall(0x005A145C);
    const uintptr_t zf = h2::resolveCall(0x00484990);
    const uint8_t* const fp = a2 + 0x21;
    const uint32_t idx = rd<uint32_t>(a2, 0) - 1u;
    uint32_t eax;
    switch (idx) {
    case 0:                                                                     // type 1
    case 6: {                                                                   // type 7
        uint8_t* const z = frame + (idx == 0 ? 4 : 0xA);
        const uint8_t* const v = static_cast<const uint8_t*>(h2::vcall<void*>(self, 217, z, a2 + 8, a2 + 0x14));
        const uint32_t word = rd<uint16_t>(v, 0);
        wr<uint16_t>(frame, 0xC, static_cast<uint16_t>(word));
        const uint32_t d = ZTRACKLNKHM2_vf400_Prod(zf, self, word, fp, idx == 0 ? 1u : 0u, ftol);
        wr<uint32_t>(a1, 0x18, d);
        wr<uint32_t>(a1, 0x24, 0u);
        if (static_cast<int32_t>(d) > 9) wr<uint8_t>(a2, 0x20, 1);
        eax = d;
        break;
    }
    case 1: {                                                                   // type 2
        h2::vcall<void*>(self, 217, frame + 2, a2 + 8, a2 + 0x14);
        ZTRACKLNKHM2_vf400_Pos(a1, a2);
        wr<uint32_t>(a1, 0x18, ZTRACKLNKHM2_vf400_Trunc(fp, ftol));
        const int32_t d = rd<int32_t>(a1, 0x18);
        wr<uint32_t>(a1, 0x24, 0x7FFFFFFFu);
        eax = 1;
        if (d > 9) wr<uint8_t>(a2, 0x20, 1);
        if (h2::g<uint8_t>(0x006AFB6D) != 0) {
            wr<uint32_t>(a1, 0x18, 100u);
            wr<uint8_t>(a2, 0x20, 1);
            wr<uint32_t>(a2, 0, 7u);
            wr<uint32_t>(a1, 0x2C, 1u);
        }
        break;
    }
    case 3:                                                                     // type 4
        wr<uint32_t>(a1, 0x24, 0xFFFFFFFFu);
        wr<uint32_t>(a1, 0x18, 0xFFFFFFFFu);
        eax = 0xFFFFFFFFu;
        break;
    case 4: {                                                                   // type 5
        const uint8_t* const v = static_cast<const uint8_t*>(h2::vcall<void*>(self, 217, frame + 0, a2 + 8, a2 + 0x14));
        const uint32_t word = rd<uint16_t>(v, 0);
        wr<uint16_t>(frame, 0xC, static_cast<uint16_t>(word));
        const uint32_t d = ZTRACKLNKHM2_vf400_Prod(zf, self, word, fp, 0u, ftol);
        wr<uint32_t>(a1, 0x18, d);
        wr<uint32_t>(a1, 0x24, 0xFFFFFFFEu);
        wr<uint32_t>(a1, 0x0C, rd<uint32_t>(a2, 0x14));
        eax = rd<uint32_t>(a2, 0x18);
        wr<uint32_t>(a1, 0x10, eax);
        wr<uint32_t>(a1, 0x14, rd<uint32_t>(a2, 0x1C));
        break;
    }
    case 5:                                                                     // type 6
        wr<uint32_t>(a1, 0x18, 0xFFFFFFFEu);
        wr<uint32_t>(a1, 0x24, 0xFFFFFFFFu);
        eax = 5;
        break;
    case 7:                                                                     // type 8
        h2::vcall<void*>(self, 217, frame + 8, a2 + 8, a2 + 0x14);
        ZTRACKLNKHM2_vf400_Pos(a1, a2);
        eax = 7;
        wr<uint32_t>(a1, 0x18, h2::g<uint8_t>(0x006AFB6E) != 0 ? 100u : 7u);
        wr<uint32_t>(a1, 0x24, 7u);
        wr<uint8_t>(a2, 0x20, 1);
        break;
    case 8: {                                                                   // type 9
        h2::vcall<void*>(self, 217, frame + 6, a2 + 8, a2 + 0x14);
        const uint32_t p0 = rd<uint32_t>(a2, 0x14);
        wr<uint32_t>(a1, 0x0C, p0);
        wr<uint32_t>(a1, 0x10, rd<uint32_t>(a2, 0x18));
        wr<uint32_t>(a1, 0x14, rd<uint32_t>(a2, 0x1C));
        const uint8_t gb = h2::g<uint8_t>(0x006AFB6E);
        eax = (p0 & 0xFFFFFF00u) | gb;
        wr<uint32_t>(a1, 0x18, gb != 0 ? 100u : 10u);
        wr<uint32_t>(a1, 0x24, 9u);
        wr<uint8_t>(a2, 0x20, 1);
        break;
    }
    default: {                                                                  // type 3 and every other value
        const uint32_t d = ZTRACKLNKHM2_vf400_Trunc(fp, ftol);
        wr<uint32_t>(a1, 0x24, 0u);
        wr<uint32_t>(a1, 0x18, d);
        eax = d;
        break;
    }
    }
    wr<uint32_t>(a1, 0x30, rd<uint8_t>(a2, 0x20));
    return eax;
}

} // namespace h2::impl
