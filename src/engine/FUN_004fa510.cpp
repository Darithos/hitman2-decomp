// FUN_004fa510 -- 0x004FA510 -- level-control method of c1_1.cpp (CLevelControl11 family, thiscall without stack arguments): run the shared base method 0x00506310(this), then drive the global-com
// object (0x00422260 on [g_pSysInterface]+0x98): slot 8 (0x68C708, 0x68CA38); then read an int variable with slot 34 (0x68CA18, &local, local preset to 0) and, when local <= 2, call 0x00507D10(this,
// 0x68CA20).
//
//   uint32_t __thiscall FUN_004fa510(void* this);        // plain RET, no stack argument
//
//   0x00506310(this);                                    // __thiscall, plain RET (reads ECX first), result dead (EAX is reloaded from the global)
//   o = 0x00422260([[g_pSysInterface]+0x98]);            // reads no ECX, returns [0x006A8C84] in full; the object is the global-com object
//   o->vf8(0x0068C708, 0x0068CA38);                      // `call [edx+0x20]`, TWO stack arguments, RET 8 (as in CLevelControl81_MissionCompleted); result dead
//   o = 0x00422260([[g_pSysInterface]+0x98]);            // second fetch, the global is re-read
//   local = 0;  r = o->vf34(0x0068CA18, &local);         // `call [edx+0x88]`, TWO stack arguments (name, int*), RET 8; the original's EAX at the call is `o`
//   if (local > 2) return r;                             // signed compare (jg): EAX = the slot-34 result
//   return 0x00507D10(this, 0x0068CA20);                 // __thiscall (ECX = this), ONE stack argument (RET 4); it starts with `mov eax,[esp+4]`, so it writes the whole of EAX
//
// Callee-EAX: the slot-34 result may reach EAX (path local > 2) and a subclass can leave EAX untouched: the call goes through a naked preload thunk with EAX = o (the original's EAX at the call).
// Receiver: the global-com object (class returned by 0x00422260); slots 8 and 34 read as two-argument calls from the asm, the same shape as the verified siblings (CLevelControl81_MissionCompleted:
// slot 8, RET 8); the receiver's vtable is not visible here (it is the object of the global [0x006A8C84]), so no stored-vtable address can be named.
// Local buffer: the original reserves one dword (`push ecx`) for `local` (R2): a 4-byte local. Globals: 0x006A8C64 (pointer, read twice, unchecked). No direct caller (vtable slot 0x0065528C).
// Size 108. Verified in tests/lab/FUN_004fa510.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov edx,fn ; mov ecx,obj ; mov eax,eaxIn ; push b ; push a ; call edx   (callee pops 8)
__declspec(naked) uint32_t __stdcall FUN_004fa510_Call2Eax(uintptr_t /*fn*/, void* /*ecxv*/, uint32_t /*a*/, uint32_t /*b*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 20]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        call edx
        ret  20
    }
}
} // namespace

uint32_t __fastcall FUN_004fa510(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x00506310, self);
    void* o = h2::callThis<void*>(0x00422260, h2::rdp(h2::gp(0x006A8C64), 0x98));
    h2::vcall<uint32_t>(o, 8, 0x0068C708u, 0x0068CA38u);
    o = h2::callThis<void*>(0x00422260, h2::rdp(h2::gp(0x006A8C64), 0x98));
    uint32_t local[1];
    local[0] = 0;
    const uintptr_t fn34 = reinterpret_cast<uintptr_t>(h2::rdp(h2::rdp(o, 0), 0x88));
    const uint32_t r = FUN_004fa510_Call2Eax(fn34, o, 0x0068CA18u, reinterpret_cast<uint32_t>(&local[0]), reinterpret_cast<uint32_t>(o));
    if (static_cast<int32_t>(local[0]) > 2) return r;
    return h2::callThis<uint32_t>(0x00507D10, self, 0x0068CA20u);
}

} // namespace h2::impl
