// ZWaypointAlarm vtable slot 82 -- 0x00510160 -- find (or create) the waypoint's helper object in the world object's registry, then let it handle `this` (vf128).
//
//   uint32_t __thiscall ZWaypointAlarm_vf082(ZWaypointAlarm* this);          // plain RET; EAX = the result of the LAST call (esi.vf128(this))
//
// world = [[0x006A8C64] + 0x98] + 0xAD8;                                      // g_pSysInterface (global POINTER, used unchecked) -> engine object -> world object
// esi = world.vf144(0x0068E2AC /*ADDRESS of a global string*/, 0);            // vtable +0x240, __thiscall, 2 stack args; EAX AT THE CALL = the sysinterface pointer
// if (esi == 0) {
//     world = [[0x006A8C64] + 0x98] + 0xAD8;                                  // g_pSysInterface is RE-READ
//     esi = world.vf158(0x0068E2AC, 0x00685398 /*ADDRESS of a global*/, 0, 1);   // vtable +0x278, 4 stack args; EAX AT THE CALL = the sysinterface pointer again
//     esi.vf82();                                                             // vtable +0x148, no args (result dead)
//     0x005BBFA0([esi + 8], 0x00800000, 0);                                   // __thiscall, ECX = the dword at esi+8, 2 stack args (RET 8); result dead
//     esi.vf67(1, 0, 0, 0);                                                   // vtable +0x10C, 4 stack args (result dead)
// }
// return esi.vf128(this);                                                     // vtable +0x200, 1 stack arg; EAX AT THE CALL = the vtable pointer of esi (`mov eax,[esi]`)
//
// Globals: 0x006A8C64 (read, pointer, twice). Address-of: 0x0068E2AC, 0x00685398 (only passed along).
// EAX AT THE RET / callee-EAX: the result of the last call. The virtual methods behind slots 144, 158 and 128 are methods of classes we cannot name statically (the receiver is a pointer
// loaded from the world object) and several of them can return without writing EAX: the returned EAX is then the EAX the ORIGINAL had at the call (the sysinterface pointer for the
// first two, which then becomes `esi`; the vtable pointer of esi for the last one). Those three calls go through naked thunks that preload ECX and EAX like the original; the lab mocks
// sometimes return their entry EAX unchanged. The `esi` results of slots 144/158 are dereferenced unchecked by the original (a null slot-158 result would crash it).
// Verified in the function lab (tests/lab/ZWaypointAlarm_vf082.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,ecxv ; mov eax,eaxIn ; push a2 ; push a1 ; call fn   -- __thiscall virtual method with TWO stack arguments (a1 = first C argument)
__declspec(naked) uint32_t __stdcall WpAlarmCallEax2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    __asm {
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        mov  edx, [esp + 12]
        mov  ecx, [esp + 16]
        mov  eax, [esp + 20]
        call edx
        ret  20
    }
}
// same with FOUR stack arguments
__declspec(naked) uint32_t __stdcall WpAlarmCallEax4(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    __asm {
        push dword ptr [esp + 28]
        push dword ptr [esp + 28]
        push dword ptr [esp + 28]
        push dword ptr [esp + 28]
        mov  edx, [esp + 20]
        mov  ecx, [esp + 24]
        mov  eax, [esp + 28]
        call edx
        ret  28
    }
}
// same with ONE stack argument
__declspec(naked) uint32_t __stdcall WpAlarmCallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
inline uint32_t Bits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline uintptr_t SlotFn(const void* obj, unsigned slot) { return static_cast<uintptr_t>(h2::rd<uint32_t>(h2::rdp(obj, 0), slot * 4)); }
} // namespace

uint32_t __fastcall ZWaypointAlarm_vf082(void* self, void* /*edx*/) {
    void* sys = h2::gp(0x006A8C64);
    void* world = h2::rdp(h2::rdp(sys, 0x98), 0xAD8);
    uint32_t esi = WpAlarmCallEax2(SlotFn(world, 144), Bits(world), Bits(sys), Bits(h2::gaddr(0x0068E2AC)), 0u);
    if (esi == 0) {
        sys = h2::gp(0x006A8C64);
        world = h2::rdp(h2::rdp(sys, 0x98), 0xAD8);
        esi = WpAlarmCallEax4(SlotFn(world, 158), Bits(world), Bits(sys), Bits(h2::gaddr(0x0068E2AC)), Bits(h2::gaddr(0x00685398)), 0u, 1u);
        void* const obj = reinterpret_cast<void*>(static_cast<uintptr_t>(esi));
        h2::vcall<uint32_t>(obj, 82);
        h2::callThis<uint32_t>(0x005BBFA0, h2::rdp(obj, 8), 0x00800000u, 0u);
        h2::vcall<uint32_t>(obj, 67, 1u, 0u, 0u, 0u);
    }
    void* const obj = reinterpret_cast<void*>(static_cast<uintptr_t>(esi));
    const uint32_t vt = h2::rd<uint32_t>(obj, 0);
    return WpAlarmCallEax1(SlotFn(obj, 128), esi, vt, Bits(self));
}

} // namespace h2::impl
