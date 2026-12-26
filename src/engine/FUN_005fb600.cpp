// FUN_005fb600 -- 0x005FB600 -- eventcontroller.cpp: find an entry by its key in the iterable object at this+8: begin an iteration into a 12-byte local, step it until the entry whose
// dword at +4 equals the key is found; returns the entry or 0.
//
//   uint32_t __thiscall FUN_005fb600(void* this, uint32_t key);     // RET 4; ECX read (ESI = this)
//
//   o = [this+8]; if (!o) return 0;
//   o->vf18(&it);                                  // [vt+0x48], one stack argument = &it (12-byte local, the original's sub esp,0xc), result ignored
//   do { o = [this+8] (RE-READ before every step);
//        e = o->vf21(&it);                         // [vt+0x54], one stack argument = &it, EAX at the call = the vtable pointer ([ecx] was just loaded into EAX)
//        if (!e) return 0;
//   } while (e->[+4] != key);
//   return e;                                      // EAX = the result of the last vf21 call IN FULL
//
// EAX AT THE RET: 0 (xor eax,eax) or the last vf21 result. Callee-EAX rule: vf21 is called through a naked preload thunk (EAX = [ecx] = the vtable pointer, like the original), so a slot
// that leaves EAX untouched hands the vtable pointer back, exactly as in the original.
// Receiver class unknown for slots 18 and 21 (the object stored at this+8 of an event-controller class; the central audit checks every site): receiver unknown slot 18, receiver unknown slot 21.
// Every push is popped by its own call (one dword each); nothing is left over for a later call.
// Verified in the function lab (tests/lab/FUN_005fb600.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// cdecl(obj, byteOffset, arg): ECX = obj, EAX = [obj] (the vtable pointer, as the original has it), push arg, call [eax + byteOffset].
__declspec(naked) uint32_t __cdecl FUN_005fb600_VcallEax(void* /*obj*/, uint32_t /*byteOff*/, void* /*arg*/) {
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

uint32_t __fastcall FUN_005fb600(void* self, void* /*edx*/, uint32_t key) {
    uint8_t it[12];                                              // the original's frame: sub esp,0xc, the iterator state written by the callee
    void* o = h2::rdp(self, 0x8);
    if (!o) return 0u;
    h2::vcall<uint32_t>(o, 0x48 / 4, (void*)it);                 // vtable slot 18 (result ignored)
    o = h2::rdp(self, 0x8);
    uint32_t e = FUN_005fb600_VcallEax(o, 0x54, (void*)it);      // slot 21
    while (e) {
        if (h2::rd<uint32_t>((void*)(uintptr_t)e, 0x4) == key) return e;
        o = h2::rdp(self, 0x8);
        e = FUN_005fb600_VcallEax(o, 0x54, (void*)it);
    }
    return 0u;
}

} // namespace h2::impl
