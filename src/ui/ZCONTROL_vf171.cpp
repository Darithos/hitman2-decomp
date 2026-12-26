// ZCONTROL vtable slot 171 (also ZBUTTON / ZScrollbar / ZScrollArea / ZSlider / CHM2Button / CHM2ButtonCustom / CHM2Slider) -- 0x004BF3A0 -- UI message dispatcher: switch on msg->type and forward to
// the matching virtual handler of this (slots 192..204).
//
//   uint32_t __thiscall ZCONTROL_vf171(ZCONTROL* this, const UIMsg* msg);        // RET 4
//   msg: [+0] dword (sender), [+4] int type, [+8] dword a, [+0xC] dword b
//
//   type (SIGNED compares)             handler (virtual slot on this, __thiscall, RET 4n)          result
//    0x40                              slot 199 (+0x31C)  (a)                                       callee EAX
//    1                                 slot 192 (+0x300)  (a)                                       callee EAX
//    2                                 slot 193 (+0x304)  (&{float a, float b})                     callee EAX   (a, b are loaded with FLD and stored with FSTP: a signalling NaN becomes quiet)
//    4                                 slot 195 (+0x30C)(a): AL != 0 -> 1;  else slot 196 (+0x310)(a)  (a RE-READ): AL != 0 -> 1 else 0      full EAX = 0 or 1 (`mov eax,1` / `xor eax,eax`)
//    8                                 slot 197 (+0x314)(a): same retry through slot 196             full EAX = 0 or 1
//    0x10                              slot 194 (+0x308)  (a)                                       callee EAX
//    0x20                              slot 198 (+0x318)  (a)                                       callee EAX
//    0x80                              slot 200 (+0x320)  (&{float a, float b}, msg[0])             callee EAX   (floats through FLD/FSTP as above)
//    0x10000                           slot 201 (+0x324)  (a, b)                                    callee EAX
//    0x80000                           slot 202 (+0x328)  (a, b)                                    callee EAX   (the original also stores b into its own, dead, argument slot [esp+0x1C])
//    0x100000                          slot 203 (+0x32C)  (a, b)                                    callee EAX
//    0x200000                          slot 204 (+0x330)  (a, b)                                    callee EAX
//    anything else (0, negatives, 3, 5..7, 9.., 0x21..0x3F, 0x41.., unlisted values)
//                                      0x00486160(msg) (__thiscall, RET 4, = ZGROUP_vf131: `xor al,al; ret 4`)     callee EAX
//
// EAX AT THE RET (R1 and the callee-EAX rule: this is where the lab hid a real difference):
//  * Every handler result is returned as is, and the handlers (0x00486160 xor al,al, 0x005D6090, 0x004BFC60, 0x004BFC80, 0x004BFCA0, 0x004BECD0, 0x004BFF30 ...) can return after writing only AL or
//    nothing, so the ORIGINAL returns the EAX it had AT THE CALL in bits 8..31. That EAX is whatever the dispatch code left there; it is reproduced with preloading thunks:
//        slot 192, slot 194, slot 198 path: the byte-table index (0 for type 1, 4 for 0x10, 5 for 0x20: `movzx eax, byte [table + type - 1]`)
//        slot 193, 199, 200, and the retry slot 196: the vtable pointer [this] (`mov eax,[esi]` before the call)
//        slot 195, 197: a (`mov eax,[edi+8]`)
//        slot 201, 202, 203, 204: b (`mov eax,[edi+0xC]`)
//        default (0x486160): type-1 for the not-in-table small types (0, negative, 0x21..0x3F), 6 for the types 3, 5..7, 9..0xF, 0x11..0x1F, and the type itself above 0x40
//    The tested AL of slots 195 / 196 / 197 is that callee's AL (or the preloaded EAX's low byte when it writes nothing).
// R2: the 8-byte {a, b} pair passed to slots 193 / 200 is the original's own 8-byte frame area (`sub esp,8`): no more room than that is reserved.
// Not checked by the lab: the real handlers (mocked), the exact EDX at the calls (the original has the vtable pointer or a/b in EDX; no callee reads it), x87 status flags left by the FLD/FSTP pair
// (done in inline asm exactly like the original).
// Verified in the function lab (tests/lab/ZCONTROL_vf171.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
// fn(this = ecxv, a1[, a2]) with EAX = eaxIn at the call; fn is the callee's own entry; the callee pops its arguments (RET 4n).
__declspec(naked) uint32_t __stdcall ZCONTROL_vf171_CallEax1(uint32_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 16]
        call edx
        ret  16
    }
}
__declspec(naked) uint32_t __stdcall ZCONTROL_vf171_CallEax2(uint32_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        call edx
        ret  20
    }
}
// float round trip FLD m32 / FSTP m32 as the original does (a signalling NaN is quieted, the x87 flags are touched like the original's)
__declspec(noinline) void ZCONTROL_vf171_FldFst(const void* src, void* dst) {
    __asm {
        mov  eax, src
        mov  edx, dst
        fld  dword ptr [eax]
        fstp dword ptr [edx]
    }
}
// address of virtual slot `slot` of obj, and the vtable pointer itself
inline uint32_t vtbl(const void* obj) { return rd<uint32_t>(obj, 0); }
inline uint32_t slotFn(const void* obj, unsigned slot) { return rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vtbl(obj))), slot * 4u); }
} // namespace

uint32_t __fastcall ZCONTROL_vf171(void* self, void* /*edx*/, const void* msg) {
    const int32_t type = rd<int32_t>(msg, 4);
    const uint32_t me = A(self);
    uint32_t eaxAtDefault;                                         // the EAX the original has when it reaches the 0x486160 call
    if (type <= 0x40) {
        if (type == 0x40)                                           // slot 199 (+0x31C), EAX = vtable pointer
            return ZCONTROL_vf171_CallEax1(slotFn(self, 199), me, vtbl(self), rd<uint32_t>(msg, 8));
        const uint32_t idx = static_cast<uint32_t>(type) - 1u;      // dec eax; cmp eax,0x1F; ja default
        if (idx > 0x1Fu) {
            eaxAtDefault = idx;                                     // EAX = type - 1
        } else {
            switch (type) {                                         // byte table 0x4BF584 -> dword table 0x4BF568
                case 1:                                             // table index 0
                    return ZCONTROL_vf171_CallEax1(slotFn(self, 192), me, 0u, rd<uint32_t>(msg, 8));
                case 2: {                                           // table index 1: floats through FLD/FSTP, EAX = vtable pointer
                    uint32_t pair[2];
                    ZCONTROL_vf171_FldFst(static_cast<const uint8_t*>(msg) + 8, &pair[0]);
                    ZCONTROL_vf171_FldFst(static_cast<const uint8_t*>(msg) + 0xC, &pair[1]);
                    return ZCONTROL_vf171_CallEax1(slotFn(self, 193), me, vtbl(self), A(&pair[0]));
                }
                case 4:                                             // table index 2: slot 195, EAX = a
                case 8: {                                           // table index 3: slot 197, EAX = a
                    const uint32_t a = rd<uint32_t>(msg, 8);
                    const uint32_t r = ZCONTROL_vf171_CallEax1(slotFn(self, type == 4 ? 195u : 197u), me, a, a);
                    if ((r & 0xFFu) != 0u) return 1u;
                    const uint32_t a2 = rd<uint32_t>(msg, 8);       // `mov edi,[edi+8]` re-read; `mov eax,[esi]`
                    const uint32_t r2 = ZCONTROL_vf171_CallEax1(slotFn(self, 196), me, vtbl(self), a2);
                    return ((r2 & 0xFFu) != 0u) ? 1u : 0u;
                }
                case 0x10:                                          // table index 4
                    return ZCONTROL_vf171_CallEax1(slotFn(self, 194), me, 4u, rd<uint32_t>(msg, 8));
                case 0x20:                                          // table index 5
                    return ZCONTROL_vf171_CallEax1(slotFn(self, 198), me, 5u, rd<uint32_t>(msg, 8));
                default:                                            // table index 6: EAX = 6
                    eaxAtDefault = 6u;
                    break;
            }
        }
    } else if (type <= 0x80000) {
        if (type == 0x80000)                                        // slot 202, EAX = b
            return ZCONTROL_vf171_CallEax2(slotFn(self, 202), me, rd<uint32_t>(msg, 0xC), rd<uint32_t>(msg, 8), rd<uint32_t>(msg, 0xC));
        if (type == 0x80) {                                         // slot 200: (&{a,b}, msg[0]), EAX = vtable pointer
            uint32_t pair[2];
            ZCONTROL_vf171_FldFst(static_cast<const uint8_t*>(msg) + 8, &pair[0]);
            ZCONTROL_vf171_FldFst(static_cast<const uint8_t*>(msg) + 0xC, &pair[1]);
            return ZCONTROL_vf171_CallEax2(slotFn(self, 200), me, vtbl(self), A(&pair[0]), rd<uint32_t>(msg, 0));
        }
        if (type == 0x10000)                                        // slot 201, EAX = b
            return ZCONTROL_vf171_CallEax2(slotFn(self, 201), me, rd<uint32_t>(msg, 0xC), rd<uint32_t>(msg, 8), rd<uint32_t>(msg, 0xC));
        eaxAtDefault = static_cast<uint32_t>(type);
    } else {
        if (type == 0x100000)                                       // slot 203, EAX = b
            return ZCONTROL_vf171_CallEax2(slotFn(self, 203), me, rd<uint32_t>(msg, 0xC), rd<uint32_t>(msg, 8), rd<uint32_t>(msg, 0xC));
        if (type == 0x200000)                                       // slot 204, EAX = b
            return ZCONTROL_vf171_CallEax2(slotFn(self, 204), me, rd<uint32_t>(msg, 0xC), rd<uint32_t>(msg, 8), rd<uint32_t>(msg, 0xC));
        eaxAtDefault = static_cast<uint32_t>(type);
    }
    return ZCONTROL_vf171_CallEax1(h2::resolveCall(0x00486160), me, eaxAtDefault, A(msg));
}

} // namespace h2::impl
