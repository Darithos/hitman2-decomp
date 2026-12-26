// ZWINOBJSPRITEHOLDER vtable slot 17 -- 0x005AE3B0 -- remove the element at the iterator a1 from the holder's block list: the LAST element of the current (tail) block is moved
// into the hole, the tail block shrinks, and an emptied tail block is released.
//
//   uint32_t __thiscall ZWINOBJSPRITEHOLDER_vf017(ZWINOBJSPRITEHOLDER* this, ITER* a1);    // RET 4
//   this: +0x04 ?, +0x08 BLOCK* tail, +0x10 int perBlock, +0x14 int count, +0x18 int elemDwords      BLOCK: +0 BLOCK* prev, +4 ?, +8 int usedDwords, +0x10 data
//   ITER: +0 BLOCK* blk, +4 int idx (in dwords), +8 int dir
//
//   tail = this->8; e = this->18; this->14--; tail->8 -= e;                         (reads in this order, both RMWs on memory)
//   if (a1->8 > 0) { a1->4 -= e; if (result < 0) { a1->4 = this->10 - this->18; a1->0 = *(a1->0); } }   (signed `jle`, `jns` on the SUB result)
//   if (this->14 != 0) { src = this->8 + this->8->8 * 4 + 0x10; dst = a1->0 + a1->4 * 4 + 0x10; n = this->18 << 2;
//                        src != dst ? rep movsd n/4 + rep movsb n&3 (FORWARD copy, overlap behaves like that) : rep stosd/stosb 0x55555555 over src }
//   tail = this->8;
//   if (tail->8 != 0) return tail->8;                                                   (EAX = that used count, full)
//   this->8 = tail->0;
//   if (tail->0 != 0) { if (tail == a1->0) { a1->0 = tail->0; a1->4 = this->10; } this->8->4 = 0; return this->vf25(tail); }        EAX preload = tail->0
//   this->4 = 0; a1->0 = 0;
//   x = this->14; if (x != 0) x = g_pSysCom->vf9_cdecl(g_pSysCom, "<0x00699784>");   (`mov eax,[[0x6643D0]]; mov ecx,[eax]; push str; push eax; call [ecx+0x24]; add esp,8`)
//   return this->vf25(tail);                                                         EAX preload = x
//
// EAX AT THE RETs (R1): path 1 = tail->8 (non-zero). Paths 2/3 = the EAX left by this->vf25 (slot 25, RET 4); a slot that does not write EAX hands back the EAX the original had at
// the call (callee-EAX rule): tail->0 on path 2, on path 3 the diagnostic call's EAX (count != 0; itself a call through a loaded pointer that may leave EAX = the object) or the 0 read
// from this->14. Both calls therefore go through naked thunks that enter the callee with the original's ECX/EDX/EAX (vf25: ECX = this, EDX = vtable, EAX = preload, tail jump;
// diagnostic: ECX = its vtable, EAX = the object, __cdecl (object, string)) and return the callee's EAX as left.
// Globals: 0x006643D0 is an .rdata constant (= 0x006A8C5C, the address of g_pSysCom), read with g<>; g_pSysCom itself is a pointer global (declared by the lab test).
// Verified in the function lab (tests/lab/ZWINOBJSPRITEHOLDER_vf017.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline void* PP(uint32_t p) { return reinterpret_cast<void*>(static_cast<uintptr_t>(p)); }
inline uint32_t UP(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
// ECX = this, EDX = EAX preload, one stack arg (popped by the slot): mov eax,edx; mov edx,[ecx]; jmp [edx+0x64]   (slot 25)
__declspec(naked) uint32_t __fastcall ZWINOBJSPRITEHOLDER_vf017_Vf25(void* /*self*/, uint32_t /*eaxIn*/, uint32_t /*blk*/) {
    __asm {
        mov  eax, edx
        mov  edx, [ecx]
        jmp  dword ptr [edx + 64h]
    }
}
// eax = obj ; ecx = [obj] ; push 0x00699784 ; push eax ; call [ecx+0x24] ; add esp,8   -> EAX as the callee leaves it
__declspec(naked) uint32_t __stdcall ZWINOBJSPRITEHOLDER_vf017_Diag(uint32_t /*obj*/) {
    __asm {
        mov  eax, [esp + 4]
        mov  ecx, [eax]
        push 0x00699784
        push eax
        call dword ptr [ecx + 24h]
        add  esp, 8
        ret  4
    }
}
} // namespace

uint32_t __fastcall ZWINOBJSPRITEHOLDER_vf017(void* self, void* /*edx*/, void* a1) {
    void* const tail0 = h2::rdp(self, 0x08);
    const uint32_t e0 = h2::rd<uint32_t>(self, 0x18);
    h2::wr<uint32_t>(self, 0x14, h2::rd<uint32_t>(self, 0x14) - 1u);
    h2::wr<uint32_t>(tail0, 0x08, h2::rd<uint32_t>(tail0, 0x08) - e0);
    if (h2::rd<int32_t>(a1, 0x08) > 0) {
        const uint32_t e1 = h2::rd<uint32_t>(self, 0x18);
        const uint32_t idx = h2::rd<uint32_t>(a1, 0x04) - e1;
        h2::wr<uint32_t>(a1, 0x04, idx);
        if (static_cast<int32_t>(idx) < 0) {
            const uint32_t e2 = h2::rd<uint32_t>(self, 0x18);
            const uint32_t per = h2::rd<uint32_t>(self, 0x10);
            const void* const blk = h2::rdp(a1, 0x00);
            h2::wr<uint32_t>(a1, 0x04, per - e2);
            h2::wr<uint32_t>(a1, 0x00, h2::rd<uint32_t>(blk, 0x00));
        }
    }
    if (h2::rd<uint32_t>(self, 0x14) != 0u) {
        const uint32_t t = h2::rd<uint32_t>(self, 0x08);
        const uint32_t src = t + h2::rd<uint32_t>(PP(t), 0x08) * 4u + 0x10u;
        const uint32_t b = h2::rd<uint32_t>(a1, 0x00);
        const uint32_t dst = b + h2::rd<uint32_t>(a1, 0x04) * 4u + 0x10u;
        const uint32_t n = h2::rd<uint32_t>(self, 0x18) << 2;
        if (src != dst) {
            volatile uint32_t* d = static_cast<volatile uint32_t*>(PP(dst));
            const volatile uint32_t* s = static_cast<const volatile uint32_t*>(PP(src));
            for (uint32_t k = 0; k < (n >> 2); ++k) d[k] = s[k];
            volatile uint8_t* db = reinterpret_cast<volatile uint8_t*>(d + (n >> 2));
            const volatile uint8_t* sb = reinterpret_cast<const volatile uint8_t*>(s + (n >> 2));
            for (uint32_t k = 0; k < (n & 3u); ++k) db[k] = sb[k];
        } else {
            volatile uint32_t* d = static_cast<volatile uint32_t*>(PP(src));
            for (uint32_t k = 0; k < (n >> 2); ++k) d[k] = 0x55555555u;
            volatile uint8_t* db = reinterpret_cast<volatile uint8_t*>(d + (n >> 2));
            for (uint32_t k = 0; k < (n & 3u); ++k) db[k] = 0x55u;
        }
    }
    void* const tail = h2::rdp(self, 0x08);
    const uint32_t used = h2::rd<uint32_t>(tail, 0x08);
    if (used != 0u) return used;
    const uint32_t prev = h2::rd<uint32_t>(tail, 0x00);
    h2::wr<uint32_t>(self, 0x08, prev);
    if (prev != 0u) {
        if (UP(tail) == h2::rd<uint32_t>(a1, 0x00)) {
            h2::wr<uint32_t>(a1, 0x00, prev);
            h2::wr<uint32_t>(a1, 0x04, h2::rd<uint32_t>(self, 0x10));
        }
        h2::wr<uint32_t>(h2::rdp(self, 0x08), 0x04, 0u);
        return ZWINOBJSPRITEHOLDER_vf017_Vf25(self, prev, UP(tail));
    }
    h2::wr<uint32_t>(self, 0x04, 0u);
    h2::wr<uint32_t>(a1, 0x00, 0u);
    uint32_t x = h2::rd<uint32_t>(self, 0x14);
    if (x != 0u) {
        const uint32_t obj = h2::g<uint32_t>(h2::g<uint32_t>(0x006643D0));   // [0x006643D0] = 0x006A8C5C (g_pSysCom)
        x = ZWINOBJSPRITEHOLDER_vf017_Diag(obj);
    }
    return ZWINOBJSPRITEHOLDER_vf017_Vf25(self, x, UP(tail));
}

} // namespace h2::impl
