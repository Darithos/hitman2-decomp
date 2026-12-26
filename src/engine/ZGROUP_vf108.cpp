// ZGROUP vtable slot 108 (in every class that inherits it: ZGROUP / ZWINGROUP / ZItem* / ZWINDOWS / ZBUTTON / ZCONTROL / ZPANEL / ZSlider / ZCar ...) -- 0x0043FCE0 -- create a child object through
// virtual slot 107, hand it the two optional arguments, then walk the list of its children and switch the visual/helper sub-objects of every live child on (flags, 0x800000 marker).
//
//   uint32_t __thiscall ZGROUP_vf108(ZGROUP* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7);     // RET 28; EAX = child or 0
//
//   child = this.vf107(a1, a2, a5, a6, a7);                  // `call [vtable+0x1AC]` with the pushes (a7, a6, a5, a2, a1): the FIRST argument is a1; a3 and a4 are not passed here
//   if (child == 0) return 0;                                // EAX = 0 (the tested value)
//   engine = [[0x006A8C64] + 0x98];                          // re-read from the global before EVERY use below
//   h0 = engine.0x00424310(child);                           // __thiscall, RET 4 (tail jump to 0x004283E0: GeomPtrToRef)   -> EBX
//   if (a3 != 0 && a4 != 0) child.vf30(a3, a4);              // `call [vtable+0x78]`, args (a3, a4)  ([esp+0xE0] / [esp+0xE4] after the call's pops = the 3rd and 4th stack arguments)
//   List L (local, constructed by 0x005AE590 at frame+0x10);
//   X = [child+8];  if (X != 0) do {                         // X is a local (frame+0): its ADDRESS is passed to vf21 (RET 4), which advances it
//        L.0x005ADEC0( engine.0x00424300(X) );               // add the reference
//        child.vf21(&X);
//   } while (X != 0);                                        // X re-read from memory
//   L.0x005AE270(&Y);  it = L.0x005AE2D0(&Y);                // Y is a local (frame+4); 0x005AE2D0 (RET 4) returns the next entry (EAX; the original's ESI) and updates Y
//   if (Y != 0) do {                                         // Y re-read from memory
//        X = P = engine.0x00424320(it);                      // GeomRefToBasePtr (RET 4, tail jump): the pointer is stored into the local X, also when null
//        if (P != 0 && !([P+0x3C] & 0x800000)) {             // `test [eax+0x3c],0x800000; jnz skip`
//            if (c = [P+0x54]) c.vf82();                     // `call [vtable+0x148]`, no args
//            if (engine.0x00424320(it) != 0) {               // each lookup is repeated afresh (the global and the engine field re-read)
//                X.0x005BDB80(1, 0, 0, 0);                   // ecx = X (the local, re-read); RET 16
//                if (engine.0x00424320(it) != 0) {
//                    X.0x005BDB80(2, 0, 0, 0);
//                    if (engine.0x00424320(it) != 0) {
//                        X.0x005BBFA0(0x800000, 0);          // RET 8: set flag 0x800000
//                        if (c = [X+0x54]) c.vf83();         // `call [vtable+0x14C]`, no args; X and [X+0x54] re-read
//                        engine.0x00424320(it);              // result ignored
//                    } } }
//        }
//        it = L.0x005AE2D0(&Y);
//   } while (Y != 0);
//   r = engine.0x00424320(h0);   L.~L() (0x005AE5C0, RET 0);   return r != 0 ? child : 0;
//
// EAX AT THE RET: `mov eax,edi` (the child pointer, full) or `xor eax,eax`. The slot-107 result is the child pointer: its targets (0x0043FC60 for the whole ZGROUP family, 0x004BFEB0 ZScrollbar) write EAX
// in full (audit_callee_eax leaky=False), so no preload; likewise the three engine lookups (tail jumps to 0x00428370 / 0x004283E0 / 0x00428400), 0x005AE2D0 and the slot 21 / 30 / 82 / 83 targets are
// not leaky (checked with tools/audit_callee_eax.py: slot 82 has leaky targets in other classes but its result is dead here).
// R2: the original reserves `sub esp,0xBC` bytes: X at frame+0, Y at frame+4 and the list object L at frame+0x10 (room up to the end of the 0xBC bytes = 0xAC bytes; the real list object
// 0x005AE590 initialises 0x1C of them). The same layout is reproduced in one 0xBC-byte local array so every pointer handed to game code has at least the original's room.
// The MSVC 6 exception frame (push -1 / handler 0x0062C67B / fs:[0], state variable 0 -> -1) is NOT reproduced (not observable). The saved EBX/ESI/EDI are callee-saved registers.
// Globals: 0x006A8C64 (g_pSysInterface pointer, read at every engine use, used unchecked; engine field +0x98).
// Unchecked by the lab: the real list object / engine lookups (mocked) and the real child vf107.
// Verified in the function lab (tests/lab/ZGROUP_vf108.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline const void* P(uint32_t a) { return reinterpret_cast<const void*>(static_cast<uintptr_t>(a)); }
inline const void* engine() { return h2::rdp(h2::gp(0x006A8C64), 0x98); }          // re-read from the global each time
inline uint32_t lookup(uint32_t ref) { return h2::callThis<uint32_t>(0x00424320, engine(), ref); }
} // namespace

uint32_t __fastcall ZGROUP_vf108(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7) {
    uint8_t frame[0xBC];                                    // the original's `sub esp,0xBC` area: X at +0, Y at +4, the list object at +0x10
    uint8_t* const X = frame + 0;
    uint8_t* const Y = frame + 4;
    uint8_t* const L = frame + 0x10;
    const uint32_t child = h2::vcall<uint32_t>(self, 107, a1, a2, a5, a6, a7);
    if (child == 0u) return 0u;
    const uint32_t h0 = h2::callThis<uint32_t>(0x00424310, engine(), child);
    if (a3 != 0u && a4 != 0u) h2::vcall<uint32_t>(P(child), 30, a3, a4);
    h2::callThis<uint32_t>(0x005AE590, L);
    uint32_t cur = rd<uint32_t>(P(child), 8);
    wr<uint32_t>(X, 0, cur);
    if (cur != 0u) {
        do {
            const uint32_t ref = h2::callThis<uint32_t>(0x00424300, engine(), rd<uint32_t>(X, 0));
            h2::callThis<uint32_t>(0x005ADEC0, L, ref);
            h2::vcall<uint32_t>(P(child), 21, A(X));
        } while (rd<uint32_t>(X, 0) != 0u);
    }
    h2::callThis<uint32_t>(0x005AE270, L, A(Y));
    uint32_t it = h2::callThis<uint32_t>(0x005AE2D0, L, A(Y));
    if (rd<uint32_t>(Y, 0) != 0u) {
        do {
            const uint32_t pobj = lookup(it);
            wr<uint32_t>(X, 0, pobj);
            if (pobj != 0u && (rd<uint32_t>(P(pobj), 0x3C) & 0x800000u) == 0u) {
                uint32_t c = rd<uint32_t>(P(pobj), 0x54);
                if (c != 0u) h2::vcall<uint32_t>(P(c), 82);
                if (lookup(it) != 0u) {
                    h2::callThis<uint32_t>(0x005BDB80, P(rd<uint32_t>(X, 0)), 1u, 0u, 0u, 0u);
                    if (lookup(it) != 0u) {
                        h2::callThis<uint32_t>(0x005BDB80, P(rd<uint32_t>(X, 0)), 2u, 0u, 0u, 0u);
                        if (lookup(it) != 0u) {
                            h2::callThis<uint32_t>(0x005BBFA0, P(rd<uint32_t>(X, 0)), 0x800000u, 0u);
                            c = rd<uint32_t>(P(rd<uint32_t>(X, 0)), 0x54);
                            if (c != 0u) h2::vcall<uint32_t>(P(c), 83);
                            lookup(it);
                        }
                    }
                }
            }
            it = h2::callThis<uint32_t>(0x005AE2D0, L, A(Y));
        } while (rd<uint32_t>(Y, 0) != 0u);
    }
    const uint32_t r = h2::callThis<uint32_t>(0x00424320, engine(), h0);
    h2::callThis<uint32_t>(0x005AE5C0, L);
    return (r != 0u) ? child : 0u;
}

} // namespace h2::impl
