// ZTRACKLNKHM2 vtable slot 433 -- 0x0050CB70 -- find, in the list of the node "0x0068E2AC" of the engine, the entry that is a visible, not-yet-handled object of type 0x200425 whose vf129 equals the
// first argument and whose vf128(this) value is the SMALLEST so far; when the second argument is larger than the constant (0x0063B7F0) it must not be smaller than that minimum. Marks the winner (vf132(1))
// and returns its id, else 0.
//
//   uint32_t __thiscall ZTRACKLNKHM2_vf433(ZTRACKLNKHM2* this, uint32_t key, float limit);          // RET 8; EAX = the winning id or 0
//
// sys = [0x006A8C64]; node = (sys->0x98)->0xAD8;                                    // g_pSysInterface (global POINTER, used unchecked): 1st read
// n = node.vf144(0x0068E2AC, 0);  if (n == 0) return 0;                              // vtable +0x240, 2 stack args (RET 8); EAX at the call = sys; the full EAX is tested and used as a pointer
// float best = (float bits 0x7E967699);  uint32_t bestId = 0;                         // the original's frame: 7 dwords (0x1C bytes): best, tmp float, bestId, this, iterator (12 bytes)
// list = n->0x18;
// if (list) {
//     list.vf18(&it);  id = n->0x18 /* re-read */ .vf20(&it);                         // vtable +0x48 / +0x50, 1 stack arg each; `it` = the 12 bytes at frame+0x10 (the callee may write them all); it[0] == 0 ends
//     while (it[0] != 0) {
//         obj = 0x00424330(([0x006A8C64] /* read again every pass */)->0x98, id);      // __thiscall, 1 stack arg; used UNCHECKED
//         if ((al = obj.vf115(0x00200425)) && !(al = obj.vf131())) {                  // vtable +0x1CC / +0x20C, only AL tested
//             f = obj.vf128(this);                                                     // vtable +0x200; float in ST0, stored with fstp into the temp slot
//             r = obj.vf129();                                                         // vtable +0x204; the FULL EAX is compared with `key`; EAX at the call = what vf128 left in EAX (this on entry)
//             if (key == r && f < best) { best = f (raw bits); bestId = id; }         // fld f ; fcomp best ; test ah,5 ; jp skip: an ORDERED "less" updates
//         }
//         id = n->0x18 /* re-read */ .vf20(&it);
//     }
// }
// if (limit > [0x0063B7F0] && limit < best) return 0;                                  // fld limit ; fcomp [k] ; test ah,0x41 ; jnz   /   fld limit ; fcomp best ; test ah,5 ; jnp -> return 0
// if (bestId == 0) return 0;
// 0x00424330(([0x006A8C64] /* last read */)->0x98, bestId).vf132(1);                   // vtable +0x210, 1 stack arg, result unused
// return bestId;
//
// EAX AT THE RET: 0 or bestId (EAX = ESI, a value read from the iterator callee: any 32-bit value). Callee-EAX: slot 20 (result stored as the id) has no leaky target
// (tools/audit_callee_eax.py) and 0x00424330 writes the full EAX; slot 144 (the node query, result tested and used as a pointer), slot 128/129 are called on objects of ANY class and 0x0043BA90 /
// 0x00430540 / 0x0070F0 ... can return without writing EAX, so slot 144 goes through a naked preload thunk (EAX = sys) and the vf128 + vf129 pair through ONE naked thunk that keeps the EAX
// vf128 leaves for vf129 (the vf129 result is compared in full). The x87 compares of the floats run in __asm blocks (they decide only branches, but with NaN / denormal operands the status
// word has to be the live one). The slot-18/20 out parameter is a 12-byte frame area as in the original (audit_locals).
// Global read: 0x006A8C64 (pointer, read once per loop pass plus twice more). Verified in the function lab (tests/lab/ZTRACKLNKHM2_vf433.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ecx = ecxv, eax = eaxv, edx = edxv, TWO stack arguments (RET 8)
__declspec(naked) uint32_t __stdcall Vf433_CallV2(uintptr_t fn, uint32_t ecxv, uint32_t eaxv, uint32_t edxv, uint32_t a, uint32_t b) {
    __asm {
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        mov  ecx, [esp + 16]
        mov  eax, [esp + 20]
        mov  edx, [esp + 24]
        call dword ptr [esp + 12]
        ret  24
    }
}
// eax = thisArg ; obj.vf128(thisArg) -> ST0 ; fstp dword ptr [dst] ; obj.vf129() -> EAX (EAX as vf128 left it at the call) ; returns that EAX
__declspec(naked) uint32_t __stdcall Vf433_Call128_129(void* obj, uint32_t thisArg, uint32_t* dst) {
    __asm {
        mov  eax, [esp + 8]
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        push eax
        call dword ptr [edx + 0x200]
        mov  edx, [esp + 12]
        fstp dword ptr [edx]
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        call dword ptr [edx + 0x204]
        ret  12
    }
}
// fld a ; fcomp b ; fnstsw ax  -> the x87 status word
inline uint32_t Vf433_Cmp(uint32_t a, uint32_t b) {
    uint32_t sw;
    __asm {
        fld   dword ptr [a]
        fcomp dword ptr [b]
        fnstsw ax
        movzx eax, ax
        mov   sw, eax
    }
    return sw;
}
inline uint32_t Vf433_Bits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline void* Vf433_Ptr(uint32_t v) { return reinterpret_cast<void*>(static_cast<uintptr_t>(v)); }
inline uint32_t Vf433_Slot(uint32_t vt, unsigned slot) { return h2::rd<uint32_t>(Vf433_Ptr(vt), slot * 4u); }
} // namespace

uint32_t __fastcall ZTRACKLNKHM2_vf433(void* self, void* /*edx*/, uint32_t key, uint32_t limit) {
    uint32_t fr[7];                                                                   // sub esp,0x1c: fr[0] best, fr[1] tmp float, fr[2] bestId, fr[3] this, fr[4..6] iterator
    void* const sys = h2::gp(0x006A8C64);
    void* const node = h2::rdp(h2::rdp(sys, 0x98), 0xAD8);
    const uint32_t vtN = h2::rd<uint32_t>(node, 0);                                   // mov edx,[ecx]
    const uint32_t n = Vf433_CallV2(Vf433_Slot(vtN, 144), Vf433_Bits(node), Vf433_Bits(sys), vtN, Vf433_Bits(h2::gaddr(0x0068E2AC)), 0u);
    if (n == 0) return 0u;
    uint32_t esi = 0;
    fr[3] = Vf433_Bits(self);
    fr[2] = 0;
    fr[0] = 0x7E967699u;
    void* list = h2::rdp(Vf433_Ptr(n), 0x18);
    if (list) {
        h2::vcall<uint32_t>(list, 18, &fr[4]);
        uint32_t id = h2::vcall<uint32_t>(h2::rdp(Vf433_Ptr(n), 0x18), 20, &fr[4]);
        if (fr[4] != 0) {
            for (;;) {
                void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
                void* const obj = h2::callThis<void*>(0x00424330, eng, id);
                esi = fr[2];
                if (h2::vcall<uint8_t>(obj, 115, 0x00200425u) != 0 && h2::vcall<uint8_t>(obj, 131) == 0) {
                    const uint32_t r = Vf433_Call128_129(obj, fr[3], &fr[1]);
                    if (key == r) {
                        const uint32_t sw = Vf433_Cmp(fr[1], fr[0]);                  // fld tmp ; fcomp best ; test ah,5 ; jp
                        const uint32_t cc = (sw >> 8) & 0x05u;
                        if (cc == 0x01u || cc == 0x04u) {                             // ordered "less": new minimum
                            esi = id;
                            fr[2] = esi;
                            fr[0] = fr[1];
                        }
                    }
                }
                id = h2::vcall<uint32_t>(h2::rdp(Vf433_Ptr(n), 0x18), 20, &fr[4]);
                if (fr[4] == 0) break;
            }
        }
    }
    const uint32_t sw1 = Vf433_Cmp(limit, h2::g<uint32_t>(0x0063B7F0));               // fld limit ; fcomp [k] ; test ah,0x41 ; jnz
    if ((((sw1 >> 8) & 0x41u) == 0u)) {                                               // limit > k
        const uint32_t sw2 = Vf433_Cmp(limit, fr[0]);                                 // fld limit ; fcomp best ; test ah,5 ; jnp -> return 0
        const uint32_t cc = (sw2 >> 8) & 0x05u;
        if (cc == 0x01u || cc == 0x04u) return 0u;
    }
    if (esi == 0) return 0u;
    void* const eng2 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const o = h2::callThis<void*>(0x00424330, eng2, esi);
    h2::vcall<uint32_t>(o, 132, 1u);
    return esi;
}

} // namespace h2::impl
