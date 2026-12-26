// ZEngineDataBase::CreateSoundGraph -- 0x00420110 -- forward to the sound object's vf37 when g_pSysInterface->0x189C is set (`jmp [edx+0x94]`, a computed tail jump).
//
//   uint32_t __thiscall ZEngineDataBase_CreateSoundGraph(ZEngineDataBase* this /*not used*/);     // RET, no stack arguments; EAX = see below
//
// sys = [0x006A8C64];                                       // g_pSysInterface (global POINTER, used unchecked); EAX = sys from here on
// snd = sys->0x189C;
// if (snd == 0) return sys;                                 // plain `ret`: EAX is still the pointer loaded by `mov eax,[0x006A8C64]`
// return snd.vf37();                                        // `mov edx,[ecx]; jmp [edx+0x94]`: ECX = snd, EDX = its vtable, EAX = sys (NOT the vtable pointer), no stack arguments
//
// ARITY: a tail call, so the target pops the arguments of THIS function, which has none (its only caller, 0x0041FA49, pushes nothing: `mov ecx,esi; call 0x00420110`); the target is RET 0.
// CALLEE-EAX: snd is a pointer loaded from memory (any class: slot 37 targets in the known vtables include 0x0043D130, 0x005AE000, 0x004652E0), a target that returns without writing EAX hands
// back the EAX it was entered with, which is `sys`; the original returns that. The call goes through a naked thunk (ECX = snd, EDX = vtable, EAX = sys) and the lab mock is a naked
// pass-through that sometimes returns its entry EAX.
// NOT checked by the lab: the stack depth seen by the target (a call instead of a jmp: one extra return address) and the real slot 37 bodies (mocked).
// Global read: 0x006A8C64 (pointer; the test gives it a mock block). Verified in the function lab (tests/lab/ZEngineDataBase_CreateSoundGraph.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

namespace {
// ecx = ecxv ; edx = edxv ; eax = eaxIn ; call fn      (__thiscall callee without stack arguments, RET 0; may hand EAX back untouched)
__declspec(naked) uint32_t __stdcall CreateSoundGraph_Call0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxv) {
    __asm {
        mov  ecx, [esp + 8]
        mov  edx, [esp + 16]
        mov  eax, [esp + 12]
        call dword ptr [esp + 4]
        ret  16
    }
}
uint32_t bits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZEngineDataBase_CreateSoundGraph(void* /*ecx*/, void* /*edx*/) {
    void* const sys = h2::gp(0x006A8C64);
    void* const snd = h2::rdp(sys, 0x189C);
    if (snd == nullptr) return bits(sys);
    const uint32_t vt = h2::rd<uint32_t>(snd, 0);
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(vt)), 0x94);
    return CreateSoundGraph_Call0(fn, bits(snd), bits(sys), vt);
}

} // namespace h2::impl
