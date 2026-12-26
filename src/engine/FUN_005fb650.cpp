// FUN_005fb650 -- 0x005FB650 -- eventcontroller.cpp: find-or-add an entry for the event object `ev` in the list of the controller: returns the existing entry (0x005FB600) or appends a new one.
//
//   uint32_t __thiscall FUN_005fb650(void* this, void* ev);     // RET 4; ECX read (ESI = this)
//
//   r = FUN_005fb600(this, ev);                    // direct call, __thiscall, one stack argument, RET 4 (hands back an entry or 0); non-zero -> return r
//   p = [this+8]->vf1(0);                          // slot 1 (vtable offset 0x04), ONE stack argument 0, EAX at the call = the vtable pointer ([ecx] was just loaded into EAX); p = a new entry + 4
//   ent = p - 4;
//   ok = ev->vf115(0x002007D0);                    // slot 115 (offset 0x1CC), one stack argument; only AL is used (neg al ; sbb eax,eax ; add eax,2: AL != 0 -> 1, AL == 0 -> 2)
//   [ent+4] = ev; [ent] = ok ? 1 : 2;
//   g = *(uint32_t*)[0x006643D8] + 0x38;           // [0x006643D8] is an .rdata constant (0x006A8C64, the ADDRESS of g_pSysInterface), so g = g_pSysInterface + 0x38
//   if (ent + 8 != g) [ent+8] = [g];               // copy one dword
//   return g;                                      // EAX = g_pSysInterface + 0x38 (both the found path with r == 0 and the add path)
//
// EAX AT THE RET: r when non-zero (direct callee result in full), else g = g_pSysInterface + 0x38. The slot-1 result only feeds a pointer, but it is called through a preload thunk (EAX = [ecx]
// like the original) so a slot that leaves EAX untouched hands the same pointer back. Slots 1 and 115: receiver unknown slot 1, receiver unknown slot 115 (each push is popped by its own call).
// Verified in the function lab (tests/lab/FUN_005fb650.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// cdecl(obj, byteOffset, arg): ECX = obj, EAX = [obj] (the vtable pointer), push arg, call [eax + byteOffset].
__declspec(naked) uint32_t __cdecl FUN_005fb650_VcallEax(void* /*obj*/, uint32_t /*byteOff*/, uint32_t /*arg*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  edx, dword ptr [esp + 8]
        mov  eax, dword ptr [ecx]
        push dword ptr [esp + 12]
        call dword ptr [eax + edx]
        ret
    }
}
} // namespace

uint32_t __fastcall FUN_005fb650(void* self, void* /*edx*/, void* ev) {
    const uint32_t found = h2::callThis<uint32_t>(0x005FB600, self, (uint32_t)(uintptr_t)ev);
    if (found) return found;
    void* const list = h2::rdp(self, 0x8);
    void* const ent = (void*)(uintptr_t)(FUN_005fb650_VcallEax(list, 0x4, 0u) - 4u);
    const uint32_t al = h2::vcall<uint32_t>(ev, 0x1CC / 4, 0x002007D0u) & 0xFFu;      // slot 115
    h2::wr<uint32_t>(ent, 0x4, (uint32_t)(uintptr_t)ev);
    h2::wr<uint32_t>(ent, 0x0, al ? 1u : 2u);
    void* const gptr = (void*)(uintptr_t)h2::g<uint32_t>(0x006643D8);
    const uint32_t g = h2::rd<uint32_t>(gptr, 0) + 0x38u;
    uint8_t* const dst = (uint8_t*)ent + 8;
    if (dst != (uint8_t*)(uintptr_t)g) h2::wr<uint32_t>(dst, 0, h2::rd<uint32_t>((void*)(uintptr_t)g, 0));
    return g;
}

} // namespace h2::impl
