// FUN_0048fa90 -- 0x0048FA90 -- cleanup of a checkvisible-family object (checkvisible.cpp, a vtable slot of two classes): walk the container object at this+0x76 and call slot 127 (0x1FC, one argument 1) on
// the engine object of every element, then call the container's slot 3 (0xC, no argument) and return its result.
//
//   uint32_t __thiscall FUN_0048fa90(void* this);                       // plain RET (no stack arguments); EAX = the result of container->vf3() (full EAX, callee-EAX rule)
//
//   c = [this+0x76];                                                    // the container (a pointer, never null in a working game: the tail would dereference it)
//   if (c != 0) {
//       c->vf18(&it);                                                    // slot 18 (0x48), one pushed arg, result ignored;  it = the original's 12-byte frame area at [esp+4] (`sub esp,0xC`), the callees write it
//       v = c->vf20(&it);                                                // slot 20 (0x50), one pushed arg; EAX at the call = the vtable pointer ([ecx]); the RESULT is the next element id, used below
//       while (it.dword0 != 0) {                                         // `mov ecx,[esp+4] ; test ecx,ecx ; jz tail`, loop head 0x0048FAC0 (preceded by the 4-byte filler `lea esp,[esp]` at 0x0048FABC)
//           o = 0x00424330([[g_pSysInterface]+0x98], v);                  // __thiscall, 1 stack arg (the pushed EAX = v), result tested
//           if (o != 0) o->vf127(1);                                      // slot 127 (0x1FC), one pushed arg
//           c = [this+0x76];  v = c->vf20(&it);                           // re-read of the container pointer, slot 20 again
//       }
//   }
//   c = [this+0x76];  return c->vf3();                                   // slot 3 (0xC), NO pushed argument; EAX at the call = the vtable pointer; its result is the function's EAX
//
// Callee-EAX: both slot-20 calls and the slot-3 call go through naked thunks entering with EAX = the vtable pointer exactly as the original (the slot-20 result reaches the argument of 0x00424330, the
// slot-3 result is the function's EAX); the lab mocks of slots 20 and 3 are naked pass-throughs. 0x00424330 is `mov ecx,[ecx+4] ; jmp 0x00428470` and writes all of EAX (see sibling verified files).
// Receiver class unknown for slots 18 / 20 / 3 (the object at this+0x76 is a container whose class was not identified; the wide set of slot 18 is [0..5,7] over every vtable, 19 tables match the pop shape 1/1
// with slot 3 = 0): receiver unknown slot 18, 20, 3, 127 (slot 127's receiver is the result of 0x00424330). Every push is consumed by its own call and the epilogue is `pop esi ; add esp,0xc ; ret`
// (stack-relative: sensitive), so one pop count fits each call; not converted to a naked body.
// PADDING INSIDE THE SIZE: `lea esp,[esp]` (4 bytes) at 0x0048FABC, the loop-head alignment filler, EXECUTED once (fall-through into the loop), skipped on the back edge; this C++ does not reproduce it.
// Global read: g_pSysInterface 0x006A8C64 (pointer, unchecked), re-read in every loop iteration. x87: none. The null-container path (c == 0 -> tail -> `mov eax,[ecx]` with ECX = 0) faults in the original and is not driven.
// Verified in the function lab (tests/lab/FUN_0048fa90.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,[ecx] ; push p ; call [eax+0x50]
__declspec(naked) uint32_t __stdcall F8F_CallSlot20(void* /*obj*/, void* /*p*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 0x50]
        ret  8
    }
}
// mov ecx,obj ; mov eax,[ecx] ; call [eax+0xC]
__declspec(naked) uint32_t __stdcall F8F_CallSlot3(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        call dword ptr [eax + 0xC]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_0048fa90(void* self, void* /*edx*/) {
    uint8_t it[12];                                                    // the original's frame area (sub esp,0xC): the callees write through &it
    void* c = h2::rdp(self, 0x76);
    if (c != nullptr) {
        h2::vcall<uint32_t>(c, 18, static_cast<void*>(it));
        c = h2::rdp(self, 0x76);
        uint32_t v = F8F_CallSlot20(c, it);
        while (h2::rd<uint32_t>(it, 0) != 0u) {
            void* const sys = h2::gp(0x006A8C64);
            void* const eng = h2::rdp(sys, 0x98);
            void* const o = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x00424330, eng, v)));
            if (o != nullptr) h2::vcall<uint32_t>(o, 127, 1u);
            c = h2::rdp(self, 0x76);
            v = F8F_CallSlot20(c, it);
        }
    }
    c = h2::rdp(self, 0x76);
    return F8F_CallSlot3(c);
}

} // namespace h2::impl
