// FUN_00404bf0 -- 0x00404BF0 -- configreader.cpp (module guess, census r1225; referenced only from data: slots of the tables at 0x0063B5B0 / 0x0063B630,
// dwords 0x0063B5CC / 0x0063B64C; no direct caller): hands four dwords of this (+0xE8, +0xEC, +0xF0, +0xF4) to the object at
// [g_pSysInterface+0x189C] as entries 0..3 with mode 2: o->vf58(i, this->field[i], 2) (+0xE8), re-reading g_pSysInterface and the object before every
// call; nothing when the object is null.
//
//   uint32_t __thiscall FUN_00404bf0(void* this);      // plain RET, no stack argument; ECX read first (`mov esi,ecx`, ECX then loaded): thiscall
//
// EAX AT THE RET: object null: g_pSysInterface (the pointer loaded first, still in EAX); else the last vf58's result. That call goes through the naked
// thunk FUN_00404bf0_Call58, which enters vf58 like the original: EAX = the field value pushed (the original's EAX at the call: callee-EAX rule),
// EDX = the receiver's vtable, ECX = the receiver.
// Pop counts: vf58 is called four times on the same slot of the same receiver (re-read from the same global; the mocks do not change it) with three
// pushes each, and the only epilogue is `pop esi ; ret`: same slot and receiver = same pop count, 12 pushes in all = pops 3 at each site (rule (bg):
// the four sites have one receiver and one slot, so the sum splits evenly). Receiver unknown: `receiver unknown slot 58` (object at
// [g_pSysInterface+0x189C]).
// Globals: 0x006A8C64 (read 4 times, pointer). Size 132 (0x00404BF0..0x00404C73).
// Verified in the function lab (tests/lab/FUN_00404bf0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// __fastcall(o = receiver, v = field value, i on the stack): o->vf58(i, v, 2) entered with EAX = v and EDX = [o] as in the original; returns vf58's EAX.
__declspec(naked) uint32_t __fastcall FUN_00404bf0_Call58(void* /*o*/, uint32_t /*v*/, uint32_t /*i*/) {
    __asm {
        mov  eax, edx
        push 2
        push eax
        push dword ptr [esp + 0Ch]
        mov  edx, dword ptr [ecx]
        call dword ptr [edx + 0E8h]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_00404bf0(void* self, void* /*edx*/) {
    void* g = h2::gp(0x006A8C64);
    void* o = h2::rdp(g, 0x189C);
    if (!o) return (uint32_t)(uintptr_t)g;
    FUN_00404bf0_Call58(o, h2::rd<uint32_t>(self, 0xE8), 0u);
    g = h2::gp(0x006A8C64);
    uint32_t v = h2::rd<uint32_t>(self, 0xEC);
    FUN_00404bf0_Call58(h2::rdp(g, 0x189C), v, 1u);
    g = h2::gp(0x006A8C64);
    v = h2::rd<uint32_t>(self, 0xF0);
    FUN_00404bf0_Call58(h2::rdp(g, 0x189C), v, 2u);
    g = h2::gp(0x006A8C64);
    v = h2::rd<uint32_t>(self, 0xF4);
    return FUN_00404bf0_Call58(h2::rdp(g, 0x189C), v, 3u);
}

} // namespace h2::impl
