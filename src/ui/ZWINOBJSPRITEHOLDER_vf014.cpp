// ZWINOBJSPRITEHOLDER vtable slot 14 -- 0x005AE4B0 -- debug dump: allocate a 0x100-byte text buffer, _itoa() every value of every list node into it, free the buffer.
//
//   uint32_t __thiscall ZWINOBJSPRITEHOLDER_vf014(ZWINOBJSPRITEHOLDER* this);    // RET (no stack argument); EAX = the free routine's EAX (see below)
//
//   cell = [0x006643CC]; alloc = [cell];                                 // .rdata constant 0x006A8C58 -> the allocator-pointer global
//   buf  = alloc ? alloc->slot1(0x100) : 0x005A0D7B(0x100);              // `mov edx,[ecx]; call [edx+4]` / cdecl malloc (`add esp,4`)
//   for (t = this->0x04; t; t = t->next) ;                               // walk to the tail (reads [t+4]; the result is unused)
//   for (n = this->0x04; n; n = n->0x04) {                               // list nodes
//       s = buf; p = n + 0x10; i = 0; cnt = n->0x08;
//       if (cnt) {
//           do { 0x006192A9(*p, s, 10);                                  // __cdecl _itoa(value, buf, radix), result ignored
//                s += strlen(s);                                         // repne scasb
//                cnt = n->0x08;  p += this->0x18 * 4; ++i; } while (i != cnt);     // this->0x18 and n->0x08 re-read after every call
//           if (cnt) s[-1] = 0;                                          // `mov byte ptr [esi-1],0` (overwrites the last character)
//       }
//   }
//   alloc = [[0x006643CC]];                                              // the allocator global RE-READ
//   return alloc ? alloc->slot3(buf) : 0x005A0D12(buf);                  // `push eax; mov edx,[ecx]; call [edx+0xC]; add esp,0xC; ret` / `call 0x5A0D12; add esp,4`
//
// EAX AT THE RET (CALLEE-EAX): the result of the free call. Both targets can return WITHOUT writing EAX (the CRT free 0x005A0D12 returns straight away for 0; slot 3 of the
// allocator vtables is 0x0041B8B0 (not leaky) / 0x0041A9D0 (leaky)): the original's EAX at the call is buf, so the helpers below load EAX = buf (and ECX = alloc / 0, EDX = its
// vtable) like the original. The buffer is never read by anything but the loop itself.
// ARITY: allocator slot 1 = 0x0041B630 (RET 4), slot 3 (RET 4); 0x005A0D7B, 0x005A0D12 and 0x006192A9 are __cdecl (the caller pops).
// Globals: 0x006643CC is .rdata (constant, read with g<>); the allocator global 0x006A8C58 is reached THROUGH it (the lab test declares it as a pointer fixture).
// Verified in the function lab (tests/lab/ZWINOBJSPRITEHOLDER_vf014.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ecx = ecxv ; eax = eaxIn ; edx = edxv ; push a ; call fn   -- an original __thiscall callee with ONE stack argument (it pops it: RET 4).
__declspec(naked) uint32_t __stdcall ZWINOBJSPRITEHOLDER_vf014_CallThis1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxv, uint32_t a) {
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
__declspec(naked) uint32_t __stdcall ZWINOBJSPRITEHOLDER_vf014_CallCdecl1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a) {
    __asm {
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 16]
        call dword ptr [esp + 8]
        add  esp, 4
        ret  16
    }
}
inline void* PP(uint32_t p) { return reinterpret_cast<void*>(static_cast<uintptr_t>(p)); }
inline uint32_t P(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZWINOBJSPRITEHOLDER_vf014(void* self, void* /*edx*/) {
    const void* const alloc0 = h2::rdp(PP(h2::g<uint32_t>(0x006643CC)), 0);
    uint32_t buf;
    if (alloc0 != nullptr) {
        buf = h2::vcall<uint32_t>(alloc0, 1, 0x100u);
    } else {
        buf = h2::callCdecl<uint32_t>(0x005A0D7B, 0x100u);
    }
    const void* const head = h2::rdp(self, 4);
    for (const void* t = head; t != nullptr;) t = h2::rdp(t, 4);
    for (const void* n = head; n != nullptr; n = h2::rdp(n, 4)) {
        uint32_t s = buf;
        uint32_t p = P(n) + 0x10u;
        uint32_t cnt = h2::rd<uint32_t>(n, 8);
        if (cnt != 0u) {
            uint32_t i = 0;
            do {
                const uint32_t v = h2::rd<uint32_t>(PP(p), 0);
                h2::callCdecl<uint32_t>(0x006192A9, v, s, 10u);
                uint32_t len = 0;
                while (h2::rd<uint8_t>(PP(s), len) != 0u) ++len;
                s += len;
                const uint32_t stride = h2::rd<uint32_t>(self, 0x18);
                cnt = h2::rd<uint32_t>(n, 8);
                ++i;
                p += stride * 4u;
            } while (i != cnt);
            if (cnt != 0u) h2::wr<uint8_t>(PP(s - 1u), 0, 0u);
        }
    }
    const void* const alloc1 = h2::rdp(PP(h2::g<uint32_t>(0x006643CC)), 0);
    if (alloc1 != nullptr) {
        const uint32_t vt = h2::rd<uint32_t>(alloc1, 0);
        const uint32_t fn = h2::rd<uint32_t>(PP(vt), 0xC);
        return ZWINOBJSPRITEHOLDER_vf014_CallThis1(fn, P(alloc1), buf, vt, buf);
    }
    return ZWINOBJSPRITEHOLDER_vf014_CallCdecl1(h2::resolveCall(0x005A0D12), 0u, buf, buf);
}

} // namespace h2::impl
