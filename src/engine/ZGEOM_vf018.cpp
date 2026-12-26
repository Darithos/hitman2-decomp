// ZGEOM vtable slot 18 (0x0043BDC0, also reached from vf019's `call [eax+0x48]`) -- tear down this's data block (this+0x10): run the two preparatory virtuals, release the sub-blocks through the
// game allocator 0x004029D0 and clear the pointer.
//
//   uint32_t __thiscall ZGEOM_vf018(void* this);        // plain RET (no stack argument); EAX = 0 (no data block) or the result of the LAST 0x004029D0 call, see below
//
// blk = *(this + 0x10);  if (!blk) return 0;
// this.vf2();  this.vf77();                                           // vtable +0x08 and +0x134, no argument, results dead
// a = *(*(this + 0x10) + 0x0C);                                       // "heap pointer" field
// if (a) { e = *(*(*0x006A8C64 + 0x98) + 0x1C47);                     // UNALIGNED dword of the engine object (g_pSysInterface: global POINTER, used unchecked)
//          if (a < e || e == 0 || !(a < e + (*(e - 8) & 0x1FFFFFFF))) free(a); }      //  free = 0x004029D0 (__cdecl, 1 argument, plain RET)
// q = *(*(this + 0x10) + 0x10);  if (q) free(q);
// r = *(*(this + 0x10) + 0x1C);                                       // sub-record
// if (r) {
//     s = *(r + 4);  if (s) { x = *(s + 4);  if (x) [0x006A8C7C]->vf26(x); }    // vtable +0x68 of the pointer global 0x006A8C7C, 1 argument, result dead
//     r2 = *(*(this + 0x10) + 0x1C);                                  // re-read
//     if (r2) { b = *(r2 + 4);  if (b) { callThis(0x0043E910, b); free(b); *(r2 + 4) = 0; }  free(r2); }
// }
// free(*(this + 0x10));  *(this + 0x10) = 0;
// return <EAX of the last free(*(this+0x10))>;
//
// EAX AT THE RET: 0 on the early exit; otherwise the EAX of the LAST 0x004029D0 call. 0x004029D0 can return without writing EAX: it ends in `call [vt+0x0C]; ret` on the allocator object
// 0x006A8C58 (class unknown, one known slot-3 target 0x005ADF70 is statically leaky) or in a tail jump to 0x005A0D12 (also leaky), so its result may be the EAX it was entered with. The original
// enters every 0x004029D0 call with a path-dependent EAX that this function tracks exactly (`eax` below): f1 (the range check) with the engine field `e`, f2 with q, f3 with the
// 0x0043E910 result, f4 with the sub-record pointer (r2) or the f3 result, and the last call with 0 (no sub-record), r2 (no r2 record) or the f4 result. All five calls go through the naked
// cdecl helper that preloads EAX; 0x0043E910 is non-leaky (writes EAX on its only path), so a plain callThis is exact for it.
// Original frame: no locals (only the register pushes). Global reads: 0x006A8C64 (pointer, once, only when `a` is non-zero), 0x006A8C7C (pointer, once, only on the x != 0 path).
// Not checked by the lab: the real 0x004029D0 / 0x0043E910 / virtual methods (mocked); the stack/register state inside the allocator (ECX/EDX are clobbered by 0x004029D0 in both).
// Verified in the function lab (tests/lab/ZGEOM_vf018.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push a1 ; mov edx, fn ; mov eax, eaxIn ; call edx ; add esp,4   -- the __cdecl allocator release 0x004029D0 (1 argument), whose result is used (it may return without writing EAX)
__declspec(naked) uint32_t __stdcall ZGEOM_vf018_FreeEax(uintptr_t fn, uint32_t eaxIn, uint32_t a1) {
    __asm {
        push dword ptr [esp + 12]
        mov  edx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        add  esp, 4
        ret  12
    }
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
uint32_t freeEax(uint32_t eaxIn, uint32_t a1) { return ZGEOM_vf018_FreeEax(h2::resolveCall(0x004029D0), eaxIn, a1); }
} // namespace

uint32_t __fastcall ZGEOM_vf018(void* self, void* /*edx*/) {
    if (h2::rd<uint32_t>(self, 0x10) == 0u) return 0u;
    h2::vcall<uint32_t>(self, 2);
    h2::vcall<uint32_t>(self, 77);
    uint32_t eax = h2::rd<uint32_t>(self, 0x10);                         // mov eax,[esi+0x10]
    const uint32_t a = h2::rd<uint32_t>(h2::rdp(self, 0x10), 0x0C);
    if (a != 0u) {
        const uint32_t e = h2::rd<uint32_t>(h2::rdp(h2::gp(0x006A8C64), 0x98), 0x1C47);
        eax = e;                                                          // mov eax,[eax+0x1c47]
        bool freeIt;
        if (a < e) freeIt = true;
        else if (e == 0u) freeIt = true;
        else freeIt = !(a < (h2::rd<uint32_t>(reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(e)) - 8, 0) & 0x1FFFFFFFu) + e);
        if (freeIt) eax = freeEax(e, a);
    }
    // 0x0043BE19: q = [[esi+0x10]+0x10]
    const uint32_t q = h2::rd<uint32_t>(h2::rdp(self, 0x10), 0x10);
    eax = q;
    if (q != 0u) eax = freeEax(q, q);
    // 0x0043BE2C
    const uint32_t r = h2::rd<uint32_t>(h2::rdp(self, 0x10), 0x1C);
    eax = r;
    if (r != 0u) {
        const uint32_t s = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(r)), 4);
        eax = s;
        if (s != 0u) {
            const uint32_t x = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(s)), 4);
            eax = x;
            if (x != 0u) h2::vcall<uint32_t>(h2::gp(0x006A8C7C), 26, x);     // result dead: EAX is overwritten by the next `mov eax,[esi+0x10]`
        }
        // 0x0043BE51
        const uint32_t blk2 = h2::rd<uint32_t>(self, 0x10);                // mov eax,[esi+0x10]  (read once: EAX stays this block pointer while EDI = r2)
        const uint32_t r2 = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(blk2)), 0x1C);
        eax = blk2;
        if (r2 != 0u) {
            void* const r2p = reinterpret_cast<void*>(static_cast<uintptr_t>(r2));
            const uint32_t b = h2::rd<uint32_t>(r2p, 4);
            if (b != 0u) {
                const uint32_t r4 = h2::callThis<uint32_t>(0x0043E910, reinterpret_cast<const void*>(static_cast<uintptr_t>(b)));
                eax = freeEax(r4, b);
                h2::wr<uint32_t>(r2p, 4, 0u);
            }
            eax = freeEax(eax, r2);
        }
    }
    // 0x0043BE84
    const uint32_t blk = h2::rd<uint32_t>(self, 0x10);
    eax = freeEax(eax, blk);
    h2::wr<uint32_t>(self, 0x10, 0u);
    return eax;
}

} // namespace h2::impl
