// FUN_005b6e20 -- 0x005B6E20 -- release the buffer owned by this: free the pointer at this+8 through the global allocator (when non-null) and clear the three header dwords.
//
//   uint32_t __thiscall FUN_005b6e20(void* this);                    // plain RET, no stack argument (twelve SEH unwind handlers: 0x006383CE .. 0x0063848C, `mov ecx,...; call`, EAX unused there)
//
//   p = [this+8];
//   if (p == 0) return 0;                               // EAX = p = 0 (`mov eax,[esi+8] ; test eax,eax ; jz`)
//   a = [[0x006643CC]];                                 // 0x006643CC (.rdata) = the ADDRESS of the allocator global 0x006A8C58; read once
//   r = a ? a->vf3(p) : 0x005A0D12(p);                  // operator_delete inlined: slot 3 (RET 4, ECX = a) or the CRT free (__cdecl; ECX = 0 = a)
//   [this+8] = 0; [this+4] = 0; [this+0] = 0;
//   return r;                                           // EAX = the free routine's result
//
// EAX AT THE RET (CALLEE-EAX): in both calls the original's EAX is p, and the free routine may leave EAX alone (allocator slot 3 = 0x0041B8B0 or the leaky 0x0041A9D0; the CRT free
// returns at once for p == 0, which cannot happen here but is not what decides it). So both calls go through naked thunks that load ECX, EAX (= p) and EDX (= the vtable) like the
// original (ZWINOBJSPRITEHOLDER_vf025's helpers).
// Globals: 0x006A8C58 (read, a pointer; declared in the lab test as a pointer global).
// Verified in the function lab (tests/lab/FUN_005b6e20.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// ecx = ecxv ; eax = eaxIn ; edx = edxv ; push a ; call fn   -- an original __thiscall callee with ONE stack argument (it pops it: RET 4), entered like the original's virtual call.
__declspec(naked) uint32_t __stdcall FUN_005b6e20_CallThis1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxv, uint32_t a) {
    __asm {
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        mov  edx, [esp + 16]
        push dword ptr [esp + 20]
        call dword ptr [esp + 8]
        ret  20
    }
}
// ecx = ecxv ; eax = eaxIn ; push a ; call fn ; add esp,4   -- an original __cdecl callee with ONE stack argument (the caller removes it).
__declspec(naked) uint32_t __stdcall FUN_005b6e20_CallCdecl1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a) {
    __asm {
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 16]
        call dword ptr [esp + 8]
        add  esp, 4
        ret  16
    }
}
} // namespace

uint32_t __fastcall FUN_005b6e20(void* self, void* /*edx*/) {
    const uint32_t p = h2::rd<uint32_t>(self, 8);
    if (p == 0u) return 0u;
    const void* const alloc = h2::gp(h2::g<uint32_t>(0x006643CC));
    uint32_t r;
    if (alloc != nullptr) {
        const uint32_t vt = h2::rd<uint32_t>(alloc, 0);
        const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0xC);
        r = FUN_005b6e20_CallThis1(fn, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(alloc)), p, vt, p);
    } else {
        r = FUN_005b6e20_CallCdecl1(h2::resolveCall(0x005A0D12), 0u, p, p);
    }
    h2::wr<uint32_t>(self, 8, 0u);
    h2::wr<uint32_t>(self, 4, 0u);
    h2::wr<uint32_t>(self, 0, 0u);
    return r;
}

} // namespace h2::impl
