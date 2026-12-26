// ZENVIRONMENT::vf082 -- 0x0043A2F0 -- cache this object's first "flag 0x4000" and "flag 0x8000" peers.
//
//   uint32_t __thiscall ZENVIRONMENT_vf082(ZENVIRONMENT* this);                                      // RET; RETURNS EAX (callers read it): see below
//
// EAX AT THE RET: early exit (flags & 0xC000 set): EAX = this->0x18 (the dword the test just loaded). Otherwise the loop only ends when the last
// vf144 call returned null, and that result stays in EAX through the POPs: EAX = 0 (the last `n`).
//
// if (this->0x18 & 0xC000) return this->0x18;
// n = this.vf9().vf144(KEY, 0);                                    // KEY = the constant at 0x00684F8C
// while (n) {
//     a = n.vf9();  b = this.vf9();
//     if (a == b) { if (n->0x18 & 0x4000) this->0x1C = n;  if (n->0x18 & 0x8000) this->0x20 = n; }
//     link = n->0x8;  n = this.vf9().vf144(KEY, link);
// }
//
// CALLEE-LEAK FIX (HOOKED in the played set): vf144 (RET 8) can return WITHOUT writing EAX, which hands back the EAX it was called with; the original keeps that value as `n`
// (`mov esi,eax ; test esi,esi`), so it steers the loop (a non-null "node" = the owner) as well as the final EAX. In the original both vf144 calls have EAX = the owner:
//   first call (0x0043A30C):  `mov ecx,eax ; call [edx+0x240]` right after the vf9 call that returned the owner   -> EAX = owner
//   loop call  (0x0043A35D):  the same after the second vf9 call                                                   -> EAX = owner
// A plain C++ vcall returns whatever EAX the compiler held, so both calls go through a naked thunk (ZENVIRONMENT_vf082_CallThisEax2) that loads ECX, EAX = ECX = owner and the two
// stack arguments like the original (the vtable slot is read right before each call, like the original's `mov edx,[eax]`). The slot's leaky target seen by the audit is
// 0x0043BA90 (ZBoxPrimitive, a one-argument method: not a valid receiver of this two-argument call); the real receivers (ZGROUP family, 0x004410E0 RET 8) write EAX on every path, so
// this is defensive, but the thunk makes the result exact for any receiver.
//
// Verified in the function lab (tests/lab/ZENVIRONMENT_vf082.cpp), full EAX compared; the slot-144 mock is a naked EAX pass-through that sometimes returns without writing EAX
// (the walk then treats the owner as a node, exactly like the original).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; push a2 ; push a1 ; call fn   -- an original __thiscall method with TWO stack arguments (RET 8) that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZENVIRONMENT_vf082_CallThisEax2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    __asm {
        push dword ptr [esp + 20]       // a2
        push dword ptr [esp + 20]       // a1
        mov  edx, [esp + 12]            // fn
        mov  ecx, [esp + 16]            // ecxv
        mov  eax, [esp + 20]            // eaxIn
        call edx
        ret  20
    }
}
inline uint32_t u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZENVIRONMENT_vf082(void* self, void* /*edx*/) {
    const uint32_t flags = rd<uint32_t>(self, 0x18);
    if ((flags & 0xC000u) != 0) return flags;
    constexpr uint32_t kKey = 0x684F8Cu;
    void* owner = h2::vcall<void*>(self, 9);
    void* n = reinterpret_cast<void*>(static_cast<uintptr_t>(
        ZENVIRONMENT_vf082_CallThisEax2(rd<uint32_t>(rdp(owner, 0), 144u * 4u), u32(owner), u32(owner), kKey, 0u)));          // EAX at the call = owner
    while (n != nullptr) {
        void* const a = h2::vcall<void*>(n, 9);
        void* const b = h2::vcall<void*>(self, 9);
        if (a == b) {
            if ((rd<uint32_t>(n, 0x18) & 0x4000u) != 0) wr<uint32_t>(self, 0x1C, u32(n));
            if ((rd<uint32_t>(n, 0x18) & 0x8000u) != 0) wr<uint32_t>(self, 0x20, u32(n));
        }
        const uint32_t link = rd<uint32_t>(n, 0x8);
        owner = h2::vcall<void*>(self, 9);
        n = reinterpret_cast<void*>(static_cast<uintptr_t>(
            ZENVIRONMENT_vf082_CallThisEax2(rd<uint32_t>(rdp(owner, 0), 144u * 4u), u32(owner), u32(owner), kKey, link)));    // EAX at the call = owner
    }
    return u32(n);                                                   // the last vf144 result, which ended the loop: always 0
}

} // namespace h2::impl
