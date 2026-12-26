// ZItemTemplateAmmo vtable slot 200 (NextPooledProjectile) -- 0x00478810 -- return the next projectile of a ring pool, creating it on demand.
//
//   uint32_t __thiscall ZItemTemplateAmmo_vf200_NextPooledProjectile(ZItemTemplateAmmo* this);        // plain RET; EAX = the pooled object (0 when vf198 gives none)
//
// idx = this->0xA0;  pool = this->0x98;                                        // pool = array of references (dwords), idx = ring cursor (both re-read below)
// if (pool[idx] == 0) {                                                        // empty slot: create the object
//     proto = this->vf198();                                                   // vtable +0x318, no stack arg; EAX at the call = idx
//     if (proto == 0) return 0;
//     helper = [g_pSysInterface]->0x98;   cfg = helper->0xAD8;                 // g_pSysInterface (global POINTER, used unchecked)
//     obj = proto->vf106(cfg, 0, 0, 0, 0, 0, 1);                               // vtable +0x1A8, 7 stack args (RET 28); EAX at the call = proto
//     ref = 0x00424310([g_pSysInterface]->0x98, obj);                          // GeomPtrToRef, __thiscall, 1 stack arg; the global is RE-READ
//     this->0x98[this->0xA0] = ref;                                            // both fields re-read from memory
// }
// idx = this->0xA0;  ref = this->0x98[idx];  n = this->0x9C;  idx++;           // reads in this order
// this->0xA0 = idx;  if (idx == n) this->0xA0 = 0;                             // ring wrap
// o = 0x00424330([g_pSysInterface]->0x98, ref);                                // GeomRefToPtr, __thiscall, 1 stack arg (EAX written on every path); global re-read
// if (bit 10 of o->0x8->0x3C is SET) o->vf12();                                // `shr ecx,10 ; not cl ; test cl,1`: vtable +0x30, no args
// return o;                                                                    // `mov eax,esi`
//
// Callee-EAX: the two virtual calls whose results are used (vf198: tested for 0; vf106: passed on as the argument of 0x00424310) go through naked thunks that preload ECX and EAX
// like the original (EAX = idx, resp. EAX = proto); a callee that returns without writing EAX hands back that preloaded value. 0x00424310 / 0x00424330 are
// `mov ecx,[ecx+4]; jmp ...` and write the full EAX on every path (read from their asm; the targets end in xor eax,eax / mov eax,[..] / test-and-ret with EAX = 0). vf12's result is ignored.
// Global read: 0x006A8C64 (pointer, three reads). Verified in the function lab (tests/lab/ZItemTemplateAmmo_vf200_NextPooledProjectile.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,ecxv ; mov eax,eaxIn ; call fn   -- __thiscall virtual method WITHOUT stack arguments that may return without writing EAX
__declspec(naked) uint32_t __stdcall NextPooledProjectile_Call0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
// push 7 arguments ; mov ecx,ecxv ; mov eax,eaxIn ; call fn   -- __thiscall virtual method with SEVEN stack arguments (RET 28)
__declspec(naked) uint32_t __stdcall NextPooledProjectile_Call7(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5,
                                                                 uint32_t a6, uint32_t a7) {
    __asm {
        push dword ptr [esp + 40]
        push dword ptr [esp + 40]
        push dword ptr [esp + 40]
        push dword ptr [esp + 40]
        push dword ptr [esp + 40]
        push dword ptr [esp + 40]
        push dword ptr [esp + 40]
        mov  edx, [esp + 32]
        mov  ecx, [esp + 36]
        mov  eax, [esp + 40]
        call edx
        ret  40
    }
}
uint32_t slotFn(const void* obj, unsigned slot) {
    return h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::rd<uint32_t>(obj, 0))), slot * 4);
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZItemTemplateAmmo_vf200_NextPooledProjectile(void* self, void* /*edx*/) {
    const uint32_t me = ptrBits(self);
    const uint32_t idx = h2::rd<uint32_t>(self, 0xA0);
    void* pool = h2::rdp(self, 0x98);
    if (h2::rd<uint32_t>(pool, idx * 4u) == 0) {
        const uint32_t proto = NextPooledProjectile_Call0(slotFn(self, 198), me, idx);
        if (proto == 0) return 0u;
        void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
        const uint32_t cfg = h2::rd<uint32_t>(helper, 0xAD8);
        const uint32_t fn = slotFn(reinterpret_cast<const void*>(static_cast<uintptr_t>(proto)), 106);
        const uint32_t obj = NextPooledProjectile_Call7(fn, proto, proto, cfg, 0u, 0u, 0u, 0u, 0u, 1u);
        const uint32_t ref = h2::callThis<uint32_t>(0x00424310, h2::rdp(h2::gp(0x006A8C64), 0x98), obj);
        const uint32_t idx2 = h2::rd<uint32_t>(self, 0xA0);
        void* const pool2 = h2::rdp(self, 0x98);
        h2::wr<uint32_t>(pool2, idx2 * 4u, ref);
    }
    const uint32_t cur = h2::rd<uint32_t>(self, 0xA0);
    void* const pool3 = h2::rdp(self, 0x98);
    const uint32_t ref = h2::rd<uint32_t>(pool3, cur * 4u);
    const uint32_t n = h2::rd<uint32_t>(self, 0x9C);
    const uint32_t next = cur + 1u;
    h2::wr<uint32_t>(self, 0xA0, next);
    if (next == n) h2::wr<uint32_t>(self, 0xA0, 0u);
    void* const o = h2::callThis<void*>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), ref);
    const void* const flags = h2::rdp(o, 0x8);
    if (((h2::rd<uint32_t>(flags, 0x3C) >> 10) & 1u) != 0) h2::vcall<uint32_t>(o, 12);
    return ptrBits(o);
}

} // namespace h2::impl
