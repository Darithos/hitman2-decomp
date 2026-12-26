// ZSNDOBJ_Stop -- 0x00454950 -- stop the sound: tell the sound manager to stop the voice handle at +0x1C (when there is a manager), then clear the playing flag at +0x20.
//
//   uint32_t __thiscall ZSNDOBJ_Stop(void* this);               // plain RET, no stack argument; EAX = see below
//
//   sys = [0x006A8C64];  mgr = [sys + 0x189C];                  // g_pSysInterface (global POINTER, unchecked), then the sound manager pointer (may be null)
//   if (mgr != 0) mgr.vf20([this+0x1C]);                         // call [vtable+0x50], one stack argument, the callee pops it
//   [this+0x20] = 0;                                             // byte store
//   return eax;
//
// EAX AT THE RET: mgr == null -> EAX = sys (the global's value, `mov eax,[0x6A8C64]` is the last write); otherwise EAX = the virtual call's result. The receiver is a loaded pointer (any class), so
// the call goes through a naked thunk that loads ECX, EDX (= the vtable) and EAX (= the handle, the value the original has in EAX at the call); the lab mock sometimes returns its entry EAX
// unchanged. Slot arity (1 stack argument, RET 4) is inferred from the single push and the missing `add esp`.
// Callers: 0x004A7FBA (Stop), 0x0045499E (Activate), 0x004A6CB9 / 0x004AAC1F (FrameUpdate): `mov ecx,esi ; call`.
// Verified in the function lab (tests/lab/ZSNDOBJ_Stop.cpp), the null-manager path included. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,h ; mov edx,[ecx] ; push eax ; call [edx+0x50]
__declspec(naked) uint32_t __stdcall ZSNDOBJ_Stop_CallVf20(void* /*obj*/, uint32_t /*h*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push eax
        call dword ptr [edx + 0x50]
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZSNDOBJ_Stop(void* self, void* /*edx*/) {
    void* const sys = h2::gp(0x006A8C64);
    void* const mgr = h2::rdp(sys, 0x189C);
    uint32_t eax = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(sys));
    if (mgr != nullptr) {
        const uint32_t h = h2::rd<uint32_t>(self, 0x1C);
        eax = ZSNDOBJ_Stop_CallVf20(mgr, h);
    }
    h2::wr<uint8_t>(self, 0x20, 0u);
    return eax;
}

} // namespace h2::impl
