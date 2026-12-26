// CHostInterface_getNameForHostObject -- 0x005E49D0 -- glacierhost.cpp: translate a geometry reference into the name string of the host object it denotes: the engine object (the system
// interface's field +0x98) resolves `ref` through the function pointer in .rdata [0x006643E4] (pristine value 0x00424330 = ZEngineDataBase::GeomRefToPtr, thiscall, one argument, RET 4) to an
// object `o`; the result is o's name (o+4; the empty string 0x00684A94 when null) unless the name equals the string at 0x0068D8A4, in which case the name of o's slot-9 result is used.
//
//   const char* __stdcall CHostInterface_getNameForHostObject(uint32_t ref);     // RET 4, ECX never read (`mov ecx,[0x006643D8]` is the first instruction); no direct caller checked
//
//   sys = *(void**)[0x006643D8];                     // [0x006643D8] (.rdata) holds 0x006A8C64 = &g_pSysInterface: the cell is dereferenced, giving the system interface object
//   o = (*[0x006643E4])(sys->[0x98], ref);           // thiscall on the engine object, one argument
//   if (o == 0) return 0x0069C7AC;                   // the ADDRESS of a global (an empty string / dummy), full EAX
//   name = o->[4] ? o->[4] : 0x00684A94;
//   if (strcmp-like 0x00619070(name, 0x0068D8A4) != 0) { p = o->[4];  return p ? p : 0x00684A94; }      // cdecl, 2 stack arguments (`add esp,8`)
//   q = o.vf9();                                     // call [vt+0x24], no argument, ECX = o, EAX = the vtable pointer at the call (preload thunk, callee-EAX rule)
//   return q->[4] ? q->[4] : 0x00684A94;            // the slot result is dereferenced (`mov eax,[eax+4]`)
//
// Slot 9 of o: receiver unknown slot 9 (wide set [0,1,2,3,5,7]; no argument pushed, none popped). EAX: full dword at every exit. The .rdata function pointer is read at the call (once).
// g_pSysInterface is read through the constant pointer cell, so the static scan lists no global. Size 112.
// Verified in the function lab (tests/lab/FUN_005e49d0.cpp, which patches the .rdata dword at 0x006643E4 with a logging mock and restores it). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
inline void* P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
// `mov eax,[esi] ; mov ecx,esi ; call [eax+0x24]` : EAX = the vtable pointer at the call; the result is dereferenced afterwards.
__declspec(naked) uint32_t __stdcall F49D0_CallSlot9(void* /*obj*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [ecx]
        call dword ptr [eax + 24h]
        ret  4
    }
}
}

uint32_t __fastcall CHostInterface_getNameForHostObject(void* /*ecx*/, void* /*edx*/, uint32_t ref) {
    const uint32_t cell = h2::g<uint32_t>(0x006643D8);
    const uint32_t sys = h2::rd<uint32_t>(P(cell), 0);
    const uint32_t engine = h2::rd<uint32_t>(P(sys), 0x98);
    const uint32_t fn = h2::g<uint32_t>(0x006643E4);
    const uint32_t o = h2::callThis<uint32_t>(fn, P(engine), ref);
    if (o == 0) return 0x0069C7ACu;
    uint32_t name = h2::rd<uint32_t>(P(o), 4);
    if (name == 0) name = 0x00684A94u;
    if (h2::callCdecl<uint32_t>(0x00619070, name, 0x0068D8A4u) != 0) {
        const uint32_t p = h2::rd<uint32_t>(P(o), 4);
        return p != 0 ? p : 0x00684A94u;
    }
    const uint32_t q = F49D0_CallSlot9(P(o));
    const uint32_t r = h2::rd<uint32_t>(P(q), 4);
    return r != 0 ? r : 0x00684A94u;
}

} // namespace h2::impl
