// ZItem vtable slot 171 -- 0x004746C0 -- "set a state / mode value (a1) on the item's template and, when the template accepts it, log it": the item compares a1 with its current
// value, adjusts the geometry flags through vf11 / vf12, asks the template object (this->0x60 -> GeomRefToPtr) whether it accepts a1 and formats a message into a string stream.
//
//   uint32_t __thiscall ZItem_vf171(ZItem* this, uint32_t a1, uint32_t a2);      // RET 8; EAX = bool in AL, bits 8..31 see below
//
//   r = this.vf48(0);                                                          // slot 48 (0xC0), 1 stack arg 0; the only target is 0x0043D200 (writes EAX first thing, tail jmp 0x005BC210)
//   if (a1 == this[0x5C]) return (r & 0xFFFFFF00) | 1;                         // `mov al,1`: bits 8..31 are the slot-48 result
//   dl = ~(uint8)(([this[8]] + 0x3C) >> 10);                                   // SHR EDX,0xA ; NOT DL
//   if (a1 == 1) { if (((uint8)a1 & dl) != 0) this.vf11(); }                   // slot 11 (0x2C), no args
//   else         { if ((dl & 1) == 0)          this.vf12(); }                  // slot 12 (0x30), no args
//   o = 0x00424330([[g_pSysInterface 0x006A8C64] + 0x98], this[0x60]);         // GeomRefToPtr, __thiscall, 1 stack arg; result = the template object or 0
//   if (o == 0) return 0;                                                      // EAX is exactly 0 there (`test eax,eax ; jz`, then `xor al,al`)
//   r = o.vf182(a1, 0);                                                        // slot 182 (0x2D8), __thiscall, 2 stack args (RET 8): only AL is tested; the receiver class is open (ZItemTemplate family
//                                                                              // = 0x00472EA0, but also any other class), so the call goes through a naked thunk that loads ECX = o and EAX = o like the
//                                                                              // original (ZItem_vf171_CallThisEax2): a slot-182 method may return without writing EAX
//   if (AL(r) == 0) return r & 0xFFFFFF00;                                     // `xor al,al`: EAX = the slot-182 result with AL cleared
//   O = 0x40C4-byte scratch string-stream local;  0x005B1260(&O);              // constructor (plain RET)
//   s = a2 ? a2 : &O;                                                          // (a2 is a pointer to a string object, or null: then the local one is used)
//   s.vf19(0x006872B0 /*address of a global*/, a1);                            // slot 19 (0x4C) of the string object, args (fmt address, a1) (RET 8 or plain RET: result ignored)
//   this.vf87(*(uint16*)(this + 0x7C), s);                                     // slot 87 (0x15C), 2 stack args; the word is zero-extended; the vtable is read AFTER the call above; result ignored
//   r = 0x005B12D0(&O);                                                        // destructor (plain RET); it writes EAX itself first thing (`mov eax,fs:[0]` in its callees), so the entry EAX is irrelevant
//   return (r & 0xFFFFFF00) | 1;                                               // `mov al,1`
//
// EAX AT THE RET: P1 slot-48 result with AL = 1; o == 0: 0; slot-182 result with AL cleared; success: the destructor's result with AL = 1. The last one is STACK JUNK in the original (the
// destructor 0x005B12D0 ends with the result of 0x005AE5C0, which on the empty-list path is the value `mov eax,fs:[0]` read at its entry: an address inside the destructor's own SEH frame), so bits 8..31
// of that result can differ between the original and this implementation by the difference of the two stack depths; the call itself is reproduced exactly (same as ZItemTemplateWeapon_vf178).
// Callee-EAX notes: slot 48 -> 0x0043D200 first instruction `mov eax,[esp+4]` (always writes EAX, no preload needed); slot 182 -> open class: preload EAX = o (thunk); GeomRefToPtr writes the full
// EAX on both paths; slots 11/12/19/87 and the constructor results never reach EAX (the destructor result overwrites them).
// Frame: the original reserves 0x40D0 bytes (`mov eax,0x40C4 ; call __chkstk 0x005A1750`): the scratch object O is the whole 0x40C4-byte frame area, a local array here.
// Globals: 0x006A8C64 (g_pSysInterface, pointer, read once, used unchecked); address-of 0x006872B0.
// The MSVC 6 exception frame (push -1 / handler / fs:[0]) is not reproduced (not observable).
// Verified in the function lab (tests/lab/ZItem_vf171.cpp).
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; push a2 ; push a1 ; call fn   -- an original __thiscall method with TWO stack arguments (RET 8) that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZItem_vf171_CallThisEax2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    __asm {
        push dword ptr [esp + 20]       // a2
        push dword ptr [esp + 20]       // a1
        mov  edx, [esp + 12]            // fn
        mov  ecx, [esp + 16]            // ecxv
        mov  eax, [esp + 20]            // eaxIn
        call edx
        ret  20
    }
}
inline const void* P(uint32_t v) { return reinterpret_cast<const void*>(static_cast<uintptr_t>(v)); }
inline uint32_t U(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZItem_vf171(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    uint8_t scratch[0x40C4];                                   // the original's frame: the scratch string stream occupies all of it
    const uint32_t r48 = h2::vcall<uint32_t>(self, 48, 0u);
    if (a1 == h2::rd<uint32_t>(self, 0x5C)) return (r48 & 0xFFFFFF00u) | 1u;
    const uint8_t dl = static_cast<uint8_t>(~static_cast<uint8_t>(h2::rd<uint32_t>(h2::rdp(self, 0x8), 0x3C) >> 10));
    if (a1 == 1u) {
        if ((static_cast<uint8_t>(a1) & dl) != 0u) h2::vcall<uint32_t>(self, 11);
    } else {
        if ((dl & 1u) == 0u) h2::vcall<uint32_t>(self, 12);
    }
    const uint32_t ref = h2::rd<uint32_t>(self, 0x60);
    const uint32_t o = h2::callThis<uint32_t>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), ref);
    if (o == 0u) return 0u;
    const uint32_t r182 = ZItem_vf171_CallThisEax2(h2::rd<uint32_t>(h2::rdp(P(o), 0), 182u * 4u), o, o, a1, 0u);
    if ((r182 & 0xFFu) == 0u) return r182 & 0xFFFFFF00u;
    h2::callThis<uint32_t>(0x005B1260, scratch);
    const uint32_t s = (a2 != 0u) ? a2 : U(scratch);
    h2::vcall<uint32_t>(P(s), 19, U(h2::gaddr(0x006872B0)), a1);
    h2::vcall<uint32_t>(self, 87, static_cast<uint32_t>(h2::rd<uint16_t>(self, 0x7C)), s);
    const uint32_t r = h2::callThis<uint32_t>(0x005B12D0, scratch);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
