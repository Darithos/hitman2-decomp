// FUN_0049ab60 -- 0x0049AB60 -- eventsbase.cpp method (an End / cleanup of an event class, no name known): unregister the object held at this+0x76 with the system interface, delete it,
// then send a message string to the console-like object at g_pSysInterface+0x1704.
//
//   uint32_t __thiscall FUN_0049ab60(void* this);          // plain RET, no stack argument; EAX = the result of the last virtual call (see below)
//
//   sys = [0x006A8C64];                                    // g_pSysInterface (pointer global); tested for null ONLY here
//   if (sys) { sys->vtable[0x110 / 4](this->0x76); sys = [0x006A8C64]; }       // 1 stack argument (RET 4: the function's `ret` is plain, so every push is popped by its callee)
//   obj = this->0x76;                                      // re-read from memory after the call
//   if (obj) { obj->vtable[0](1); sys = [0x006A8C64]; }    // scalar deleting destructor, flag 1 (RET 4)
//   console = *(void**)(sys + 0x1704);                     // sys is the LAST value read: with a null global the original reads address 0x1704 (crash): not drivable in the lab
//   return console->vtable[0x14 / 4](0x006891E8);          // 1 stack argument (a string), RET 4
//
// EAX AT THE RET: the result of the last virtual call (the console object's class is not known), preceded by `mov eax,[ecx]` (= the vtable pointer): a callee that returns without writing EAX hands
// back the vtable pointer, so the call goes through a naked thunk with EAX preloaded; the lab mock is a naked pass-through. The two earlier virtual calls leave EAX overwritten (not returned).
// The vtable address stored by the constructor of this class is not known: slot numbers are relative to the vtable of each receiver object (g_pSysInterface: slot 68, the member object: slot 0,
// the console object: slot 5). Global reads: 0x006A8C64, up to four times. Verified in the function lab (tests/lab/FUN_0049ab60.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push arg ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method with ONE stack argument that may return without writing EAX
__declspec(naked) uint32_t __stdcall FUN_0049ab60_CallEax1(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*arg*/) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
uint32_t FUN_0049ab60_Bits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall FUN_0049ab60(void* self, void* /*edx*/) {
    void* sys = h2::gp(0x006A8C64);
    if (sys) {
        const uint32_t member = h2::rd<uint32_t>(self, 0x76);
        h2::vcall<uint32_t>(sys, 68, member);                         // call [eax+0x110]
        sys = h2::gp(0x006A8C64);
    }
    void* const obj = h2::rdp(self, 0x76);
    if (obj) {
        h2::vcall<uint32_t>(obj, 0, 1u);                              // call [edx]: scalar deleting destructor, flag 1
        sys = h2::gp(0x006A8C64);
    }
    void* const console = h2::rdp(sys, 0x1704);
    const uint32_t vtable = h2::rd<uint32_t>(console, 0);              // mov eax,[ecx]
    const uintptr_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vtable)), 0x14);       // call [eax+0x14]
    return FUN_0049ab60_CallEax1(fn, FUN_0049ab60_Bits(console), vtable, 0x006891E8u);
}

} // namespace h2::impl
