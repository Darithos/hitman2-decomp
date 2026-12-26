// ZRelayMessageList_FrameUpdate -- 0x004A1890 -- vtable method (slot 11) of ZRelayMessageList: when the system time has reached the list's trigger time, relay the messages and deactivate.
//
//   uint32_t __thiscall ZRelayMessageList_FrameUpdate(void* this);   // plain RET, no stack arguments; EAX = the __ftol result or the vf23 result (see below)
//
//   q = __ftol(float[this+0x7A] * float[0x0063BC1C]);                // `fld [esi+0x7a] ; fmul [0x63bc1c] ; call 0x005A145C`: x87 product (the constant is -1024.0f, .rdata), truncated
//   t = int32[this+0x7E] - q;                                         // read AFTER the call
//   if (int32[[0x006A8C64]+0x38] < t) return q;                       // signed `cmp [edx+0x38],ecx ; jl`; g_pSysInterface re-read after the call, a global pointer read unchecked
//   this->0x004A18D0(0);                                              // RelayMessage: __thiscall, one stack argument, RET 4; the result is dead
//   return this->vf23(0x10, 0);                                       // `mov eax,[esi] ; push 0 ; push 0x10 ; call [eax+0x5C]`: two stack arguments (RET 8, 0x0042C3A0 Deactivate)
//
// EAX at the ret: on the `jl` path EAX = the __ftol result (`sub ecx,eax` does not change EAX; __ftol writes all of EAX: `mov eax,[ebp-0xc]`); otherwise the vf23 result. Callee-EAX: the
// vf23 call is a virtual call whose result reaches EAX and the real target 0x0042C3A0 has paths that leave EAX as an earlier value, so the call goes through a naked preload thunk that
// enters with EAX = the vtable pointer (`mov eax,[esi]`), as the original does; 0x004A18D0 is dead-result.
// x87: the FLD / FMUL / __ftol sequence runs as the same instructions in a naked helper (a signalling NaN is quieted by FLD, the sticky flags and the live precision control act as in
// the game); __ftol is the real original code (a pure FISTP helper), called through h2::resolveCall, ST0 consumed. The constant at 0x0063BC1C is read by the helper itself.
// Convention: vtable data slot only (0x0064D164), asm-derived. Verified in the function lab (tests/lab/ZRelayMessageList_FrameUpdate.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;

namespace {
// q = fnFtol(float[obj+0x7A] * float[0x0063BC1C]): FLD m32 ; FMUL m32 ; call fnFtol (ST0 in, EAX out).
__declspec(naked) uint32_t __stdcall RF_Ftol(uintptr_t /*fnFtol*/, const void* /*obj*/) {
    __asm {
        mov  edx, dword ptr [esp + 8]
        mov  eax, dword ptr [esp + 4]
        fld  dword ptr [edx + 0x7A]
        fmul dword ptr ds:[0063BC1Ch]
        call eax
        ret  8
    }
}
// mov ecx,obj ; mov eax,[ecx] ; push 0 ; push 0x10 ; call [eax+0x5C]   (EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall RF_CallVf23(void* /*obj*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [ecx]
        push 0
        push 0x10
        call dword ptr [eax + 0x5C]
        ret  4
    }
}
} // namespace

uint32_t __fastcall ZRelayMessageList_FrameUpdate(void* self, void* /*edx*/) {
    const uint32_t q = RF_Ftol(h2::resolveCall(0x005A145C), self);
    const int32_t t = static_cast<int32_t>(rd<uint32_t>(self, 0x7E) - q);
    const void* const sys = h2::gp(0x006A8C64);
    if (static_cast<int32_t>(rd<uint32_t>(sys, 0x38)) < t) return q;
    h2::callThis<uint32_t>(0x004A18D0, self, 0u);
    return RF_CallVf23(self);
}

} // namespace h2::impl
