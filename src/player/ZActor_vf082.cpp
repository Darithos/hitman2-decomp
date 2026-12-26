// ZActor vtable slot 82 -- 0x00464630 -- (re)initialise an actor: set the busy flag, run the base reset calls, fetch the ground vector pair, create the cached geometry ref and finish with two more virtual setters.
//
//   uint32_t __thiscall ZActor_vf082(ZActor* this);        // plain RET; EAX: see below
//
// this->0x55B = 1;  0x005BBFA0(this->8 /*ECX*/, 0x800000, 0);        // __thiscall, 2 stack args (RET 8); the result is ignored
// this.vf67(1, 0, 0, 0);                                              // call [vt+0x10C], 4 stack args
// 0x00480700(this);                                                   // __thiscall, no stack args (a `jmp 0x00471700` stub); the result is ignored
// this.vf16(1);                                                       // call [vt+0x40]
// this->0x557 = 0;  this->0x57C = this->0x580 = this->0x584 = 0;      // three zero dwords (V = this+0x57C)
// this.vf34(&V);                                                      // call [vt+0x88], 1 stack arg: the callee may fill V
// y = FLD(this->0x580);  FST this->0x653;  FSTP this->0x64F;          // x87 copy of V.y (the vtable pointer of `this` is read between the FLD and the stores)
// this.vf33(L2, L);                                                   // call [vt+0x84], 2 stack args: two 12-byte vec3 locals of the original's frame (L = S+4, L2 = S+0x10; the frame has 0x30 bytes
//                                                                     //   of locals, the real callee may write both completely)
// 0x005C1F30 (ECX = this+0x598, EDX = L2): vec3 negate (FLD / FCHS / FSTP), plain RET, register-passed arguments
// if (this->0x578 == 0) {
//     obj = (g_pSysInterface->0x98->0xAD8).vf158(0x686794, 0x684B2C, 1, 1);     // call [vt+0x278], 4 stack args (two are ADDRESSES of globals: h2::gaddr); g_pSysInterface POINTER, unchecked
//     obj.vf32(L2, L);                                                          // call [vt+0x80], 2 stack args
//     this->0x578 = 0x00424310(g_pSysInterface->0x98 (re-read), obj);           // GeomPtrToRef, __thiscall 1 stack arg
// }
// this.vf348();  this.vf345(1);                                       // call [vt+0x570] / [vt+0x564]
// r = this.vf130(0x686784);                                           // call [vt+0x208], 1 stack arg = the ADDRESS of a global (h2::gaddr)
// if (r == 0) return r;  return this.vf135(r, 5);                     // `test eax,eax ; jz end` ; call [vt+0x21C], 2 stack args
//
// EAX AT THE RET: 0 when vf130 returned 0, else the result of vf135. Callee-EAX (tools/audit_callee_eax.py machinery over data/vtables_raw.json): the receiver is `this`, so only the actor
// family matters: slot 130 = 0x0047C630 and slot 135 = 0x0047F050 write EAX on every path (neither is leaky), so plain virtual calls give the original's EAX. The results of 0x00480700 (the
// stub and 0x00471700), vf67, vf16, vf34, vf33, vf348, vf345, 0x005C1F30 (a leaky plain-RET routine) and the slot-158 / slot-32 calls never reach EAX at the RET.
// The locals are zero-initialised (the original leaves them as stack garbage until the callee writes them). Global read: 0x006A8C64 (pointer, twice, only on the creation path);
// address-of: 0x686794, 0x684B2C, 0x686784. Verified in the function lab (tests/lab/ZActor_vf082.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
}

uint32_t __fastcall ZActor_vf082(void* self, void* /*edx*/) {
    uint8_t* const me = static_cast<uint8_t*>(self);
    alignas(16) uint8_t loc[0x40] = {};                         // the original's locals: 0x30 bytes (+ margin); L = loc, L2 = loc + 0x0C
    uint8_t* const L = loc;
    uint8_t* const L2 = loc + 0x0C;
    h2::wr<uint8_t>(self, 0x55B, 1u);
    h2::callThis<uint32_t>(0x005BBFA0, h2::rdp(self, 8), 0x800000u, 0u);
    h2::vcall<uint32_t>(self, 67, 1u, 0u, 0u, 0u);
    h2::callThis<uint32_t>(0x00480700, self);
    h2::vcall<uint32_t>(self, 16, 1u);
    uint8_t* const V = me + 0x57C;
    h2::wr<uint32_t>(self, 0x557, 0u);
    h2::wr<uint32_t>(V, 0, 0u);
    h2::wr<uint32_t>(V, 4, 0u);
    h2::wr<uint32_t>(V, 8, 0u);
    h2::vcall<uint32_t>(self, 34, static_cast<void*>(V));
    {
        const uint8_t* const vy = me + 0x580;
        uint8_t* const d1 = me + 0x653;
        uint8_t* const d2 = me + 0x64F;
        __asm {
            mov   eax, vy
            fld   dword ptr [eax]
            mov   eax, d1
            fst   dword ptr [eax]
            mov   eax, d2
            fstp  dword ptr [eax]
        }
    }
    h2::vcall<uint32_t>(self, 33, static_cast<void*>(L2), static_cast<void*>(L));
    {
        typedef void(__fastcall * Neg)(void* dst, void* src);
        reinterpret_cast<Neg>(static_cast<uintptr_t>(0x005C1F30))(me + 0x598, L2);
    }
    if (h2::rd<uint32_t>(self, 0x578) == 0u) {
        void* const world = h2::rdp(h2::rdp(h2::gp(0x006A8C64), 0x98), 0xAD8);
        void* const obj = h2::vcall<void*>(world, 158, ptrBits(h2::gaddr(0x00686794)), ptrBits(h2::gaddr(0x00684B2C)), 1u, 1u);
        h2::vcall<uint32_t>(obj, 32, static_cast<void*>(L2), static_cast<void*>(L));
        void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
        const uint32_t ref = h2::callThis<uint32_t>(0x00424310, helper, ptrBits(obj));
        h2::wr<uint32_t>(self, 0x578, ref);
    }
    h2::vcall<uint32_t>(self, 348);
    h2::vcall<uint32_t>(self, 345, 1u);
    const uint32_t r = h2::vcall<uint32_t>(self, 130, ptrBits(h2::gaddr(0x00686784)));
    if (r == 0u) return r;
    return h2::vcall<uint32_t>(self, 135, r, 5u);
}

} // namespace h2::impl
