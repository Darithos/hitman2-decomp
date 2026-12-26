// FUN_005bb070 -- 0x005BB070 -- the address of this object's record in the engine's table of 0x70-byte records, from the 1-based record number kept at this+0x5E (0 when there is none).
//
//   uint32_t __thiscall FUN_005bb070(void* this);        // plain RET, no stack argument; EAX = the record address (full EAX) or 0
//
//   n = (uint16_t)this->0x5E;
//   if (n == 0) return 0;                                                   // `xor eax,eax`
//   sys = [[0x006643D8]];                                                   // 0x006643D8 is an .rdata cell holding 0x006A8C64 (&g_pSysInterface); sys = g_pSysInterface (used unchecked)
//   edb = [sys + 0x98];  m = [edb + 4];                                     // the geometry manager (vtable 0x0063F598)
//   base = m.vf19();                                                        // `mov eax,[ecx] ; call [eax+0x4C]`, __thiscall, no stack argument, plain RET
//   return base + (uint16_t)this->0x5E * 0x70 - 0x70;                       // `movzx ecx,word [esi+0x5e]` is RE-READ after the call; imul ecx,0x70 ; lea eax,[eax+ecx-0x70]
//
// CALLEE-EAX: EAX at the call is the vtable pointer ([ecx] loaded into EAX), and the result is used in the arithmetic. The slot-19 target of the manager class (vtable 0x0063F598) is 0x00425C40
// (`mov ecx,[ecx+0x14] ; jmp 0x00472240` = `mov eax,[ecx+4] ; ret`): it writes the full EAX. The receiver is a loaded pointer, so the call still goes through a naked thunk that loads ECX, EAX (= the
// vtable pointer) and EDX (= edb) like the original, so that a target leaving EAX alone would hand back the vtable pointer exactly as the original does.
// Callers (AttachGeom 0x00440020 etc.) call it with ECX = the object and nothing pushed: __thiscall, no stack arguments.
// Globals: 0x006643D8 is .rdata (constant, read with g<>); g_pSysInterface 0x006A8C64 is read once (pointer fixture in the lab test).
// Unchecked by the lab: the real slot-19 target (mocked); that [edb+4] always is an object of class 0x0063F598 (all evidence: its slots 6/7/8/22/23 match the other callers of this chain).
// Verified in the function lab (tests/lab/FUN_005bb070.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

namespace {
// ecx = ecxv ; eax = eaxIn ; edx = edxv ; call [eaxIn + 0x4C]   (an original __thiscall callee without stack arguments: plain RET)
__declspec(naked) uint32_t __stdcall FUN_005bb070_CallVt19(uint32_t ecxv, uint32_t eaxIn, uint32_t edxv) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [esp + 12]
        call dword ptr [eax + 0x4C]
        ret  12
    }
}
inline uint32_t P(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall FUN_005bb070(void* self, void* /*edx*/) {
    if (h2::rd<uint16_t>(self, 0x5E) == 0) return 0u;
    const void* const sys = h2::gp(h2::g<uint32_t>(0x006643D8));
    const void* const edb = h2::rdp(sys, 0x98);
    const void* const m = h2::rdp(edb, 4);
    const uint32_t vt = h2::rd<uint32_t>(m, 0);
    const uint32_t base = FUN_005bb070_CallVt19(P(m), vt, P(edb));
    return base + static_cast<uint32_t>(h2::rd<uint16_t>(self, 0x5E)) * 0x70u - 0x70u;
}

} // namespace h2::impl
