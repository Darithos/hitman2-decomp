// FUN_004f2960 -- 0x004F2960 -- hm2scopecamera.cpp: looks up a named object (string at 0x00684EB4) through the system interface's engine object, resolves it to a geometry object, asks it for a
// sub-object (slot 309) and calls slot 48 (set-flag-like, one argument) on the sub-object and then on the object returned by its slot 177.
//
//   uint32_t __stdcall-like FUN_004f2960(uint32_t flag);        // RET 4; ECX is NEVER read (the first instruction loads EAX from the global; a `push ecx` only reserves a stack slot)
//
// engine = [g_pSysInterface+0x98];   A = 0x00422270(engine);                 // `lea eax,[ecx+0x1C4B] ; ret` -- a sub-object address inside the engine object, EAX = A
// local = 0;  A.vf34(0x00684EB4, &local);                                    // slot 34 = [edx+0x88], 2 stack args (name string, out dword)
// r = 0x00424330([g_pSysInterface+0x98] re-read, local);                      // GeomRefToPtr (thunk of RET 4); local is re-read after the call
// if (!r) return 0;   s = r.vf309();  if (!s) return 0;                       // slot 309 = [edx+0x4D4], no stack argument
// s.vf48(flag);                                                               // slot 48 = [eax+0xC0], 1 stack arg
// t = s.vf177();  if (!t) return 0;                                           // slot 177 = [edx+0x2C4], no stack argument
// return t.vf48(flag);                                                        // EAX = the result of this last call
//
// EAX AT THE RET: 0 on the three early exits (EAX holds the tested zero), else the result of the final slot-48 call, entered with EAX = ECX = t (`mov ecx,eax ; call`): unknown receiver class, so the call
// goes through a naked preload thunk (ECX = EAX = t, one stack arg) and the lab mock of that slot is a naked pass-through returning entry EAX sometimes.
// Receivers: all of r / s / t are geometry/window objects of unknown class (`receiver unknown slot 48/177/309`); the audit flags slot 177 (ZBUTTON pops 0 vs ZWINDOWS pops 2): every push is popped by
// the very next call (no leftover push), so the per-call wrapper keeps the original's balance for a receiver whose slot pops what the original pushed (it pushes nothing before slot 177).
// Local `local`: 4 bytes in the original's frame (push ecx slot); the callee of slot 34 writes through the pointer.
// Global read: g_pSysInterface 0x006A8C64 twice (pointer, unchecked). Callers (0x004F14B2 in FUN_004f12a0: `push 1 ; mov ecx,esi ; call`) pass ECX = this, which the body ignores: a __thiscall method that never uses this.
// Verified in the function lab (tests/lab/FUN_004f2960.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ecx = eax = obj ; push flag ; call [obj->vtable + 0xC0]   (slot 48, one stack argument popped by the callee)
__declspec(naked) uint32_t __stdcall FUN_004f2960_VCallEax48(void* /*obj*/, uint32_t /*flag*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, ecx
        mov  edx, [ecx]
        push dword ptr [esp + 8]
        call dword ptr [edx + 0C0h]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_004f2960(void* /*ecx*/, void* /*edx*/, uint32_t flag) {
    const void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const void* const a = reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x00422270, engine)));
    uint32_t local = 0;
    h2::vcall<uint32_t>(a, 34, 0x00684EB4u, &local);
    const uint32_t ref = *static_cast<volatile uint32_t*>(&local);
    const void* const engine2 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const void* const r = reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x00424330, engine2, ref)));
    if (!r) return 0u;
    const void* const s = reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::vcall<uint32_t>(r, 309)));
    if (!s) return 0u;
    h2::vcall<uint32_t>(s, 48, flag);
    const void* const t = reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::vcall<uint32_t>(s, 177)));
    if (!t) return 0u;
    return FUN_004f2960_VCallEax48(const_cast<void*>(t), flag);
}

} // namespace h2::impl
