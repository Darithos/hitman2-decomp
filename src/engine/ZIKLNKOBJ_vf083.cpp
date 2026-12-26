// ZIKLNKOBJ vtable slot 83 -- 0x00471830 -- look an object up in the engine's manager by name (0x006864E0) and ask it (virtual 132) with the geometry reference of `this` and two of its words.
//
//   uint32_t __thiscall ZIKLNKOBJ_vf083(ZIKLNKOBJ* this);      // RET 0; EAX = the result of the final virtual call
//
//   0x0043E670(this);                                                         // __thiscall, no stack args, result ignored (the next instruction overwrites EAX)
//   sys = [0x006A8C64];  mgr = *(void**)(*(void**)(sys + 0x98) + 0xAD8);
//   edi = mgr->vf144(0x006864E0, 0);                                          // vtable +0x240, 2 stack args (RET 8): the C order is (0x006864E0, 0); EAX = `sys` (the pointer just loaded)
//   if (edi == 0) { h = [0x006A8C88]; if (h) h(); else INT3; }                // assertion: a global function pointer or a breakpoint, then execution CONTINUES with edi == 0 (below: null read)
//   sys2 = [0x006A8C64];  vt = *(void***)edi;                                  // g_pSysInterface is read a SECOND time; `mov ebx,[edi]` (the vtable pointer, read before the calls below)
//   w149 = *(uint16_t*)(this+0x149);  w147 = *(uint16_t*)(this+0x147);          // zero-extended words
//   r = 0x00424310(*(void**)(sys2 + 0x98) /*ECX*/, this);                      // __thiscall, ONE stack arg (RET 4: it tail-jumps into 0x004283E0): pops only `this`
//   return vt[0x210/4](edi /*ECX*/, r, w147, w149);                            // the two words stay pushed under `r`: they are the 2nd/3rd stack arguments of the final call (RET 12 in the manager class)
//
// EAX AT THE RET: the result of the final virtual call, entered with EAX = r (0x00424310's result; `push eax ; mov ecx,edi ; call [ebx+0x210]`). Several slot-132 targets (0x00422480, 0x00430590,
// 0x0043A960, 0x0047E340, 0x004BAB50, 0x00510120) return without writing EAX, so the original hands r back: the call goes through a naked thunk that preloads ECX = edi, EAX = r and pushes the three
// arguments (ZIKLNKOBJ_vf083_CallSlot132). The FIRST virtual call has the same exposure: a slot-144 target that leaves EAX untouched (0x0043BA90) makes edi = the EAX it was entered with = `sys`
// (the pointer loaded from the global), so that call is preloaded with EAX = sys as well (ZIKLNKOBJ_vf083_CallSlot144), and the lab mock returns its entry EAX unchanged half of the time (then edi points
// at the system-interface block itself, which the lab gives a vtable with slot 132).
// Globals: 0x006A8C64 read twice (pointer; the second read is AFTER the first virtual call), 0x006A8C88 read once on the edi == 0 path; 0x006864E0 is an address (the name string), not an access.
// edi == 0: the original calls the handler / executes INT3 and then reads [0] (page 0: a crash). This does the same (volatile read). The lab drives that path for the ORIGINAL only (vectored handler that
// steps over INT3 and answers the faulting `mov ebx,[edi]`), so `call eax`, `int3` and the jmp over them are covered; nothing is compared there.
// Unchecked (lab cannot see): EDX at the first call is the vtable pointer in both; at the final call the original has EDX = a leftover and EBX = the vtable pointer, here EDX = the vtable pointer
// (EBX preserved by the compiler); the handler is assumed to be a `void(*)()` that reads no register (ECX at the call is a leftover in the original).
// Verified in the function lab (tests/lab/ZIKLNKOBJ_vf083.cpp). Not hooked into the game.
#include <cstdint>
#include <intrin.h>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx,obj ; mov eax,eaxIn ; mov edx,[ecx] ; push a2 ; push a1 ; call [edx+0x240] ; ret 16
__declspec(naked) uint32_t __stdcall ZIKLNKOBJ_vf083_CallSlot144(void* obj, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        call dword ptr [edx + 0x240]
        ret  16
    }
}
// mov edx,vtbl ; mov ecx,ecxv ; mov eax,eaxIn ; push a3 ; push a2 ; push a1 ; call [edx+0x210] ; ret 24
__declspec(naked) uint32_t __stdcall ZIKLNKOBJ_vf083_CallSlot132(void* vtbl, void* ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2, uint32_t a3) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        call dword ptr [edx + 0x210]
        ret  24
    }
}
} // namespace

uint32_t __fastcall ZIKLNKOBJ_vf083(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x0043E670, self);
    void* const sys = h2::gp(0x006A8C64);
    void* const eng = h2::rdp(sys, 0x98);
    void* const mgr = h2::rdp(eng, 0xAD8);
    const uint32_t edi = ZIKLNKOBJ_vf083_CallSlot144(mgr, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(sys)),
                                                     static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x006864E0))), 0u);
    if (edi == 0u) {
        const uint32_t fn = h2::g<uint32_t>(0x006A8C88);
        if (fn != 0u) reinterpret_cast<void(__cdecl*)()>(static_cast<uintptr_t>(fn))();
        else __debugbreak();
    }
    void* const sys2 = h2::gp(0x006A8C64);
    void* const vt = reinterpret_cast<void*>(static_cast<uintptr_t>(*reinterpret_cast<volatile uint32_t*>(static_cast<uintptr_t>(edi))));    // mov ebx,[edi]
    const uint32_t w149 = h2::rd<uint16_t>(self, 0x149);
    const uint32_t w147 = h2::rd<uint16_t>(self, 0x147);
    const uint32_t r = h2::callThis<uint32_t>(0x00424310, h2::rdp(sys2, 0x98), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)));
    return ZIKLNKOBJ_vf083_CallSlot132(vt, reinterpret_cast<void*>(static_cast<uintptr_t>(edi)), r, r, w147, w149);
}

} // namespace h2::impl
