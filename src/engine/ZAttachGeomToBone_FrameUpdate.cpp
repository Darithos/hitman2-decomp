// ZAttachGeomToBone::FrameUpdate -- 0x004B28F0 -- (zattachgeomtobone.cpp) like ZAttachGeomToBone_Attach (0x004B2960) but without the "bone present" test, followed by a call of this.vf23(0x10, 0).
//
//   uint32_t __thiscall ZAttachGeomToBone_FrameUpdate(void* this);   // plain RET, no stack argument; EAX see below (entryEax)
//
//   if (this[0x82] != 0) return (callerEAX & 0xFFFFFF00) | this[0x82];       // `mov al,[esi+0x82]` only writes AL
//   this[0x82] = 1;
//   obj = 0x00424330([g_pSysInterface+0x98], this[0x76]);                    // thiscall, one stack argument; the result is dereferenced (obj+8)
//   if (this[0x7E] == 1) 0x005BE310(obj[8], 1);                              // thiscall, one argument (RET 4); result ignored
//   r = this[0x83].vf157(obj[8], this[0x7A], 0, 0);                          // slot 157 (0x274), FOUR stack arguments; EAX AT THE CALL = obj[8]
//   return this.vf23(0x10, 0);                                               // slot 23 (0x5C), arguments (0x10, 0) (`push 0 ; push 0x10`); EAX AT THE CALL = r (the vf157 result, untouched)
//
// Callee-EAX rule: both virtual results can reach EAX, so both calls go through naked preload thunks (EAX = obj[8] for vf157, EAX = r for vf23); the lab mocks are naked pass-throughs.
// Receivers: slot 157 = the object at this+0x83 (class not named: `receiver unknown slot 157`; the four pushes are exactly its four arguments, RET 0x10); slot 23 = `this` itself (two pushes =
// its two arguments). Global: g_pSysInterface 0x006A8C64 (pointer). Fields at +0x82 / +0x83 / +0x7A / +0x7E are unaligned.
// Verified in the function lab (tests/lab/ZAttachGeomToBone_FrameUpdate.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push a4..a1 ; mov ecx,ecxv ; mov eax,eaxIn ; call fn   (__thiscall, FOUR stack arguments, may return without writing EAX)
__declspec(naked) uint32_t __stdcall ZAttachGeomToBone_FrameUpdate_T4(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*a1*/, uint32_t /*a2*/, uint32_t /*a3*/, uint32_t /*a4*/) {
    __asm {
        push dword ptr [esp + 28]
        push dword ptr [esp + 28]
        push dword ptr [esp + 28]
        push dword ptr [esp + 28]
        mov  edx, [esp + 20]
        mov  ecx, [esp + 24]
        mov  eax, [esp + 28]
        call edx
        ret  28
    }
}
// push a2 ; push a1 ; mov ecx,ecxv ; mov eax,eaxIn ; call fn   (__thiscall, TWO stack arguments, may return without writing EAX)
__declspec(naked) uint32_t __stdcall ZAttachGeomToBone_FrameUpdate_T2(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*a1*/, uint32_t /*a2*/) {
    __asm {
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        mov  edx, [esp + 12]
        mov  ecx, [esp + 16]
        mov  eax, [esp + 20]
        call edx
        ret  20
    }
}
} // namespace

uint32_t __fastcall ZAttachGeomToBone_FrameUpdate(void* self, uint32_t entryEax) {
    const uint32_t al = h2::rd<uint8_t>(self, 0x82);
    if (al != 0u) return (entryEax & 0xFFFFFF00u) | al;
    const uint32_t ref = h2::rd<uint32_t>(self, 0x76);
    h2::wr<uint8_t>(self, 0x82, 1u);
    const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const obj = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x00424330, helper, ref)));
    if (h2::rd<uint32_t>(self, 0x7E) == 1u) h2::callThis<uint32_t>(0x005BE310, h2::rdp(obj, 8), 1u);
    const uint32_t a2 = h2::rd<uint32_t>(self, 0x7A);
    void* const bone = h2::rdp(self, 0x83);
    const uint32_t vt = h2::rd<uint32_t>(bone, 0);
    const uint32_t fn157 = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 157u * 4u);
    const uint32_t o8 = h2::rd<uint32_t>(obj, 8);
    const uint32_t r = ZAttachGeomToBone_FrameUpdate_T4(fn157, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(bone)), o8, o8, a2, 0u, 0u);
    const uint32_t svt = h2::rd<uint32_t>(self, 0);
    const uint32_t fn23 = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(svt)), 23u * 4u);
    return ZAttachGeomToBone_FrameUpdate_T2(fn23, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), r, 0x10u, 0u);
}

} // namespace h2::impl
