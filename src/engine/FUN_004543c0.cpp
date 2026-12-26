// FUN_004543c0 -- 0x004543C0 -- replace the handle at this+0x30 through the pool object g_pSysInterface+0x189C (vtable slot 66) and mark this object dirty (bit 0 of [this+0x3C]).
//
//   uint32_t __thiscall FUN_004543c0(void* this, uint32_t a1);        // RET 4; EAX = the result of the virtual call (the callee's EAX, see below)
//
//   pool = [[0x006A8C64] + 0x189C];                                // g_pSysInterface: global POINTER, read unchecked
//   r = pool->vf66([this+0x30], a1);                                // call [[pool]+0x108]; ECX = pool; pushes a1 then [this+0x30] (so [this+0x30] is the FIRST argument); EDX = the vtable pointer
//   [this+0x30] = r;   [this+0x3C] |= 1;                          // `or dword ptr [esi+0x3C],1`
//   return r;
// Convention: ECX is saved in ESI and the function ends in `ret 4` with the argument read at [esp+8] after one push: __thiscall with one stack argument. Callers 0x004A3304 / 0x004A3D65 /
// 0x004A64E3 (GetValues / FrameUpdate): `mov ecx,<object> ; push <value> ; call`.
// Callee arity: the call is followed by `pop esi ; ret 4`, which only works with a balanced stack, so slot 66 pops exactly the 2 pushed arguments (RET 8).
// EAX AT THE RET: the virtual call's EAX is neither overwritten nor modified afterwards (`mov [esi+0x30],eax` and the `or` on memory leave EAX alone), so the callee may hand back the EAX it was
// entered with (`mov eax,[esi+0x30]`, the value pushed last): the pool is a loaded pointer (any class), so the call goes through a naked thunk that loads ECX, EDX and EAX like the original.
// Global read: 0x006A8C64 (pointer; read once). Verified in the function lab (tests/lab/FUN_004543c0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,pool ; mov eax,eaxIn ; mov edx,[ecx] ; push a1 ; push cur ; call [edx+0x108]       (callee pops 8)
__declspec(naked) uint32_t __stdcall F004543c0_Call108(void* /*pool*/, uint32_t /*eaxIn*/, uint32_t /*cur*/, uint32_t /*a1*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        call dword ptr [edx + 0x108]
        ret  16
    }
}
} // namespace

uint32_t __fastcall FUN_004543c0(void* self, void* /*edx*/, uint32_t a1) {
    void* const pool = h2::rdp(h2::gp(0x006A8C64), 0x189C);
    const uint32_t cur = h2::rd<uint32_t>(self, 0x30);
    const uint32_t r = F004543c0_Call108(pool, cur, cur, a1);
    h2::wr<uint32_t>(self, 0x30, r);
    h2::wr<uint32_t>(self, 0x3C, h2::rd<uint32_t>(self, 0x3C) | 0x1u);
    return r;
}

} // namespace h2::impl
