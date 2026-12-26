// ZInputAction_CheckAction -- 0x0040B8B0 -- actions.cpp: is the input action (a key / button binding record) currently triggered? A bool in AL; the rest of EAX is whatever the path leaves.
//
//   uint32_t __thiscall ZInputAction_CheckAction(void* this);   // plain RET, no stack arguments; entryEax (the paths that never write EAX's upper bits return the CALLER's)
//
//   b42 = [this+0x42] (state flags): bit 2 -> not triggered.
//   if [this+0x4D] != 0 (a forced mode): sys = g_pSysInterface (0x006A8C64); if [[sys+0x98]+0xBAB] == 0 -> not triggered; (EAX = sys, AL then written)
//   else: if [sys+0x193A] != 0 and !(b42 & 8) -> not triggered; if [[sys+0x98]+0xBAB] != 0 -> not triggered.
//   then: [this+0x19] & 1 -> not triggered;  [this+0x14] == 0 -> not triggered;  0x0040B9F0(this) (result unused: EAX is reloaded next);
//   k = [this+0x45] (the binding kind) and the button mask byte [this+0x43]:
//     k=8: mask&0x40 -> check;  k=2: (int8)[this+0x42] < 0 -> check;  k=4: mask&1 -> check;           (check = 0x0040B5D0(this): __thiscall, plain RET, result AL; true -> return AL=1)
//     k=3: mask&2, k=5: mask&4, k=7: mask&8, k=6: mask&0x20, k=1: mask&0x10 -> tail jump 0x0040B5D0 (returns its result as is);  else not triggered (k=7 / k=1 fall to the general case when the bit is clear)
//     general: o = [this+0x25]; r = o->vt[5]() (call [eax+0x14], no args);  r == 0 -> tail 0x0040B5D0 (EAX = r = 0 at entry);
//              else AL = 0x0040B5D0(this) (EAX = r at entry) & (k != 7) & (k != 1) & ([this+0x42] >> 4) & 1, upper bits of that call's EAX kept.
//   "not triggered" = `xor al,al`: EAX = the upper 24 bits the path holds (entryEax, the sysinterface pointer, or the loaded k) with AL = 0.
//
// EAX bookkeeping (R1) is explicit: `hi` tracks the upper 24 bits (entryEax / g_pSysInterface / k). The callee-EAX rule: 0x0040B5D0 is entered through a preload thunk with the original's EAX at each site
// (k, (k & ~0xFF) | [this+0x42], the slot-5 result, 0 ...): it may leave EAX untouched on a path; the slot-5 call is entered with EAX = the object's vtable pointer. All five jumps to 0x0040B5D0 are
// `jmp`/`call` of a target with no stack arguments (RET 0): the tail jmps are written as call + return (rule (k): tail jmp 0x0040B5D0 as call: target takes no stack args (RET)).
// Convention from the asm only (ECX read as `mov esi,ecx` first; plain RET; no stack args); vtable-slot use, no direct caller checked. Receiver of slot 5 ([this+0x25]) unknown (loaded pointer).
// pad: none. g_pSysInterface (0x006A8C64) is read once on each path that reads it, [sys+0x98] re-read.
// Verified in the function lab (tests/lab/ZInputAction_CheckAction.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, thisv ; mov eax, eaxIn ; call fn   -- an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZInputAction_CheckAction_CallEax(uintptr_t /*fn*/, void* /*thisv*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
// mov ecx, obj ; mov eax, eaxIn ; call [[ecx] + byteOff]   (a virtual method without stack arguments)
__declspec(naked) uint32_t __stdcall ZInputAction_CheckAction_VcallEax(void* /*obj*/, uint32_t /*byteOff*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        add  edx, [esp + 8]
        mov  edx, [edx]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
inline uint32_t Target(void* self, uint32_t eaxIn) {
    return ZInputAction_CheckAction_CallEax(h2::resolveCall(0x0040B5D0), self, eaxIn);
}
inline uint32_t Check(void* self, uint32_t eaxIn) {                          // call 0x0040B5D0 ; test al,al ; jz not-triggered ; mov al,1
    const uint32_t r = Target(self, eaxIn);
    return (r & 0xFF) == 0 ? (r & 0xFFFFFF00u) : ((r & 0xFFFFFF00u) | 1u);
}
} // namespace

uint32_t __fastcall ZInputAction_CheckAction(void* self, uint32_t entryEax) {
    const uint32_t b42 = h2::rd<uint8_t>(self, 0x42);
    uint32_t hi = entryEax & 0xFFFFFF00u;
    if (b42 & 4) return hi;
    if (h2::rd<uint8_t>(self, 0x4D) != 0) {
        void* const sys = h2::gp(0x006A8C64);                                 // mov eax,[0x006A8C64] (EAX = the pointer; only AL is written afterwards)
        hi = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(sys)) & 0xFFFFFF00u;
        void* const eng = h2::rdp(sys, 0x98);
        if (h2::rd<uint8_t>(eng, 0xBAB) == 0) return hi;
    } else {
        void* const sys = h2::gp(0x006A8C64);
        if (h2::rd<uint8_t>(sys, 0x193A) != 0 && (b42 & 8) == 0) return hi;
        void* const eng = h2::rdp(sys, 0x98);
        if (h2::rd<uint8_t>(eng, 0xBAB) != 0) return hi;
    }
    if (h2::rd<uint8_t>(self, 0x19) & 1) return hi;
    if (h2::rd<uint8_t>(self, 0x14) == 0) return hi;
    h2::callThis<uint32_t>(0x0040B9F0, self);                                // result unused: EAX is reloaded from [this+0x45]
    const uint32_t k = h2::rd<uint32_t>(self, 0x45);
    const uint32_t b43 = h2::rd<uint8_t>(self, 0x43);
    const uint32_t kHi = k & 0xFFFFFF00u;
    switch (k) {
    case 8:
        return (b43 & 0x40) ? Check(self, k) : kHi;
    case 2: {
        const uint32_t al = h2::rd<uint8_t>(self, 0x42);                      // mov al,[esi+0x42] ; test al,al ; jns not-triggered
        return (al & 0x80) ? Check(self, kHi | al) : kHi;
    }
    case 4:
        return (b43 & 1) ? Check(self, k) : kHi;
    case 3:
        return (b43 & 2) ? Target(self, k) : kHi;
    case 5:
        return (b43 & 4) ? Target(self, k) : kHi;
    case 6:
        return (b43 & 0x20) ? Target(self, k) : kHi;
    case 7:
        if (b43 & 8) return Target(self, k);                                  // else: falls to the general case (k is neither 6 nor 1)
        break;
    case 1:
        if (b43 & 0x10) return Target(self, k);
        break;
    default:
        break;
    }
    void* const o = h2::rdp(self, 0x25);
    const uint32_t r = ZInputAction_CheckAction_VcallEax(o, 0x14, h2::rd<uint32_t>(o, 0));   // vtable slot 5, EAX = the vtable pointer
    if (r == 0) return Target(self, 0);
    const uint32_t kAgain = h2::rd<uint32_t>(self, 0x45);                     // mov edi,[esi+0x45]
    const uint32_t r2 = Target(self, r);
    uint32_t al = r2 & 0xFF;
    al &= (kAgain != 7) ? 1u : 0u;
    const uint32_t cl = h2::rd<uint8_t>(self, 0x42);
    al &= (kAgain != 1) ? 1u : 0u;
    al &= (cl >> 4);
    al &= 1u;
    return (r2 & 0xFFFFFF00u) | al;
}

} // namespace h2::impl
