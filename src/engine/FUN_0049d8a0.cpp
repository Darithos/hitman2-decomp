// FUN_0049d8a0 -- 0x0049D8A0 -- ZItemSpawn (zitemspawn.cpp; called by FUN_0049D840 at 0x0049D843 with ECX = this): walk the list at this+0x78; for every node resolve it with the helper object
// g_pSysInterface+0x98 (0x00424330) and, when that gives an object, call its virtual slot 127 with 1.
//
//   uint32_t __thiscall FUN_0049d8a0(void* this);                 // plain RET, no stack argument; entryEax (see below)
//
//   list = this[0x78];  if (list == 0) return <caller's EAX>;                // EAX is never written on this path
//   list.vf18(&it);                                                          // slot 18 (0x48), one stack argument = the 12-byte frame buffer `it`
//   r = this[0x78].vf20(&it);                                                // slot 20 (0x50); EAX AT THE CALL = the list's vtable pointer (`mov eax,[ecx]`)
//   while (it[0] != 0) {                                                     // `mov ecx,[esp+4]; test ecx,ecx`
//       o = 0x00424330([g_pSysInterface+0x98], r);                           // __thiscall, one stack argument
//       if (o) o.vf127(1);                                                   // slot 127 (0x1FC), one stack argument
//       this[0x78].vf17(&it);                                                // slot 17 (0x44), one argument, result ignored
//       r = this[0x78].vf20(&it);                                            // EAX at the call = the vtable pointer
//   }
//   return r;
//
// EAX: the slot-20 result in full (callee-EAX rule: naked preload thunk, pass-through mock) or the caller's EAX (`uint32_t entryEax`) on the null-list path. Receiver of 17 / 18 / 20 = the
// list object created by 0x005ADE50 in ZItemSpawn_Init (vtable 0x0063B530: slots 18 and 20 RET 4); slot 127 = the object returned by 0x00424330 (class not named: `receiver unknown slot 127`;
// the one push is its own argument). Global: g_pSysInterface 0x006A8C64 (pointer, read per iteration). The frame buffer has the original's 12 bytes.
// pad 0x0049D8CC(4 bytes lea esp,[esp]): skipped (alignment filler before the loop, executed once by the original).
// Verified in the function lab (tests/lab/FUN_0049d8a0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push a1 ; mov ecx,ecxv ; mov eax,eaxIn ; call fn   (an __thiscall method with one stack argument that may return without writing EAX)
__declspec(naked) uint32_t __stdcall FUN_0049d8a0_T1(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*a1*/) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
inline uint32_t FUN_0049d8a0_u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
uint32_t FUN_0049d8a0_Slot(void* obj, unsigned slot, uint32_t a1) {
    const uint32_t vt = h2::rd<uint32_t>(obj, 0);
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), slot * 4u);
    return FUN_0049d8a0_T1(fn, FUN_0049d8a0_u32(obj), vt, a1);
}
} // namespace

uint32_t __fastcall FUN_0049d8a0(void* self, uint32_t entryEax) {
    void* list = h2::rdp(self, 0x78);
    if (list == nullptr) return entryEax;
    uint32_t it[3] = {0u, 0u, 0u};                                          // the 12-byte frame buffer
    const uint32_t itp = FUN_0049d8a0_u32(it);
    h2::vcall<uint32_t>(list, 18, itp);
    list = h2::rdp(self, 0x78);
    uint32_t r = FUN_0049d8a0_Slot(list, 20, itp);
    while (*reinterpret_cast<volatile uint32_t*>(&it[0]) != 0u) {
        const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
        void* const o = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x00424330, helper, r)));
        if (o != nullptr) h2::vcall<uint32_t>(o, 127, 1u);
        list = h2::rdp(self, 0x78);
        h2::vcall<uint32_t>(list, 17, itp);
        list = h2::rdp(self, 0x78);
        r = FUN_0049d8a0_Slot(list, 20, itp);
    }
    return r;
}

} // namespace h2::impl
