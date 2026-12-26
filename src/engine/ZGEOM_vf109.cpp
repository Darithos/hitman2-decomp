// ZGEOM vtable slot 109 -- 0x0043CC50 -- (re)activate an object and, when bit 0x100000 of its flag word says it has children, all of its children: look the object / each child up through the
// engine object's ID tables and call the per-object activation methods; returns whether the final lookup of the object's own ID still resolves.
//
//   uint32_t __thiscall ZGEOM_vf109(ZGEOM* this);        // plain RET (no stack arguments); EAX = see below.  (MSVC SEH frame `push -1; push 0x62C50B; fs:[0]`: not observable, not reproduced)
//
// EO = [[0x006A8C64]+0x98];  id = 0x00424310(EO, this);                              (__thiscall RET 4; tail-jumps to 0x4283E0; EAX = a full 32-bit ID on every path)  -> EDI, kept in a register
// if (([[this+0xC] + 0x23] & 0x00100000) != 0) {                                      (dword read at +0x23, unaligned)  *** PATH A: the object has children ***
//     list L (7 dwords at E-0xB8, room 0xAC); 0x005AE590(ECX = &L);                    (plain RET: sets the vtable 0x63B438 and 0x20 / 0 / 1 fields)
//     X = [this+8];  (X is a stack dword E-0xC8, whose ADDRESS is handed to this->vf21)
//     while (X != 0) {                                                                 (do ... while, the first test is `if (X == 0) skip`)
//         EO = [[0x006A8C64]+0x98] (re-read);  0x005ADEC0(ECX = &L, 0x00424300(EO, X));  (list add: __thiscall RET 4)
//         this->vf21(&X);                                                              (`call [eax+0x54]`: the next child is written to X; the vtable pointer is read right before the call)
//         X = (volatile)X;
//     }
//     0x005AE270(&L, &it);  esi = 0x005AE2D0(&L, &it);                                 (list iterator: reset / next; it = 3 dwords at E-0xC4, RET 4 each)
//     if (it[0] != 0) do {
//         EO' = [[0x006A8C64]+0x98];  X = obj = 0x00424320(EO', esi);                  (ID -> object pointer or 0; stored in the stack dword)
//         if (obj != 0) {
//             if (!([obj+0x3C] & 0x800000)) { o = [obj+0x54]; if (o) o->vf82(); }      (`call [edx+0x148]`; no arguments)
//             if (0x00424320(EO'', esi) != 0) {                                        (three more lookups, global and [g+0x98] re-read each time; only the zero test counts)
//                 0x005BDB80(X, 1, 0, 0, 0);                                           (__thiscall RET 16, ECX = the stack dword X)
//                 if (0x00424320(EO''', esi) != 0) {
//                     0x005BDB80(X, 2, 0, 0, 0);
//                     if (0x00424320(EO'''', esi) != 0) {
//                         if (!([X+0x3C] & 0x800000)) { 0x005BBFA0(X, 0x800000, 0); o = [X+0x54]; if (o) o->vf83(); }   (X re-read from the stack dword, [X+0x54] re-read after the call)
//                         0x00424320(EO''''', esi);                                    (result ignored)
//                     }
//                 }
//             }
//         }
//         esi = 0x005AE2D0(&L, &it);
//     } while (it[0] != 0);
//     0x005AE5C0(&L);                                                                  (list destructor, result ignored)
// } else {                                                                              *** PATH B: a single object ***
//     if (!([[this+8] + 0x3C] & 0x800000)) this->vf82();                              (`call [eax+0x148]`)
//     if (!0x00424330(EO (re-read), id)) return 0;                                     (the `xor al,al` exits: EAX = 0 there, since the tested result was 0)
//     this->vf67(1, 0, 0, 0);                                                          (`call [edx+0x10C]`, 4 stack args)
//     if (!0x00424330(EO (re-read), id)) return 0;
//     this->vf67(2, 0, 0, 0);
//     if (!0x00424320(EO (re-read), id)) return 0;
//     e = [this+8] (re-read);  if (!([e+0x3C] & 0x800000)) { 0x005BBFA0(e, 0x800000, 0); this->vf83(); }
// }
// r = 0x00424320(EO (re-read), id);                                                    (the last call: EAX = r)
// return (r & 0xFFFFFF00) | (r != 0);                                                  `test eax,eax ; setnz al`: the upper 24 bits of the callee's EAX are kept (r is an object pointer or 0)
//
// EAX AT THE RET: 0 on the three `xor al,al` exits, else (r & ~0xFF) | (r != 0) with r = the result of 0x00424320 (EO, id) at 0x43CF14: the tail-jump chain 0x424320 -> 0x428400 writes EAX
// in full on every path (xor eax,eax / mov eax,[..] / add eax,esi), so the plain callThis result is the original's EAX: no preload needed. The same holds for the other direct callees (0x424300 ->
// 0x428370, 0x424310 -> 0x4283E0, 0x424330 -> 0x428470 -> 0x428400: all full writes) and for 0x5AE2D0 (vtable 0x63B530 slot 20: 0 or [eax], full). Virtual results are all ignored.
// LOCALS (R2): the original's frame below the SEH node (0xBC bytes): X (4 bytes at E-0xC8), it (12 bytes at E-0xC4) and L (the rest: 0xAC bytes at E-0xB8). The lab mocks write all of each.
// Unchecked by the lab: the real callees / slots (mocked); the SEH unwind; null `this+8` in path A (X = 0 skips the loop; driven), `this+8` null in path B (page 0), obj+0x54 pointers are driven both
// null and valid; registers other than ECX at the calls.
// Verified in the function lab (tests/lab/ZGEOM_vf109.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uint32_t bitsOf(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
void* ptrOf(uint32_t v) { return reinterpret_cast<void*>(static_cast<uintptr_t>(v)); }
void* engineObj() { return h2::rdp(h2::gp(0x006A8C64), 0x98); }          // mov ecx,[g] ; mov ecx,[ecx+0x98]: both loads at every use
struct ZGEOM_vf109_Frame {                                                 // the original's 0xBC-byte frame, lowest address first
    uint32_t x;          // E-0xC8
    uint32_t it[3];      // E-0xC4
    uint8_t  list[0xAC]; // E-0xB8 (up to the SEH node)
};
} // namespace

uint32_t __fastcall ZGEOM_vf109(void* self, void* /*edx*/) {
    ZGEOM_vf109_Frame fr;
    volatile uint32_t* const xp = &fr.x;
    volatile uint32_t* const itp = fr.it;
    const uint32_t id = h2::callThis<uint32_t>(0x00424310, engineObj(), bitsOf(self));
    void* const flagsObj = h2::rdp(self, 0xC);
    if ((h2::rd<uint32_t>(flagsObj, 0x23) & 0x00100000u) != 0u) {
        h2::callThis<uint32_t>(0x005AE590, fr.list);
        uint32_t x = h2::rd<uint32_t>(self, 8);
        *xp = x;
        if (x != 0u) {
            do {
                const uint32_t lid = h2::callThis<uint32_t>(0x00424300, engineObj(), x);
                h2::callThis<uint32_t>(0x005ADEC0, fr.list, lid);
                h2::vcall<uint32_t>(self, 21, static_cast<void*>(&fr.x));
                x = *xp;
            } while (x != 0u);
        }
        h2::callThis<uint32_t>(0x005AE270, fr.list, static_cast<void*>(fr.it));
        uint32_t esi = h2::callThis<uint32_t>(0x005AE2D0, fr.list, static_cast<void*>(fr.it));
        if (itp[0] != 0u) {
            do {
                const uint32_t objBits = h2::callThis<uint32_t>(0x00424320, engineObj(), esi);
                *xp = objBits;
                if (objBits != 0u) {
                    if ((h2::rd<uint32_t>(ptrOf(objBits), 0x3C) & 0x00800000u) == 0u) {
                        void* const o = h2::rdp(ptrOf(objBits), 0x54);
                        if (o != nullptr) h2::vcall<uint32_t>(o, 82);
                    }
                    if (h2::callThis<uint32_t>(0x00424320, engineObj(), esi) != 0u) {
                        h2::callThis<uint32_t>(0x005BDB80, ptrOf(*xp), 1u, 0u, 0u, 0u);
                        if (h2::callThis<uint32_t>(0x00424320, engineObj(), esi) != 0u) {
                            h2::callThis<uint32_t>(0x005BDB80, ptrOf(*xp), 2u, 0u, 0u, 0u);
                            if (h2::callThis<uint32_t>(0x00424320, engineObj(), esi) != 0u) {
                                void* const xo = ptrOf(*xp);
                                if ((h2::rd<uint32_t>(xo, 0x3C) & 0x00800000u) == 0u) {
                                    h2::callThis<uint32_t>(0x005BBFA0, xo, 0x00800000u, 0u);
                                    void* const o = h2::rdp(ptrOf(*xp), 0x54);
                                    if (o != nullptr) h2::vcall<uint32_t>(o, 83);
                                }
                                h2::callThis<uint32_t>(0x00424320, engineObj(), esi);
                            }
                        }
                    }
                }
                esi = h2::callThis<uint32_t>(0x005AE2D0, fr.list, static_cast<void*>(fr.it));
            } while (itp[0] != 0u);
        }
        h2::callThis<uint32_t>(0x005AE5C0, fr.list);
    } else {
        if ((h2::rd<uint32_t>(h2::rdp(self, 8), 0x3C) & 0x00800000u) == 0u) h2::vcall<uint32_t>(self, 82);
        if (h2::callThis<uint32_t>(0x00424330, engineObj(), id) == 0u) return 0u;
        h2::vcall<uint32_t>(self, 67, 1u, 0u, 0u, 0u);
        if (h2::callThis<uint32_t>(0x00424330, engineObj(), id) == 0u) return 0u;
        h2::vcall<uint32_t>(self, 67, 2u, 0u, 0u, 0u);
        if (h2::callThis<uint32_t>(0x00424320, engineObj(), id) == 0u) return 0u;
        void* const e = h2::rdp(self, 8);
        if ((h2::rd<uint32_t>(e, 0x3C) & 0x00800000u) == 0u) {
            h2::callThis<uint32_t>(0x005BBFA0, e, 0x00800000u, 0u);
            h2::vcall<uint32_t>(self, 83);
        }
    }
    const uint32_t r = h2::callThis<uint32_t>(0x00424320, engineObj(), id);
    return (r & 0xFFFFFF00u) | (r != 0u ? 1u : 0u);
}

} // namespace h2::impl
