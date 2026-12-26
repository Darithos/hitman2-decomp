// ZLNKWHANDS vtable slot 272 -- 0x00484710 -- pick the name pattern (a pointer to a string constant in .data) of the hit/die animation for a hit.
//
//   const char* __thiscall ZLNKWHANDS_vf272(ZLNKWHANDS* this, const uint8_t* hit, uint32_t big, void* attacker);     // RET 12; EAX = a string pointer (full EAX)
//
//   hit      = [esp+4]  (byte 0 = body part 0..9, byte 1 = front flag)    big = [esp+8] (ONLY its low byte is used, `mov al,[esp+0x14]`)    attacker = [esp+0xC] (may be 0)
// type = attacker ? attacker->vf196() : 0;                                  // slot 0x310/4, full EAX kept (edi); called with EAX = the attacker's vtable pointer (see below)
// al   = this->vf115(0x80200014) (AL tested only) ? 0 : (uint8_t)big;       // slot 0x1CC/4
// if (type == 9) {                                                          // attacker is non-null here (type is 0 without one); its +4 is read after both calls
//     s = attacker->0x4 ? attacker->0x4 : 0x00684A94;                       // "<NONAME>"
//     return 0x005B2020(s, 0x00687DDC "*Poison*") == 0 ? 0x00687DD0 "Die_Poison" : 0x00687DC4 "Die_Carrot";      // __fastcall(ECX = s, EDX = pattern); full EAX tested
// }
// if (type == 8 && al != 0) return 0x00687DC4 "Die_Carrot";
// esi = 0;                                                                  // jump table [0x004848DC + hit[0]*4] (hit[0] > 9: esi stays 0): per body part the string for (al = big?, hit[1] = front?)
// esi = (string chosen below);  r = this->vf130(esi);                       // slot 0x208/4, FULL EAX tested (also with esi = 0)
// if (r == 0) esi = hit[1] ? 0x00687B9C "*Hit*Front*" : 0x00687B90 "*Hit*Back*";        // hit[1] re-read from memory here (the vf130 call may have changed it)
// return esi;                                                               // mov eax,esi
//
// Body-part table (hit[0]: not-big back / not-big front / big back / big front):
//   0: 7D8C 7DA8 7D58 7D70   1: 7BBC 7BD0 7BE4 7BF8   2,3: 7BA8 for all   4,5: 7D28 7D40 7D58 7D70   6: 7C68 7C80 7C98 7CAC   7,8: 7CC0 7CD8 7CF0 7D0C   9: 7C0C 7C24 7C3C 7C50   (all 0x006xxxxx -> 0x0068xxxx)
//
// EAX AT THE RET: a constant string pointer or esi (`mov eax,esi`, `mov eax,imm`), always a full write: no callee EAX reaches the result of the function. But `type` (EDI) IS a callee EAX that is
// compared with 8 / 9: slot 196 of an unknown class (the attacker; ZItemContainer_vf196 = `and [ecx+8],..; mov al,1; ret 4` writes only AL) may leave the original's EAX (the attacker's vtable
// pointer) in it, so that call goes through a naked thunk with EAX preloaded. Slots 115 and 130 are called on `this` (ZLNKWHANDS and its 4 subclasses: 0x0043E880 / 0x0047C630, neither leaves EAX
// untouched per tools/audit_callee_eax.py; only AL of 115 and the zero-ness of the full EAX of 130 are used); the direct callee is 0x005B2020 (wildcard string match, EAX tested for zero only).
// Unchecked by the lab: the real callees (mocked), and the string contents (only their addresses matter: they are never read here).
// Verified in the function lab (tests/lab/ZLNKWHANDS_vf272.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::rdp;

namespace {
// 0x005B2020: __fastcall(ECX, EDX), no stack arguments; EAX is tested by the caller.
inline uint32_t ZLNKWHANDS_vf272_call5B2020(const void* ecx, const void* edx) {
    return reinterpret_cast<uint32_t(__fastcall*)(const void*, const void*)>(h2::resolveCall(0x005B2020))(ecx, edx);
}
// attacker->vf196(): `mov eax,[esi] ; mov ecx,esi ; call [eax+0x310]` -- the original's EAX at the call is the attacker's vtable pointer; a slot-196 method that returns without writing EAX
// (ZItemContainer_vf196 writes only AL) hands that value back as `type`, so the call is made with EAX preloaded like the original.
__declspec(naked) uint32_t __stdcall ZLNKWHANDS_vf272_CallSlot196(void* attacker) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        call dword ptr [eax + 0x310]
        ret  4
    }
}
inline uint32_t S(uintptr_t a) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(a))); }     // the ADDRESS of a string constant in .data
} // namespace

uint32_t __fastcall ZLNKWHANDS_vf272(void* self, void* /*edx*/, const void* hit, uint32_t big, void* attacker) {
    uint32_t type = 0;
    if (attacker != nullptr) type = ZLNKWHANDS_vf272_CallSlot196(attacker);
    uint8_t al = (static_cast<uint8_t>(h2::vcall<uint32_t>(self, 115, 0x80200014u)) != 0) ? 0 : static_cast<uint8_t>(big);

    if (type == 9u) {
        const void* s = rdp(attacker, 0x4);
        if (s == nullptr) s = reinterpret_cast<const void*>(static_cast<uintptr_t>(0x00684A94));
        if (ZLNKWHANDS_vf272_call5B2020(s, reinterpret_cast<const void*>(static_cast<uintptr_t>(0x00687DDC))) == 0u) return S(0x00687DD0);
        return S(0x00687DC4);
    }
    if (type == 8u && al != 0) return S(0x00687DC4);

    const uint8_t* const h = static_cast<const uint8_t*>(hit);
    const bool isBig = al != 0;
    uint32_t esi = 0;
    switch (h[0]) {                                                    // jump table at 0x004848DC; > 9 leaves esi = 0
    case 0: {
        const bool front = h[1] != 0;                                  // `mov al,[edi+1]` after `test al,al`
        if (!isBig) esi = front ? S(0x00687DA8) : S(0x00687D8C);
        else        esi = front ? S(0x00687D70) : S(0x00687D58);
        break;
    }
    case 4:
    case 5: {
        const bool front = h[1] != 0;
        if (!isBig) esi = front ? S(0x00687D40) : S(0x00687D28);
        else        esi = front ? S(0x00687D70) : S(0x00687D58);
        break;
    }
    case 1:
        if (!isBig) esi = (h[1] != 0) ? S(0x00687BD0) : S(0x00687BBC);
        else        esi = (h[1] != 0) ? S(0x00687BF8) : S(0x00687BE4);
        break;
    case 2:
    case 3:
        esi = S(0x00687BA8);
        break;
    case 6:
        if (!isBig) esi = (h[1] != 0) ? S(0x00687C80) : S(0x00687C68);
        else        esi = (h[1] != 0) ? S(0x00687CAC) : S(0x00687C98);
        break;
    case 7:
    case 8:
        if (!isBig) esi = (h[1] != 0) ? S(0x00687CD8) : S(0x00687CC0);
        else        esi = (h[1] != 0) ? S(0x00687D0C) : S(0x00687CF0);
        break;
    case 9:
        if (!isBig) esi = (h[1] != 0) ? S(0x00687C24) : S(0x00687C0C);
        else        esi = (h[1] != 0) ? S(0x00687C50) : S(0x00687C3C);
        break;
    default:
        break;
    }
    if (h2::vcall<uint32_t>(self, 130, esi) == 0u) esi = (h[1] != 0) ? S(0x00687B9C) : S(0x00687B90);
    return esi;
}

} // namespace h2::impl
