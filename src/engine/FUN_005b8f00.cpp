// FUN_005b8f00 -- 0x005B8F00 -- iozip.cpp: replaces the data buffer of entry `idx` of a pointer-indexed list: copies `n` bytes from `src` into a freshly allocated buffer, frees the old one and records the size.
// The index table [this+0x14] (capacity [this+0x10]) is rebuilt first from the entry list [this+0x18] when `idx` is past the capacity.
//
//   uint32_t __thiscall FUN_005b8f00(void* this, int idx, const void* src, uint32_t n);   // RET 12
//
//   if (idx >= (int)[this+0x10]) {                                    // signed compare (jl)
//       if ([this+0x14]) free([this+0x14]);
//       [this+0x10] = this->vf11();  (slot 0x2C, no stack argument: new capacity)             // receiver = own `this`; EAX is entered with the vtable pointer (preloaded, rule (ao))
//       [this+0x14] = alloc([this+0x10] * 4);
//       for (node = [this+0x18], i = 0; node; node = [node+8], i += 4) [[this+0x14] + i] = node;       // the entry list is linked through [node+8]; [this+0x14] re-read per store
//       if (idx >= (int)[this+0x10]) return 0;                          // EAX = 0 (the loop's last `mov eax,[node+8]` / the empty list)
//   }
//   e = [[this+0x14] + idx*4];   if (e == 0) return [this+0x14];        // EAX = the table pointer
//   old = [e+0xC];  [e+0xC] = buf = alloc(n);  copy n bytes (rep movsd n/4, rep movsb n%4);  [e+0x10] = n;   free(old);   return <free's result>
//   alloc(x)/free(p) are the system allocator object g = [0x006A8C58] (read via the .rdata dword 0x006643CC; re-read at every use):  g ? g->vf1(x) / g->vf3(p) (+4 / +0xC, 1 arg each)
//                                                                                                       : _malloc(x & 0x1FFFFFFF) = 0x005A0D7B (cdecl, 1 arg) / 0x005A0D12 (cdecl, 1 arg, CRT free).
// EAX AT THE RET: free(old)'s result (g slot 3 entered with EAX = old: preloaded, the lab mock is a pass-through; 0x005A0D12's result in the CRT branch), or 0 / the table pointer on the early exits.
// Convention: ECX = this (moved to ESI first), three stack arguments, RET 12 (the only reference is slot 26 of the vtable 0x0065F570, the one FUN_005b8420 stores: slot 11 of that vtable = 0x005B91C0 counts the entry list at [this+0x18], plain RET, writes EAX on every path; a subclass override is not excluded, hence the preloaded EAX).
// The original keeps the old buffer in its own argument slot (writes own arg slot: callee-pop convention, harmless). Filler inside the size: `mov edi,edi` at 0x005B8F6E (pad 0x005B8F6E(2 bytes, skipped:
// dead alignment before the loop head, the C++ loop reproduces the semantics).
// Verified in the function lab (tests/lab/FUN_005b8f00.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// this->vf11() entered with EAX = the vtable pointer (mov eax,[ecx] ; call [eax+0x2C]): the callee may return without writing EAX.
__declspec(naked) uint32_t __stdcall F8f00_CallSlot11(void* /*obj*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [ecx]
        call dword ptr [eax + 0x2c]
        ret  4
    }
}
// g->vf3(p) entered with EAX = p (mov eax,p ; mov edx,[ecx] ; push eax ; call [edx+0xC]): the result is the function's EAX.
__declspec(naked) uint32_t __stdcall F8f00_FreeEax(void* /*g*/, uint32_t /*p*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        mov  edx, dword ptr [ecx]
        push eax
        call dword ptr [edx + 0xc]
        ret  8
    }
}
inline void F8f00_Free(uint32_t p) {
    void* const g = h2::gp(0x006A8C58);
    if (g != nullptr) F8f00_FreeEax(g, p);   // EAX = p at the call, as the original (EAX = the pointer just loaded)
    else callCdecl<uint32_t>(0x005A0D12, p);
}
inline uint32_t F8f00_Alloc(uint32_t x) {
    void* const g = h2::gp(0x006A8C58);
    if (g != nullptr) return vcall<uint32_t>(g, 1, x);
    return callCdecl<uint32_t>(0x005A0D7B, x & 0x1FFFFFFFu);
}
} // namespace

uint32_t __fastcall FUN_005b8f00(void* self, void* /*edx*/, int idx, const void* src, uint32_t n) {
    uint8_t* const s = static_cast<uint8_t*>(self);
    if (idx >= rd<int>(s, 0x10)) {
        const uint32_t oldTab = rd<uint32_t>(s, 0x14);
        if (oldTab != 0) F8f00_Free(oldTab);
        wr<uint32_t>(s, 0x10, F8f00_CallSlot11(s));
        wr<uint32_t>(s, 0x14, F8f00_Alloc(rd<uint32_t>(s, 0x10) << 2));
        uint32_t node = rd<uint32_t>(s, 0x18);
        for (uint32_t i = 0; node != 0; i += 4) {
            wr<uint32_t>(rdp(s, 0x14), i, node);
            node = rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(node)), 8);
        }
        if (idx >= rd<int>(s, 0x10)) return 0u;
    }
    uint8_t* const tab = static_cast<uint8_t*>(rdp(s, 0x14));
    uint8_t* const e = static_cast<uint8_t*>(rdp(tab, static_cast<intptr_t>(idx) * 4));
    if (e == nullptr) return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(tab));
    const uint32_t old = rd<uint32_t>(e, 0xC);
    uint8_t* const buf = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(F8f00_Alloc(n)));
    wr<uint32_t>(e, 0xC, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(buf)));
    const uint8_t* sp = static_cast<const uint8_t*>(src);
    uint8_t* dp = buf;
    for (uint32_t k = n >> 2; k != 0; --k) { wr<uint32_t>(dp, 0, rd<uint32_t>(sp, 0)); sp += 4; dp += 4; }
    for (uint32_t k = n & 3u; k != 0; --k) { *dp++ = *sp++; }
    wr<uint32_t>(e, 0x10, n);
    void* const g = h2::gp(0x006A8C58);
    if (g != nullptr) return F8f00_FreeEax(g, old);
    return callCdecl<uint32_t>(0x005A0D12, old);
}

} // namespace h2::impl
