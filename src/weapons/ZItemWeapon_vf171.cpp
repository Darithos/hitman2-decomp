// ZItemWeapon::vf171 (state change, e.g. SetWeaponState(newState, arg)) -- 0x00477F50.
//
//   uint32_t __thiscall ZItemWeapon_vf171(ZItemWeapon* this, uint32_t newState, uint32_t arg2);    // RET 8
//
//   r0 = vcall(this, 48, 0);   if (newState == this[0x5C]) return (r0 & ~0xFF) | 1;
//   switch (newState) { 0..6 }: (0) vcall(this,212,0), then clear the flags bytes [0xF2] / [0xF1] (vcall 218) and [0xEF] (vcall 214) / [0xF0] (vcall 216), each call after the byte store;
//     (1) if bit 10 of [[this+8]+0x3C] is clear: vcall(this,11); this[0x5C]=newState; return (r&~FF)|1;  else this[0x5C]=newState; return ([this+8]&~FF)|1;   (2) falls to S;
//     (3) vcall(this,209): AL!=0 -> if [0xF1]==0 && [0xF2]==0 { [0xF1]=1; vcall(this,217) }  else  vcall(vcall(this,203),195) AL==0 -> [0xF2]=1;   then S;
//     (5) if [0xEF]==0 { [0xEF]=1; vcall(this,213) } then S;   (6) if [0xF0]==0 { [0xF0]=1; vcall(this,215) } then S;
//   S:  p8 = this[8]; if bit 10 of [p8+0x3C] is set: vcall(this,12); q = 0x424330(sys[0x98], this[0xCB]) -> if q: vcall(q,11); q = 0x424330(sys[0x98], this[0xBF]) -> eax = q ? vcall(q,11) : 0;
//       else eax = p8;     this[0x5C] = newState;     return (eax & ~0xFF) | 1.
//   newState == 4 or > 6: h = [0x6A8C88]; (h ? h() : INT3); return 0x004746C0(this, newState, arg2) (EAX = that callee's EAX).
// EAX AT THE RETs: always `mov al,1` after one of: r0, the result of vcall(this,11), [this+8], 0, or the result of vcall(q,11) (full EAX of that call in the high 24 bits). A `uint32_t` is returned.
// Limits: the INT3 path (null 0x6A8C88) is reproduced as an `int 3` followed by the call of 0x4746C0 (the original runs on into the next function's bytes); not testable. The EAX of the
// virtual targets of slot 48 / slot 11 (on arbitrary entity classes) was not individually audited for partial-EAX writes. The handler `h` is called with no arguments (ECX is junk in the original).
// Verified in the function lab (tests/lab/ZItemWeapon_vf171.cpp).
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

// `mov eax,h ; test eax,eax ; jz int3 ; call eax ; ret` -- INT3 when h is null
__declspec(naked) static void __stdcall ZIW171_Handler(uint32_t /*h*/) {
    __asm {
        mov  eax, [esp + 4]
        test eax, eax
        jz   L_int3
        call eax
        ret  4
    L_int3:
        int  3
        ret  4
    }
}

uint32_t __fastcall ZItemWeapon_vf171(void* self, void* /*edx*/, uint32_t newState, uint32_t arg2) {
    const uint32_t r0 = h2::vcall<uint32_t>(self, 48, 0u);
    if (newState == h2::rd<uint32_t>(self, 0x5C)) return (r0 & 0xFFFFFF00u) | 1u;
    uint32_t eax = 0;
    if (newState > 6u || newState == 4u) {
        ZIW171_Handler(h2::g<uint32_t>(0x006A8C88));
        return h2::callThis<uint32_t>(0x004746C0, self, newState, arg2);
    }
    switch (newState) {
    case 0:
        h2::vcall<uint32_t>(self, 212, 0u);
        if (h2::rd<uint8_t>(self, 0xF2) != 0u) {
            h2::wr<uint8_t>(self, 0xF2, 0);
        } else if (h2::rd<uint8_t>(self, 0xF1) != 0u) {
            h2::wr<uint8_t>(self, 0xF1, 0);
            h2::vcall<uint32_t>(self, 218);
        }
        if (h2::rd<uint8_t>(self, 0xEF) != 0u) {
            h2::wr<uint8_t>(self, 0xEF, 0);
            h2::vcall<uint32_t>(self, 214);
        }
        if (h2::rd<uint8_t>(self, 0xF0) != 0u) {
            h2::wr<uint8_t>(self, 0xF0, 0);
            h2::vcall<uint32_t>(self, 216);
        }
        break;
    case 1: {
        const uint32_t p8 = h2::rd<uint32_t>(self, 0x08);
        const uint32_t x = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(p8)), 0x3C);
        if ((x & 0x400u) != 0u) {                      // bit 10 set: the original jumps to 0x478011 with EAX = [this+8]
            h2::wr<uint32_t>(self, 0x5C, newState);
            return (p8 & 0xFFFFFF00u) | 1u;
        }
        const uint32_t r = h2::vcall<uint32_t>(self, 11);
        h2::wr<uint32_t>(self, 0x5C, newState);
        return (r & 0xFFFFFF00u) | 1u;
    }
    case 2:
        break;
    case 3: {
        const uint32_t r = h2::vcall<uint32_t>(self, 209);
        if ((r & 0xFFu) != 0u) {
            if (h2::rd<uint8_t>(self, 0xF1) == 0u && h2::rd<uint8_t>(self, 0xF2) == 0u) {
                h2::wr<uint8_t>(self, 0xF1, 1);
                h2::vcall<uint32_t>(self, 217);
            }
        } else {
            const void* const o = reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::vcall<uint32_t>(self, 203)));
            const uint32_t r3 = h2::vcall<uint32_t>(o, 195);
            if ((r3 & 0xFFu) == 0u) h2::wr<uint8_t>(self, 0xF2, 1);
        }
        break;
    }
    case 5:
        if (h2::rd<uint8_t>(self, 0xEF) == 0u) {
            h2::wr<uint8_t>(self, 0xEF, 1);
            h2::vcall<uint32_t>(self, 213);
        }
        break;
    default:   // 6
        if (h2::rd<uint8_t>(self, 0xF0) == 0u) {
            h2::wr<uint8_t>(self, 0xF0, 1);
            h2::vcall<uint32_t>(self, 215);
        }
        break;
    }
    // S (0x477FB4)
    {
        const uint32_t p8 = h2::rd<uint32_t>(self, 0x08);
        const uint32_t x = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(p8)), 0x3C);
        if ((x & 0x400u) == 0u) {
            eax = p8;
        } else {
            h2::vcall<uint32_t>(self, 12);
            {
                const uint32_t ref = h2::rd<uint32_t>(self, 0xCB);
                const void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
                const uint32_t q = h2::callThis<uint32_t>(0x00424330, eng, ref);
                if (q != 0u) h2::vcall<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(q)), 11);
            }
            {
                const uint32_t ref = h2::rd<uint32_t>(self, 0xBF);
                const void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
                const uint32_t q = h2::callThis<uint32_t>(0x00424330, eng, ref);
                eax = (q != 0u) ? h2::vcall<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(q)), 11) : 0u;
            }
        }
    }
    h2::wr<uint32_t>(self, 0x5C, newState);
    return (eax & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
