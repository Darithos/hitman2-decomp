// ZEngineDataBase::MakeAutoAssignGeomsAutoAssign -- 0x0041FC80 -- unless the engine flag byte is set, run the auto-assign step on every flagged geom of a list.
//
//   uint32_t __thiscall MakeAutoAssignGeomsAutoAssign(ZEngineDataBase* this, ZStackArray<1000,SMakeGeomDynamic>* list);     // RET 4; EAX: see below
//
// sys = [0x006A8C64];                                            // g_pSysInterface (global POINTER, used unchecked)
// r = 0x0041CBC0(sys->0x98 /*ECX*/);  if (r & 0xFF) return r;    // `mov al,[ecx+0xBAA]; ret`: ONLY AL is written, EAX bits 8..31 keep the caller's value (= sys at the call)
// n = list->count;                                               // dword at +0
// if (n == 0) return n;
// for (i = 0; ; ) {                                              // do { ... } while (i != list->count)
//     ref = list->items[i].ref;  sys = [0x006A8C64];             // element at +4+8*i; the global is RE-READ every iteration
//     g = 0x00424320(sys->0x98, ref);                            // GeomRefToBasePtr, __thiscall, 1 stack arg
//     if (list->items[i].flags & 0x4000)                         // dword at +8+8*i, read AFTER the call (`test ch,0x40`)
//         0x005BEEF0(g /*ECX*/, 1);                              // __thiscall, 1 stack arg (RET 4)
//     n = list->count; ++i;  if (i == n) break;
// }
// return n;                                                      // EAX = the last value of list->count that was loaded
// Callee-EAX: 0x0041CBC0 is a partial-EAX writer (AL only; known): on its early exit the original returns (sys & ~0xFF) | AL, so the call goes through a naked thunk that preloads
// ECX and EAX = sys; the lab mock keeps the entry EAX's upper bits. The results of 0x00424320 and 0x005BEEF0 are not returned (EAX is overwritten by the count).
// Global read: 0x006A8C64 (pointer, several times). Verified in the function lab (tests/lab/ZEngineDataBase_MakeAutoAssignGeomsAutoAssign.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- __thiscall, no stack args, that may write only AL
__declspec(naked) uint32_t __stdcall MakeAutoAssignGeomsAutoAssign_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
}

uint32_t __fastcall ZEngineDataBase_MakeAutoAssignGeomsAutoAssign(void* /*self*/, void* /*edx*/, void* list) {
    const void* const sys = h2::gp(0x006A8C64);
    const uint32_t r = MakeAutoAssignGeomsAutoAssign_CallEax0(h2::resolveCall(0x0041CBC0), ptrBits(h2::rdp(sys, 0x98)), ptrBits(sys));
    if ((r & 0xFFu) != 0) return r;
    uint32_t n = h2::rd<uint32_t>(list, 0);
    if (n == 0) return n;
    uint32_t i = 0;
    const uint8_t* it = static_cast<const uint8_t*>(list) + 4;
    do {
        const uint32_t ref = h2::rd<uint32_t>(it, 0);
        const void* const sys2 = h2::gp(0x006A8C64);
        const void* const g = h2::callThis<const void*>(0x00424320, h2::rdp(sys2, 0x98), ref);
        if ((h2::rd<uint32_t>(it, 4) & 0x4000u) != 0) h2::callThis<uint32_t>(0x005BEEF0, g, 1u);
        n = h2::rd<uint32_t>(list, 0);
        ++i;
        it += 8;
    } while (i != n);
    return n;
}

} // namespace h2::impl
