// ZHM2ScopeCamera_End -- 0x004F0AE0 -- (hm2scopecamera.cpp; no direct caller, vtable slot) stop the two sounds of the scope camera and tell the object at g_pSysInterface+0x1704 about it.
//
//   uint32_t __thiscall ZHM2ScopeCamera_End(void* this);        // plain RET, no stack argument; EAX = the result of the slot-5 call
//
//   if ([this+0x92] != 0) { 0x00592AF0([this+0x92]); [this+0x92] = 0; }        // StopSound: __stdcall, ONE stack argument (RET 4), ECX not read
//   if ([this+0x8E] != 0) { 0x00592AF0([this+0x92]); [this+0x8E] = 0; }        // sic: the original passes the (just re-read) +0x92 again, not +0x8E (the PS2 twin has the same quirk)
//   obj = [[0x006A8C64] + 0x1704];                                              // g_pSysInterface read once, unchecked pointer
//   return obj.vf5(0x0068C4CC);                                                 // `mov edx,[ecx] ; push 0x68C4CC ; call [edx+0x14]`: ONE stack argument (the ADDRESS of a global), ECX = obj
//
// EAX at the slot-5 call (R1 + callee-EAX): the last write of EAX before it is `mov eax,[this+0x8E]` (0 on the path that skips the second call) or the result of the second 0x00592AF0 call, so
// the call goes through a naked thunk that loads ECX, EDX and EAX like the original: eaxAtCall = ([this+0x8E] == 0) ? 0 : result of the second StopSound call. (StopSound writes all of EAX: its first
// instruction is `mov eax,[esp+4]`.) The receiver class of slot 5 is `receiver unknown` (an object stored in g_pSysInterface+0x1704); the call site pushes one dword and the function ends with
// `pop esi ; ret`, so only a callee popping exactly one dword fits the original.
// Global g_pSysInterface 0x006A8C64 is read once. Verified in the function lab (tests/lab/ZHM2ScopeCamera_End.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov edx,[ecx] ; mov eax,eaxIn ; push arg ; call [edx+0x14] ; ret 12      (EAX = the original's EAX at the call)
__declspec(naked) uint32_t __stdcall F0AE0_CallVf5(void* /*obj*/, uint32_t /*arg*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        mov  eax, [esp + 12]
        push dword ptr [esp + 8]
        call dword ptr [edx + 0x14]
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZHM2ScopeCamera_End(void* self, void* /*edx*/) {
    uint32_t eax = h2::rd<uint32_t>(self, 0x92);
    if (eax != 0u) {
        h2::callStd<uint32_t>(0x00592AF0, eax);
        h2::wr<uint32_t>(self, 0x92, 0u);
    }
    eax = h2::rd<uint32_t>(self, 0x8E);
    if (eax != 0u) {
        eax = h2::callStd<uint32_t>(0x00592AF0, h2::rd<uint32_t>(self, 0x92));
        h2::wr<uint32_t>(self, 0x8E, 0u);
    }
    void* const obj = h2::rdp(h2::gp(0x006A8C64), 0x1704);
    return F0AE0_CallVf5(obj, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x0068C4CC))), eax);
}

} // namespace h2::impl
