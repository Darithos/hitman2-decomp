// FUN_004b10c0 -- 0x004B10C0 -- ZViewNotify (viewnotify.cpp) vtable method (data xref 0x0064E7CC, no direct caller): for every node of the list at arg+0x18, resolve the node
// (a geometry reference) with the helper object g_pSysInterface->0x98 (0x00424330) and hand the result to this.vf37.
//
//   uint32_t __thiscall FUN_004b10c0(void* this, void* arg);       // RET 4; entryEax (see below)
//
//   list = arg[0x18];  if (list == 0) return <caller's EAX>;                 // EAX is never written on this path
//   list.vf18(&it);                                                          // slot 18 (0x48): one stack argument = the address of the 12-byte frame buffer `it`
//   r = list.vf20(&it);                                                      // slot 20 (0x50), re-reads arg[0x18]; EAX AT THE CALL = the list's vtable pointer (`mov eax,[ecx]`)
//   while (it[0] != 0) {                                                     // `mov ecx,[esp+8]; test ecx,ecx`
//       g = 0x00424330([g_pSysInterface+0x98], r);                           // thiscall, one stack argument
//       this.vf37(g);                                                        // slot 37 (0x94), one stack argument, result unused
//       r = arg[0x18].vf20(&it);                                             // again, EAX at the call = the vtable pointer
//   }
//   return r;                                                                // EAX = the last vf20 result in full
//
// EAX: callee-EAX rule: the vf20 result reaches EAX, so both vf20 calls go through a naked preload thunk (ECX = list, EAX = [list], one stack argument) and the test mock is a naked pass-through.
// The first path (null list) returns the caller's EAX: `uint32_t entryEax` (second parameter). Slots 18 / 20 / 37: receiver = the list object of arg+0x18 (class not named; the 0x0063B530 list
// vtable has RET 4 in slots 18 and 20, as the call sites need) / `this` (slot 37); every push is the call's own argument, so the stack balances with any RET 4 target.
// Global: g_pSysInterface 0x006A8C64 (pointer, read at every iteration). The 12-byte frame buffer `it` has the original's size (sub esp,0xc); it[0] is the cursor read after each vf20 call.
// Verified in the function lab (tests/lab/FUN_004b10c0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push a1 ; mov ecx,ecxv ; mov eax,eaxIn ; call fn   (an __thiscall method with one stack argument that may return without writing EAX)
__declspec(naked) uint32_t __stdcall FUN_004b10c0_T1(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*a1*/) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
inline uint32_t FUN_004b10c0_u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
uint32_t FUN_004b10c0_Slot(void* obj, unsigned slot, uint32_t a1) {
    const uint32_t vt = h2::rd<uint32_t>(obj, 0);                          // mov eax,[ecx]
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), slot * 4u);
    return FUN_004b10c0_T1(fn, FUN_004b10c0_u32(obj), vt, a1);
}
} // namespace

uint32_t __fastcall FUN_004b10c0(void* self, uint32_t entryEax, void* arg) {
    void* list = h2::rdp(arg, 0x18);
    if (list == nullptr) return entryEax;
    uint32_t it[3] = {0u, 0u, 0u};                                          // the 12-byte frame buffer
    const uint32_t itp = FUN_004b10c0_u32(it);
    h2::vcall<uint32_t>(list, 18, itp);
    list = h2::rdp(arg, 0x18);
    uint32_t r = FUN_004b10c0_Slot(list, 20, itp);
    while (*reinterpret_cast<volatile uint32_t*>(&it[0]) != 0u) {
        const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
        const uint32_t g = h2::callThis<uint32_t>(0x00424330, helper, r);
        h2::vcall<uint32_t>(self, 37, g);
        list = h2::rdp(arg, 0x18);
        r = FUN_004b10c0_Slot(list, 20, itp);
    }
    return r;
}

} // namespace h2::impl
