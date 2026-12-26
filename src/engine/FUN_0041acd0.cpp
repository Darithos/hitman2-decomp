// FUN_0041acd0 -- 0x0041ACD0 -- vtable slot 51 of the heap-wrapper classes (0x0063C144 / 0x0063C224): release a handle: if the handle pool [this+4] accepts it, clear
// its table entry ([this+0x28][mask & handle] = 0xFFFFFFFF) and succeed.
//
//   bool __thiscall FUN_0041acd0(void* this, uint32_t handle);         // RET 4; the original defines only AL (see EAX), declared uint32_t + entryEax
//
//   pool = [this+4];  if (pool == 0) { AL = 1; return; }
//   if (pool->vf004(handle) == 0 [AL only]) { AL = 0; return; }       // vtable slot 4 (+0x10) of the pool object, __thiscall, RET 4
//   mask = [[this+4]+0x10];  tbl = [this+0x28];  tbl[mask & handle] = 0xFFFFFFFF;  AL = 1;
//
// EAX (bits 8..31 are NOT written by the original on any path; callers see whatever is there):
//   pool == 0:            (entryEax & 0xFFFFFF00) | 1                   (EAX untouched by the function, `mov al,1`)
//   slot-4 AL == 0:       (slot-4 EAX at its return & 0xFFFFFF00)        (`xor al,al` after the call: the callee's upper bits stay)
//   success:              (tbl pointer [this+0x28] & 0xFFFFFF00) | 1    (`mov eax,[esi+0x28]` is the last write to EAX before `mov al,1`)
// The pool object is the class made at 0x0041A86B (ctor 0x005B0130, vtable 0x0065F244): its slot 4 is 0x005B04E0, which leaves a PARTIAL EAX (`xor al,al` / `mov al,1` after
// `not eax` / the result of another call), so the call goes through a naked thunk that loads ECX and EAX (= the vtable pointer, as the original's `mov eax,[ecx]`) like the
// original (callee-EAX rule); the second parameter is entryEax (the hook stub copies the caller's EAX into EDX).
// Verified in the function lab (tests/lab/FUN_0041acd0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx,obj ; mov eax,[ecx] ; push a1 ; call [eax + slot*4]  -- the original's exact register state at a virtual call; returns the callee's EAX untouched.
__declspec(naked) uint32_t __stdcall FUN_0041acd0_VCallEax1(void* /*obj*/, uint32_t /*slot*/, uint32_t /*a1*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [esp + 8]
        mov  eax, [ecx]
        push dword ptr [esp + 12]
        call dword ptr [eax + edx*4]
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_0041acd0(void* self, uint32_t entryEax, uint32_t handle) {
    if (rdp(self, 4) == nullptr) return (entryEax & 0xFFFFFF00u) | 1u;
    const uint32_t r = FUN_0041acd0_VCallEax1(rdp(self, 4), 4, handle);
    if ((r & 0xFFu) == 0) return r & 0xFFFFFF00u;
    const uint32_t mask = rd<uint32_t>(rdp(self, 4), 0x10);
    void* const tbl = rdp(self, 0x28);
    wr<uint32_t>(tbl, static_cast<uintptr_t>(mask & handle) * 4, 0xFFFFFFFFu);
    return (static_cast<uint32_t>(reinterpret_cast<uintptr_t>(tbl)) & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
