// ZEngineDataBase::CalcAllMinMax -- 0x0041CEF0 -- walk every geometry reference of a REFTAB, collect the not-yet-processed geometry objects into a list, then run the per-object
// update on all of them.
//
//   uint32_t __thiscall ZEngineDataBase_CalcAllMinMax(ZEngineDataBase* this, REFTAB* reftab);   // RET 4; `this` is not used; EAX = the result of the list destructor 0x005ADE90, see below
//
//   frame (the original: `sub esp,0x30`):  +0x00 iterator L (12 bytes: written by vf18/vf20/0x005AE2A0)   +0x0C list X (0x24 bytes: constructed by 0x005AEA90)
//   callThis(0x005AEA90, &X, 0x20, 0);                            // list ctor (this, 0x20, 0)             RET 8
//   if (reftab) {
//       reftab->vf18(&L);                                         // +0x48, one stack arg, result dead
//       ref = reftab->vf20(&L);                                   // +0x50, one stack arg; EAX at the call = &L (see CALLEE-EAX)
//       if (L.first) do {                                         // L.first = dword at +0
//           base = callThis(0x00424320, [[0x006A8C64]+0x98], ref);          // GeomRefToBasePtr, RET 4, writes EAX on every path
//           if (base) {
//               link = base->+0x54;  flags = link ? *(uint32*)(link->+0x0C + 0x23) : 0x200002;           // unaligned dword
//               if (!(flags & 0x100000)) { callThis(0x005BBB50, base, 0); base = base->+0x50; }          // RET 4, result dead
//               while (base) {                                    // siblings through +0x50
//                   o = base->+0x54;
//                   if (o->vf163() & 0x4000) break;               // +0x28C, test ah,0x40; EAX at the call = [o] (the vtable pointer)
//                   o->vf162(0x4000, 0);                          // +0x288, two stack args (RET 8), result dead
//                   n = o->vf145();                               // +0x244; EAX at the call = [o]
//                   callThis(0x005AED90, &X, o, n);               // list add (this, obj, n)               RET 8, result dead
//                   base = base->+0x50;
//               }
//           }
//           ref = reftab->vf20(&L);                               // EAX at the call = &L
//       } while (L.first);
//   }
//   callThis(0x005AEB20, &X);                                     // list finalize, result dead
//   callThis(0x005AE2A0, &X, &L);                                 // first iterator                       RET 4 (writes EAX = &L), result dead
//   o = callThis(0x005AE350, &X, &L);                             // next(&L)                             RET 4 (writes EAX on every path)
//   if (L.first) do {
//       o->vf0();                                                 // +0x00, no args, result dead
//       o->vf162(0, 0x4000);                                      // +0x288, two stack args (note the swapped order vs. the first loop), result dead
//       o = callThis(0x005AE350, &X, &L);
//   } while (L.first);
//   return callThis(0x005ADE90, &X);                              // list destructor, RET 0; the original's EAX at the call is 0 (see below)
//
// EAX AT THE RET: the result of the last call, 0x005ADE90. That function writes EAX only inside its (non-empty list) loop (the result of vf25 / the node pointer); for an empty list it returns
// the CALLER's EAX unchanged. In the original EAX is 0 at that call on EVERY path (the only ways to 0x0041D04F are `mov eax,[L]; test eax,eax; jz/jnz`-exits with eax == 0), so the call goes
// through a naked thunk that preloads EAX = 0 (CallThisEax0).
// CALLEE-EAX (the results the original USES):
//   * vf20 (receiver `reftab`, class unknown -> any class): result = the next reference, passed on to 0x00424320. EAX at the call is &L (`lea eax,[esp+8]` / `[esp+0xC]`, the same slot), a callee
//     may return without writing EAX -> naked thunk CallThisEax1 preloads EAX = &L (both call sites).
//   * vf163 (receiver = a geometry object, any class): only `test ah,0x40` of the result is used. EAX at the call = [o] (the vtable pointer) -> thunk CallThisEax0 preloads it.
//   * vf145 (same receiver): result passed to 0x005AED90. EAX at the call = [o] (the vtable pointer) -> thunk CallThisEax0.
//   * 0x00424320 (jmp 0x00428400) writes EAX on all paths; 0x005AE350 writes EAX first thing (mov eax,[ecx]); 0x005AE2A0 writes EAX = its argument. Their results are used (base, o) but come
//     out of callees that always set EAX.
//   * dead results: vf18, vf162, vf0, 0x005BBB50, 0x005AED90, 0x005AEB20, 0x005AEA90, 0x005AE2A0.
// R2: the frame is 0x30 bytes: L (12 bytes, the callees write all of it) + X (0x24 bytes). Global: 0x006A8C64 (g_pSysInterface, pointer, re-read every outer pass, used unchecked: +0x98).
// The MSVC 6 exception frame (push -1 / handler / fs:[0]) is not reproduced (not observable). Verified in the function lab (tests/lab/ZEngineDataBase_CalcAllMinMax.cpp).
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
inline void* P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
inline uintptr_t slotFn(uint32_t vt, uint32_t off) { return static_cast<uintptr_t>(rd<uint32_t>(P(vt), off)); }
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- __thiscall callee without stack arguments that may return without writing EAX
__declspec(naked) uint32_t __stdcall CalcAllMinMax_CallThisEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
// push arg ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- the same with ONE stack argument
__declspec(naked) uint32_t __stdcall CalcAllMinMax_CallThisEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t arg) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
} // namespace

uint32_t __fastcall ZEngineDataBase_CalcAllMinMax(void* /*self*/, void* /*edx*/, void* reftab) {
    uint8_t frame[0x30];                                    // the original's `sub esp,0x30`: [0,0xC) the iterator L, [0xC,0x30) the list X
    uint8_t* const L = frame;
    uint8_t* const X = frame + 0xC;
    const uint32_t lAddr = A(L);
    h2::callThis<uint32_t>(0x005AEA90, X, 0x20u, 0u);
    if (reftab != nullptr) {
        const uint32_t vt0 = rd<uint32_t>(reftab, 0);
        reinterpret_cast<uint32_t(__thiscall*)(const void*, uint32_t)>(slotFn(vt0, 0x48))(reftab, lAddr);
        const uint32_t vt1 = rd<uint32_t>(reftab, 0);
        uint32_t ref = CalcAllMinMax_CallThisEax1(slotFn(vt1, 0x50), A(reftab), lAddr, lAddr);
        if (rd<uint32_t>(L, 0) != 0u) {
            for (;;) {
                const void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
                uint32_t base = h2::callThis<uint32_t>(0x00424320, eng, ref);
                if (base != 0u) {
                    uint32_t flags;
                    const uint32_t link = rd<uint32_t>(P(base), 0x54);
                    if (link != 0u) {
                        const uint32_t blk = rd<uint32_t>(P(link), 0xC);
                        flags = rd<uint32_t>(P(blk), 0x23);
                    } else {
                        flags = 0x200002u;
                    }
                    if ((flags & 0x100000u) == 0u) {
                        h2::callThis<uint32_t>(0x005BBB50, P(base), 0u);
                        base = rd<uint32_t>(P(base), 0x50);
                    }
                    while (base != 0u) {
                        const uint32_t o = rd<uint32_t>(P(base), 0x54);
                        const uint32_t vtA = rd<uint32_t>(P(o), 0);
                        const uint32_t r163 = CalcAllMinMax_CallThisEax0(slotFn(vtA, 0x28C), o, vtA);
                        if ((r163 & 0x4000u) != 0u) break;
                        const uint32_t vtB = rd<uint32_t>(P(o), 0);
                        reinterpret_cast<uint32_t(__thiscall*)(const void*, uint32_t, uint32_t)>(slotFn(vtB, 0x288))(P(o), 0x4000u, 0u);
                        const uint32_t vtC = rd<uint32_t>(P(o), 0);
                        const uint32_t r145 = CalcAllMinMax_CallThisEax0(slotFn(vtC, 0x244), o, vtC);
                        h2::callThis<uint32_t>(0x005AED90, X, o, r145);
                        base = rd<uint32_t>(P(base), 0x50);
                    }
                }
                const uint32_t vt2 = rd<uint32_t>(reftab, 0);
                ref = CalcAllMinMax_CallThisEax1(slotFn(vt2, 0x50), A(reftab), lAddr, lAddr);
                if (rd<uint32_t>(L, 0) == 0u) break;
            }
        }
    }
    h2::callThis<uint32_t>(0x005AEB20, X);
    h2::callThis<uint32_t>(0x005AE2A0, X, lAddr);
    uint32_t o = h2::callThis<uint32_t>(0x005AE350, X, lAddr);
    if (rd<uint32_t>(L, 0) != 0u) {
        do {
            const uint32_t vt3 = rd<uint32_t>(P(o), 0);
            reinterpret_cast<uint32_t(__thiscall*)(const void*)>(slotFn(vt3, 0x0))(P(o));
            const uint32_t vt4 = rd<uint32_t>(P(o), 0);
            reinterpret_cast<uint32_t(__thiscall*)(const void*, uint32_t, uint32_t)>(slotFn(vt4, 0x288))(P(o), 0u, 0x4000u);
            o = h2::callThis<uint32_t>(0x005AE350, X, lAddr);
        } while (rd<uint32_t>(L, 0) != 0u);
    }
    return CalcAllMinMax_CallThisEax0(h2::resolveCall(0x005ADE90), A(X), 0u);
}

} // namespace h2::impl
