// ZParticleBox vtable slot 55 -- 0x0044ACD0 -- draw/debug hook: tell the render context `obj` the box matrix (this->0x8 + 0x40), refresh the box via 0x0044A940, then pass the box's two
// descriptor words to the context together with a zeroed 12-byte vector and the tag 0x501502F9.
//
//   uint32_t __thiscall ZParticleBox_vf055(ZParticleBox* this, void* obj, uint32_t a2, uint32_t a3, uint32_t a4);   // RET 0x10 (a2 is not read); EAX = the EAX of the slot-98 virtual call
//
// 1. obj.vf88(0, a3, a4, this->0x8 + 0x40)       (vtable slot 0x160/4 = 88; result ignored: overwritten by `mov eax,[esi+0x54]`; this->0x8 is read BEFORE step 2)
// 2. callThis(0x0044A940, this)                  (__thiscall, no stack args, plain RET; result ignored)
// 3. float v[3] = {0, 0, 0};                     (the original's 12-byte local: `sub esp,0xc`; the three zero stores come right before the call)
//    return obj.vf98(this->0x38, a3, a4, &v, 0x501502F9, this->0x54)    (vtable slot 0x188/4 = 98, RET 0x18; vtable of obj RE-READ after step 2; this->0x38 and this->0x54 are read after step 2 too)
//
// EAX AT THE RET: the result of the slot-98 virtual call stays in EAX. The class of `obj` is not identified (it is not a ZGEOM-derived object: ZGEOM's slot 88 takes one argument), so the
// callee of slot 98 could not be read; if it ever returns without writing EAX, the original hands back its EAX AT THE CALL, which is this->0x38 (`mov eax,[esi+0x38]` is the last write
// before the call). The call therefore goes through a small naked thunk that loads EAX with this->0x38 first (CallSlot98Eax), exactly as the original has it; it is harmless when the
// callee writes EAX itself. R2: the local is 12 bytes in the original and the original has no more room behind it (the return address follows), so a callee can write at most 12 bytes.
// Verified in the function lab (tests/lab/ZParticleBox_vf055.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, obj ; mov edx, [ecx] ; mov eax, eaxIn ; push a6..a1 ; call [edx+0x188]   -- virtual slot 98 of `obj` with 6 stack arguments, EAX preloaded as in the original.
// Stack on entry: [esp+4]=obj [esp+8]=eaxIn [esp+12]=a1 ... [esp+32]=a6.
__declspec(naked) uint32_t __stdcall ZParticleBox_vf055_CallSlot98Eax(void* obj, uint32_t eaxIn, uint32_t a1, uint32_t a2, uint32_t a3, const void* a4, uint32_t a5, uint32_t a6) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        mov  eax, [esp + 8]
        push dword ptr [esp + 32]
        push dword ptr [esp + 32]
        push dword ptr [esp + 32]
        push dword ptr [esp + 32]
        push dword ptr [esp + 32]
        push dword ptr [esp + 32]
        call dword ptr [edx + 0x188]
        ret  32
    }
}
} // namespace

uint32_t __fastcall ZParticleBox_vf055(void* self, void* /*edx*/, void* obj, uint32_t /*a2*/, uint32_t a3, uint32_t a4) {
    const void* const mat = reinterpret_cast<const void*>(static_cast<uintptr_t>(rd<uint32_t>(self, 0x8) + 0x40u));
    h2::vcall<uint32_t>(obj, 88, 0u, a3, a4, mat);
    h2::callThis<uint32_t>(0x0044A940, self);
    const uint32_t w54 = rd<uint32_t>(self, 0x54);
    const uint32_t w38 = rd<uint32_t>(self, 0x38);
    uint32_t v[3] = {0u, 0u, 0u};                              // 12 bytes, as in the original frame
    return ZParticleBox_vf055_CallSlot98Eax(obj, w38, w38, a3, a4, static_cast<const void*>(&v[0]), 0x501502F9u, w54);
}

} // namespace h2::impl
