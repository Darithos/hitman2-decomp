// CCutSequenceObjects_LoadInit -- 0x00496C10 -- register this cut-sequence objects event with the scene: ask the scene object (virtual slot 19, 0x4C) of the engine data base to
// handle the class-name record 0x00688840 for this event's geometry ref. Vtable slot at 0x0064C54C; no direct caller.
//
//   uint32_t __thiscall CCutSequenceObjects_LoadInit(void* this);   // plain RET (no stack argument); EAX = the result of the virtual call, in full (see below)
//
//   scene = 0x00422270([[g_pSysInterface]+0x98]);          // `mov eax,[0x6a8c64] ; mov ecx,[eax+0x98] ; call 0x00422270` (`lea eax,[ecx+0x1c4b] ; ret`): __thiscall, no stack argument, plain RET
//   geom  = [this+0x6E];  sys = [0x006A8C64];              // g_pSysInterface is read a SECOND time AFTER the call (`mov edx,[0x6a8c64]`), the geometry pointer before it
//   vt = [scene];                                          // `mov ebx,[esi]`, read before the second call
//   ref = 0x00424310([sys+0x98], geom);                    // ZEngineDataBase::GeomPtrToRef: __thiscall, one stack argument, RET 4 (`mov ecx,[ecx+4] ; jmp 0x004283E0` -> RET 4)
//   return vt[0x4C/4](scene, 0x00688840, ref);             // `push ref ; push 0x688840 ; mov ecx,esi ; call [ebx+0x4c]`: __thiscall, two stack arguments (the address of the global record
//                                                          // first), RET 8 (stack balance)
//
// EAX AT THE RET = the result of the virtual call, and EAX at that call = `ref` (the result of 0x00424310, untouched by the pushes): a callee that returns without writing EAX hands
// `ref` back (callee-EAX rule), so the call goes through a naked thunk that loads ECX = scene, EAX = ref and the two arguments; the lab mock is a naked pass-through.
// 0x00688840 is passed as an ADDRESS (h2::gaddr), nothing is read there. Verified in the function lab (tests/lab/CCutSequenceObjects_LoadInit.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; push a2 ; push a1 ; call fn   -- a __thiscall callee with TWO stack arguments (RET 8) that may return without writing EAX.
__declspec(naked) uint32_t __stdcall CCutSequenceObjects_LoadInit_CallThisEax2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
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
inline uint32_t u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall CCutSequenceObjects_LoadInit(void* self, void* /*edx*/) {
    void* const sys1 = h2::gp(0x006A8C64);
    void* const scene = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x00422270, h2::rdp(sys1, 0x98))));
    const uint32_t geom = h2::rd<uint32_t>(self, 0x6E);
    void* const sys2 = h2::gp(0x006A8C64);
    void** const vt = reinterpret_cast<void**>(static_cast<uintptr_t>(h2::rd<uint32_t>(scene, 0)));
    const uint32_t ref = h2::callThis<uint32_t>(0x00424310, h2::rdp(sys2, 0x98), geom);
    return CCutSequenceObjects_LoadInit_CallThisEax2(reinterpret_cast<uintptr_t>(vt[0x4C / 4]), u32(scene), ref, u32(h2::gaddr(0x00688840)), ref);
}

} // namespace h2::impl
