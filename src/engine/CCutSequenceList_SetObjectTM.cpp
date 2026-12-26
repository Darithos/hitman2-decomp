// CCutSequenceList_SetObjectTM -- 0x004916F0 -- set the transform of a cut-sequence object: look the target up through the engine object (0x00424320 on g_pSysInterface+0x98), find the
// list's own object for it (0x00490AC0), and either forward (b, c) to that object's virtual slot 211 or apply them to the looked-up object with 0x005BC970.
//
//   uint32_t __thiscall CCutSequenceList_SetObjectTM(void* this, uint32_t a, uint32_t b, uint32_t c);     // RET 0xC; EAX = see below
//
//   s = 0x00424320(sys->0x98, a);                        // __thiscall, 1 stack arg (`mov ecx,[ecx+4] ; jmp 0x00428400`); result tested (null -> return 0, EAX = the zero result)
//   if (s == 0) return 0;
//   o = 0x00490AC0([s+0x54]);                            // __stdcall (RET 4, the callee never reads ECX although the caller loads ECX = this), writes all of EAX (0 or the object)
//   if (o != 0) return o.vf211(b, c);                    // call [edx+0x34C] (0x34C/4 = 211), 2 stack args; EAX at the call = o; EAX at the ret = the full vcall result
//   return 0x005BC970(s, b, c);                          // __thiscall (ECX = s), RET 8; EAX at the call = b (`mov eax,[esp+0x10]`); EAX at the ret = its full result
//
// Callee-EAX: the virtual slot's class is unknown and 0x005BC970 ends in a chain of calls, so both results (returned in EAX) go through naked preload thunks carrying the original's EAX
// (o, and b); the lab mocks are naked pass-throughs. The receiver `o` is a loaded pointer (any class), slot 211 is relative to its own vtable. Global 0x006A8C64 read once.
// Verified in the function lab (tests/lab/CCutSequenceList_SetObjectTM.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,o ; mov eax,o ; mov edx,[ecx] ; push c ; push b ; call [edx+0x34C]
__declspec(naked) uint32_t __stdcall CSLSO_Call211(void* /*o*/, uint32_t /*b*/, uint32_t /*c*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, ecx
        mov  edx, dword ptr [ecx]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        call dword ptr [edx + 0x34C]
        ret  12
    }
}
// mov ecx,s ; mov eax,b ; push c ; push b ; call 0x005BC970 (the resolved target comes as the 4th argument)
__declspec(naked) uint32_t __stdcall CSLSO_Call5BC970(void* /*s*/, uint32_t /*b*/, uint32_t /*c*/, uintptr_t /*target*/) {
    __asm {
        mov  edx, dword ptr [esp + 16]
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        push dword ptr [esp + 12]
        push eax
        call edx
        ret  16
    }
}
} // namespace

uint32_t __fastcall CCutSequenceList_SetObjectTM(void* self, void* /*edx*/, uint32_t a, uint32_t b, uint32_t c) {
    const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const s = h2::callThis<void*>(0x00424320, helper, a);
    if (s == nullptr) return 0u;
    void* const o = h2::callStd<void*>(0x00490AC0, h2::rd<uint32_t>(s, 0x54));
    if (o != nullptr) return CSLSO_Call211(o, b, c);
    return CSLSO_Call5BC970(s, b, c, h2::resolveCall(0x005BC970));
}

} // namespace h2::impl
