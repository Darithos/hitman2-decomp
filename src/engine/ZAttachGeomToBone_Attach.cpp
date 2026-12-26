// ZAttachGeomToBone::Attach -- 0x004B2960 -- (zattachgeomtobone.cpp) once: mark `attached` (this+0x82), resolve the geometry reference this+0x76 with the helper object g_pSysInterface+0x98
// (0x00424330) and tell the bone object this+0x83 to attach it (its virtual slot 157).
//
//   uint32_t __thiscall ZAttachGeomToBone_Attach(void* this);       // plain RET, no stack argument; EAX see below (entryEax)
//
//   if (this[0x82] != 0) return (callerEAX & 0xFFFFFF00) | this[0x82];       // `mov al,[esi+0x82]` only writes AL
//   if (this[0x83] == 0) return 0;                                           // EAX = the tested dword = 0 (unaligned dword at +0x83)
//   this[0x82] = 1;
//   obj = 0x00424330([g_pSysInterface+0x98], this[0x76]);                    // thiscall, one stack argument; the result is dereferenced (obj+8)
//   if (this[0x7E] == 1) 0x005BE310(obj[8], 1);                              // thiscall, RET 4 (one argument); result ignored
//   bone = this[0x83];
//   return bone.vf157(obj[8], this[0x7A], 0, 0);                             // slot 157 (0x274), FOUR stack arguments; EAX AT THE CALL = obj[8] (`mov eax,[edi+8]`)
//
// Callee-EAX rule: the slot-157 result is the function's EAX in full, so the call goes through a naked preload thunk (ECX = bone, EAX = obj[8], four stack arguments); the lab mock is a naked
// pass-through. The slot's receiver is the object stored at this+0x83 (class not named: `receiver unknown slot 157`); the four pushes (0, 0, this[0x7A], obj[8]) are exactly its four arguments
// (RET 0x10), nothing is left over. 0x00424330 = `mov ecx,[ecx+4] ; jmp 0x00428470` (writes all of EAX on both its paths, see ZItem_vf177).
// Global: g_pSysInterface 0x006A8C64 (pointer, read once after the store of `attached`). Fields at +0x82 / +0x83 / +0x7A / +0x7E are unaligned dwords.
// Verified in the function lab (tests/lab/ZAttachGeomToBone_Attach.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push a4..a1 ; mov ecx,ecxv ; mov eax,eaxIn ; call fn   (__thiscall, FOUR stack arguments, may return without writing EAX)
__declspec(naked) uint32_t __stdcall ZAttachGeomToBone_Attach_T4(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*a1*/, uint32_t /*a2*/, uint32_t /*a3*/, uint32_t /*a4*/) {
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
} // namespace

uint32_t __fastcall ZAttachGeomToBone_Attach(void* self, uint32_t entryEax) {
    const uint32_t al = h2::rd<uint8_t>(self, 0x82);
    if (al != 0u) return (entryEax & 0xFFFFFF00u) | al;
    if (h2::rd<uint32_t>(self, 0x83) == 0u) return 0u;
    const uint32_t ref = h2::rd<uint32_t>(self, 0x76);
    h2::wr<uint8_t>(self, 0x82, 1u);
    const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const obj = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x00424330, helper, ref)));
    if (h2::rd<uint32_t>(self, 0x7E) == 1u) h2::callThis<uint32_t>(0x005BE310, h2::rdp(obj, 8), 1u);
    const uint32_t a2 = h2::rd<uint32_t>(self, 0x7A);
    void* const bone = h2::rdp(self, 0x83);
    const uint32_t vt = h2::rd<uint32_t>(bone, 0);
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 157u * 4u);     // slot 157 (0x274); stored vtable not known (receiver is a field)
    const uint32_t o8 = h2::rd<uint32_t>(obj, 8);
    return ZAttachGeomToBone_Attach_T4(fn, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(bone)), o8, o8, a2, 0u, 0u);
}

} // namespace h2::impl
