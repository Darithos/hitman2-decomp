// ZBoxPrimitive vtable slot 210 -- 0x0044C180 -- (re)initialise a box primitive: one virtual call, one direct call, then a tail jump through the vtable.
// ALSO called directly (`jmp 0x0044C180`) by ZBloodSplatters_vf082, ZBloodStains_vf082 and ZBulletMarks_vf082 with THEIR objects as `this`.
//
//   uint32_t __thiscall ZBoxPrimitive_vf210(void* this);        // RET 0 (every slot-128 target in the vtables that matter is a plain `ret`); EAX = the slot-128 target's EAX
//
//   this.vf62(0x10, 0);                       // +0xF8, 2 stack args (0x10 is pushed LAST = first); EAX at the call = the vtable pointer; target 0x0043D610 (RET 8) in all four classes
//   0x00455290(this);                         // __thiscall, RET 0: `mov ecx,[ecx+8]; test [ecx+0x3C],0x40000000; jz ret; push 0; push 0x2000000; call 0x005BBFA0; ret`
//                                             //   -> LEAKY: when the flag is clear it returns the EAX it was entered with (the vf62 result)
//   return this.vf128();                      // `mov edx,[esi]; mov ecx,esi; pop esi; jmp [edx+0x200]`: tail jump, no arguments pushed, EAX = 0x00455290's EAX
//
// Slot 128 targets (data/vtables_raw.json): ZBoxPrimitive 0x004552B0, ZBloodSplatters/ZBloodStains 0x0044D3B0, ZBulletMarks 0x0044D5F0: all RET 0 (read from the exe), which is why
// this thunk pops nothing.
// EAX chain (callee-EAX rule): vf62 gets EAX = vtable pointer; its result is the EAX 0x00455290 starts with; the result of that is the EAX the tail target starts with. The three
// calls go through naked thunks that load ECX and EAX like the original; the lab mocks of 0x00455290 and of the two slots sometimes return their entry EAX unchanged.
// Not checkable by the lab: EDX at the tail target (the vtable pointer in the original).
// Verified in the function lab (tests/lab/ZBoxPrimitive_vf210.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- __thiscall callee without stack arguments (RET 0)
__declspec(naked) uint32_t __stdcall ZBoxPrimitive_vf210_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
// TWO stack arguments (a0 = the first C argument, pushed last), RET 8 callee
__declspec(naked) uint32_t __stdcall ZBoxPrimitive_vf210_CallEax2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a0, uint32_t a1) {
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
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
uintptr_t slotFn(const void* obj, unsigned slot) {
    return static_cast<uintptr_t>(h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::rd<uint32_t>(obj, 0))), slot * 4));
}
} // namespace

uint32_t __fastcall ZBoxPrimitive_vf210(void* self, void* /*edx*/) {
    uint32_t eax = h2::rd<uint32_t>(self, 0);                                                      // mov eax,[esi]
    eax = ZBoxPrimitive_vf210_CallEax2(slotFn(self, 62), ptrBits(self), eax, 0x10u, 0u);
    eax = ZBoxPrimitive_vf210_CallEax0(h2::resolveCall(0x00455290), ptrBits(self), eax);
    return ZBoxPrimitive_vf210_CallEax0(slotFn(self, 128), ptrBits(self), eax);                    // mov edx,[esi] ... jmp [edx+0x200]
}

} // namespace h2::impl
