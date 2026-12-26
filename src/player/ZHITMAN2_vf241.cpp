// ZHITMAN2 vtable slot 241 -- 0x00517480 -- message handler: build the outgoing "hit/pickup" message object for the messages 0xC, 0xD, 0x10000009 and 0x1000000A (an object of 0x31 or 0x61
// bytes from the game allocator, constructed by 0x00525440 / 0x005243C0), forward every other message to the base handler 0x00480A70.
//
//   uint32_t __thiscall ZHITMAN2_vf241(ZHITMAN2* this, uint32_t msg);        // RET 4; EAX = the constructed object / the base handler's result / 0
//
// !! This is a MESSAGE HANDLER (three earlier ones passed the lab and then crashed the live game): read the assumptions at the end. !!
//
//   o = this.vf308();  v = o ? o.vf177() : 0;                        // +0x4D0 (0 args), then +0x2C4 on the returned object (unknown class: EAX AT THE CALL = o, preload thunk); v is a stack local
//   dispatch (unsigned compares exactly as the original):
//     msg > 0x10000009:  msg == 0x1000000A -> [D]            else -> base
//     msg == 0x10000009: -> [9]
//     msg == 0xC: -> [C];  msg == 0xD: -> [D];  anything else -> base
//   base:  return 0x00480A70(this, msg);                             // __thiscall, RET 4
//   [C]:   al = 0x0041CBC0([[0x006A8C64]+0x98]) & 0xFF;              // byte [ecx+0xBAA]; only AL is defined (callee leaves EAX bits 8..31)
//          if (al) { o = alloc(0x61); if (!o) return 0; edi = 0; goto Cctor; }
//          a = this.vf311();  b = this.vf310();                      // +0x4DC, +0x4D8 (0 args)
//          if (!a || !b) return base;                                // `test edi,edi` / `test eax,eax`, both jump to the base-handler call
//          edi = this.vf206(0x0068F5A4);                             // +0x338, ONE stack arg (the address of a global string)
//          o = alloc(0x61); if (!o) return 0;
//     Cctor: return 0x00525440(o, 0xC, this, this.vf307(), edi);      // ctor: 4 stack args (RET 16); the 4th argument (edi) is PRE-PUSHED before the vf307 call in the original (vf307 is `lea eax,[ecx+0x30C]; ret`
//                                                                     //        with NO stack args, so the pushed edi stays on the stack for the ctor): the C++ call order (vf307 first, then the ctor) is the same
//   [9]:   o = alloc(0x31); if (!o) return 0;
//          return 0x005243C0(o, 0x10000008, 0, this, 0, [this+0xED0], [this+0xDB8], [this+0xEEC]);   // 7 stack args (RET 0x1C); the three fields are read AFTER the allocation
//   [D]:   al = 0x0041CBC0(...) & 0xFF;
//          if (al) { o = alloc(0x61); if (!o) return 0; return 0x00525440(o, 0xD, this, this.vf306() /*+0x4C8: lea eax,[ecx+0x374]*/, 0); }
//          ebp = this.vf311();  esi = this.vf310();
//          if (ebp == 0) -> [L74E]                                   // EBP == 0 there is `mov eax,[ebp]`: a null dereference in the original (and here)
//          eaxc = esi;                                               // EAX when the code reaches [L69D] through `esi == 0`
//          if (esi) { p = esi.vf203();  r = p.vf196();               // +0x32C (0 args), +0x310 (0 args); unknown classes: EAX AT THE CALLS = esi / p (preload thunks)
//                     if (r == 0) goto [L7E];
//                     p = esi.vf203() /*EAX = [esi]*/;  r = p.vf196();  if (r == 1) goto [L7E];  eaxc = r; }
//          [L69D]: p = ebp.vf203() /*EAX = eaxc*/;  s = [p + 4];  if (!s) s = 0x00684A94;
//                  if (22 bytes at s == 22 bytes at 0x0068CAFC)       // REPE CMPSB, forward, stops at the first difference
//                       { o = alloc(0x61); if (!o) return 0; return 0x00525440(o, 0x1000000A, this, this.vf306(), 0); }
//                  if (v == 0) goto [L74E];
//                  o = alloc(0x61); if (!o) return 0;  w = [this+0xE44] (read before vf306);  return 0x00525440(o, 0x1000000A, this, this.vf306(), w);
//          [L7E]:  o = alloc(0x61); if (!o) return 0; return 0x00525440(o, 0x1000000A, this, this.vf306(), 0);
//          [L74E]: p = ebp.vf177() /*EAX = [ebp]*/;  c = [p + 4]; if (!c) c = 0x00684A94;  x = 0x00525890(c);        // ECX = c, plain RET
//                  edi = this.vf206(x);  o = alloc(0x61); if (!o) return 0;  return 0x00525440(o, 0x1000000A, this, this.vf306(), edi);
//
// EAX AT THE RET: the full EAX of the constructor 0x00525440 / 0x005243C0 (`mov eax,esi`, the object), of the base handler 0x00480A70 (all its paths write EAX: audit not leaky), or 0 (`xor eax,eax`).
// No leaky callee result reaches EAX. Virtual calls on loaded objects (unknown classes: vf177/vf196/vf203, where tools/audit_callee_eax finds leaky targets) use preload thunks that reproduce the
// original's EAX at each call (see above); calls on `this` (ZHITMAN2 hierarchy: slots 206/306/307/308/310/311 each have ONE non-leaky target) are plain.
// R2: the only stack local is the dword v ([esp+0x10]); nothing on this function's frame is passed to game code.
// The MSVC exception frame (state variable, the allocation pointer stored into the argument slot) is not reproduced (not observable).
// NOT CHECKED BY THE LAB (assumptions - the crash-prone part): all constructors, the base handler, the allocator and every virtual slot are MOCKED; the real constructors (0x00525440 SEH-framed,
// 0x005243C0) and 0x00480A70 (a 1.3 KB SEH-framed switch) are not run; the pre-pushed 4th constructor argument relies on 0x45B770/0x45B780 (vf306/vf307) being `lea eax,[ecx+x]; ret` (plain RET) exactly as
// in this build - a derived class overriding those slots with a RET n would break the original too; the data at 0x684A94 / 0x68CAFC / 0x68F5A4 is read/passed as in the original (REPE CMPSB reads
// 22 bytes at each); a null result of vf311 on the 0xD paths and a null `[p+4]`-object are null dereferences in the original and are not driven; the EXCEPTION state of the original's frame is not rebuilt.
// Globals read: 0x006A8C64 (pointer, twice: one per path that calls 0x41CBC0). Verified in the function lab (tests/lab/ZHITMAN2_vf241.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline uint32_t A32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline uint8_t* P(uint32_t a) { return reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(a)); }

// edx = [obj] ; eax = eaxIn ; call [edx + off]        (zero-argument virtual call on an object of unknown class, EAX preloaded like the original's)
__declspec(naked) uint32_t __stdcall ZHITMAN2_vf241_V0(uint32_t obj, uint32_t off, uint32_t eaxIn) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        add  edx, [esp + 8]
        mov  eax, [esp + 12]
        call dword ptr [edx]
        ret  12
    }
}
inline uint32_t vt0(uint32_t obj) { return h2::rd<uint32_t>(P(obj), 0); }
inline uint32_t alloc(uint32_t size) { return h2::callCdecl<uint32_t>(0x004DFA10, size); }
inline uint32_t engineAl() {
    return h2::callThis<uint32_t>(0x0041CBC0, h2::rdp(h2::gp(0x006A8C64), 0x98)) & 0xFFu;
}
// REPE CMPSB with ECX = 0x16: true when all 22 bytes of [a] and [b] are equal (stops at the first difference)
inline bool equal22(uint32_t a, uint32_t b) {
    volatile const uint8_t* pa = P(a);
    volatile const uint8_t* pb = P(b);
    for (int i = 0; i < 0x16; ++i) if (pa[i] != pb[i]) return false;
    return true;
}
} // namespace

uint32_t __fastcall ZHITMAN2_vf241(void* self, void* /*edx*/, uint32_t msg) {
    const uint32_t me = A32(self);
    uint32_t v = 0;                                                            // [esp+0x10]
    {
        const uint32_t o = ZHITMAN2_vf241_V0(me, 0x4D0, vt0(me));
        if (o != 0) v = ZHITMAN2_vf241_V0(o, 0x2C4, o);
    }
    auto base = [&]() { return h2::callThis<uint32_t>(0x00480A70, self, msg); };
    auto ctor = [&](uint32_t o, uint32_t code, uint32_t third, uint32_t fourth) { return h2::callThis<uint32_t>(0x00525440, P(o), code, me, third, fourth); };

    enum { M_BASE, M_C, M_9, M_D } kind;
    if (msg > 0x10000009u) kind = (msg == 0x1000000Au) ? M_D : M_BASE;
    else if (msg == 0x10000009u) kind = M_9;
    else if (msg == 0xCu) kind = M_C;
    else if (msg == 0xDu) kind = M_D;
    else kind = M_BASE;

    if (kind == M_BASE) return base();

    if (kind == M_9) {
        const uint32_t o = alloc(0x31);
        if (o == 0) return 0u;
        return h2::callThis<uint32_t>(0x005243C0, P(o), 0x10000008u, 0u, me, 0u, h2::rd<uint32_t>(self, 0xED0), h2::rd<uint32_t>(self, 0xDB8), h2::rd<uint32_t>(self, 0xEEC));
    }

    if (kind == M_C) {
        uint32_t edi = 0;
        uint32_t o;
        if (engineAl() != 0) {
            o = alloc(0x61);
            if (o == 0) return 0u;
        } else {
            const uint32_t a = h2::vcall<uint32_t>(self, 311);
            const uint32_t b = h2::vcall<uint32_t>(self, 310);
            if (a == 0 || b == 0) return base();
            edi = h2::vcall<uint32_t>(self, 206, A32(h2::gaddr(0x0068F5A4)));
            o = alloc(0x61);
            if (o == 0) return 0u;
        }
        const uint32_t r307 = h2::vcall<uint32_t>(self, 307);
        return ctor(o, 0xCu, r307, edi);
    }

    // kind == M_D: the messages 0xD and 0x1000000A
    if (engineAl() != 0) {
        const uint32_t o = alloc(0x61);
        if (o == 0) return 0u;
        const uint32_t r306 = h2::vcall<uint32_t>(self, 306);
        return ctor(o, 0xDu, r306, 0u);
    }
    const uint32_t ebp = h2::vcall<uint32_t>(self, 311);
    const uint32_t esi = h2::vcall<uint32_t>(self, 310);
    enum { L_7E, L_69D, L_74E } dest;
    uint32_t eaxc = esi;
    if (ebp == 0) {
        dest = L_74E;                                                          // `mov eax,[ebp]` with EBP = 0: faults below, as in the original
    } else if (esi == 0) {
        dest = L_69D;
    } else {
        const uint32_t p1 = ZHITMAN2_vf241_V0(esi, 0x32C, esi);
        const uint32_t r1 = ZHITMAN2_vf241_V0(p1, 0x310, p1);
        if (r1 == 0) {
            dest = L_7E;
        } else {
            const uint32_t p2 = ZHITMAN2_vf241_V0(esi, 0x32C, vt0(esi));
            const uint32_t r2 = ZHITMAN2_vf241_V0(p2, 0x310, p2);
            if (r2 == 1) { dest = L_7E; }
            else { dest = L_69D; eaxc = r2; }
        }
    }
    if (dest == L_7E) {
        const uint32_t o = alloc(0x61);
        if (o == 0) return 0u;
        const uint32_t r306 = h2::vcall<uint32_t>(self, 306);
        return ctor(o, 0x1000000Au, r306, 0u);
    }
    if (dest == L_69D) {
        const uint32_t p = ZHITMAN2_vf241_V0(ebp, 0x32C, eaxc);
        uint32_t s = h2::rd<uint32_t>(P(p), 4);
        if (s == 0) s = 0x00684A94u;
        if (equal22(s, 0x0068CAFCu)) {
            const uint32_t o = alloc(0x61);
            if (o == 0) return 0u;
            const uint32_t r306 = h2::vcall<uint32_t>(self, 306);
            return ctor(o, 0x1000000Au, r306, 0u);
        }
        if (v != 0) {
            const uint32_t o = alloc(0x61);
            if (o == 0) return 0u;
            const uint32_t w = h2::rd<uint32_t>(self, 0xE44);
            const uint32_t r306 = h2::vcall<uint32_t>(self, 306);
            return ctor(o, 0x1000000Au, r306, w);
        }
        // v == 0: falls into [L74E]
    }
    // [L74E]
    const uint32_t res = ZHITMAN2_vf241_V0(ebp, 0x2C4, vt0(ebp));
    uint32_t c = h2::rd<uint32_t>(P(res), 4);
    if (c == 0) c = 0x00684A94u;
    const uint32_t x = h2::callThis<uint32_t>(0x00525890, P(c));
    const uint32_t edi = h2::vcall<uint32_t>(self, 206, x);
    const uint32_t o = alloc(0x61);
    if (o == 0) return 0u;
    const uint32_t r306 = h2::vcall<uint32_t>(self, 306);
    return ctor(o, 0x1000000Au, r306, edi);
}

} // namespace h2::impl
