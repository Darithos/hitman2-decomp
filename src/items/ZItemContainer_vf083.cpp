// ZItemContainer vtable slot 83 -- 0x00478E90 -- rebuild the container's item list: replace the list object (this->0x88) by a fresh one and re-register every
// element of the old list that is a geometry object; finish with this.vf62(0x10, 0).
//
//   uint32_t __thiscall ZItemContainer_vf083(ZItemContainer* this);        // plain RET; EAX = the result of this.vf62(0x10, 0), see below
//
// 0x004736E0(this);                                                         // __thiscall, no args
// old = this->0x88;  p = 0x004DFA10(0x1C) /* alloc, cdecl */;  fresh = p ? 0x005ADE50(p, 0x20, 0) /* __thiscall ctor, RET 8; EAX = p */ : 0;  this->0x88 = fresh;
// if (old) { old.vf18(&A);  eax = old.vf20(&A);                              // vtable +0x48 start, +0x50 next (returns the element in EAX, and A != 0 while there is one)
//     while (A != 0) {
//         g = 0x00424330([g_pSysInterface+0x98], eax);                       // GeomRefToPtr(element)
//         if (g) {
//             if (g.vf115(0x1007D3) & 0xFF) || (!(g.vf115(0x1007D1) & 0xFF) ? <build and destroy two temporary strings, then skip the re-registration> : true)) {
//                 if (the first test passed) g = g.vf170([[g_pSysInterface+0x98]+0xAD8]);
//                 this.vf191(0x00424310([g_pSysInterface+0x98], g));
//             }
//         }
//         eax = old.vf20(&A);
//     } }
// return this.vf62(0x10, 0);                                                // vtable +0xF8, 2 stack args; EAX = its result
// (the exact control flow is in the code below; 0x1007D3 tests the first way, 0x1007D1 the second; when both fail the strings
//  s1 = g.vf113(&buf1, 1); 0x005B3060(s1);  s2 = this.vf113(&buf2, 1); 0x005B3060(s2); 0x005B28D0(&buf2); 0x005B28D0(&buf1)  are built and destroyed and NOTHING is registered.)
// EAX at the ret: the result of the final vf62 call (full EAX). Callee-EAX: that callee is a virtual method of unknown classes, the original calls it with EAX = (fresh object when old == 0) or
// (the last vf20 result), and several other results (vf20, vf170, vf113) are used/pushed; every such call goes through a naked thunk that preloads EAX like the original (EAX = &A for vf20,
// the vtable pointer for g.vf170 / g.vf113, &buf2 for this.vf113); the lab mocks sometimes return their entry EAX unchanged.
// Limits: the original registers an SEH frame (FS:[0], handler 0x62DEC4 that destroys the two string temporaries on an exception inside a callee). The reimplementation does NOT register
// one: on the normal path the observable result is identical (FS:[0] is restored by the original before it returns); an exception thrown inside a callee would not run the unwinder.
// The frame (sub esp,0x110) is reproduced as one 0x110-byte local: A at its start, buf2 at +0x18, buf1 at +0x98 (up to 0x78 bytes of room for the string constructors).
// Globals: 0x006A8C64 (g_pSysInterface, pointer, re-read before every engine lookup).
// Verified in the function lab (tests/lab/ZItemContainer_vf083.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline uint32_t ZIC83_u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
// push arg ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- __thiscall virtual method with ONE stack argument that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZIC83_CallEax1(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*arg*/) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
// push a2 ; push a1 ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- TWO stack arguments (a1 is the first C argument)
__declspec(naked) uint32_t __stdcall ZIC83_CallEax2(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*a1*/, uint32_t /*a2*/) {
    __asm {
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        mov  edx, [esp + 12]
        mov  ecx, [esp + 16]
        mov  eax, [esp + 20]
        call edx
        ret  20
    }
}
inline uintptr_t ZIC83_slot(const void* obj, unsigned slot) {
    return static_cast<uintptr_t>(h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::rd<uint32_t>(obj, 0))), slot * 4));
}
} // namespace

uint32_t __fastcall ZItemContainer_vf083(void* self, void* /*edx*/) {
    uint8_t frame[0x110];                                            // the original's `sub esp,0x110`: A (4 bytes) at +0, buf2 at +0x18, buf1 at +0x98
    uint32_t* const A = reinterpret_cast<uint32_t*>(frame);
    uint8_t* const buf2 = frame + 0x18;
    uint8_t* const buf1 = frame + 0x98;
    h2::callThis<uint32_t>(0x004736E0, self);
    void* const old = h2::rdp(self, 0x88);
    void* const p = h2::callCdecl<void*>(0x004DFA10, 0x1Cu);
    uint32_t eax;
    if (p) eax = h2::callThis<uint32_t>(0x005ADE50, p, 0x20u, 0u);
    else eax = 0u;
    h2::wr<uint32_t>(self, 0x88, eax);
    if (old) {
        h2::vcall<uint32_t>(old, 18, static_cast<void*>(A));
        eax = ZIC83_CallEax1(ZIC83_slot(old, 20), ZIC83_u32(old), ZIC83_u32(A), ZIC83_u32(A));
        if (*reinterpret_cast<volatile uint32_t*>(A) != 0) {
            do {
                void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
                void* g = h2::callThis<void*>(0x00424330, engine, eax);
                if (g) {
                    bool toRegister = false;
                    if ((h2::vcall<uint32_t>(g, 115, 0x001007D3u) & 0xFFu) != 0) {
                        void* const engB = h2::rdp(h2::gp(0x006A8C64), 0x98);
                        const uint32_t v = h2::rd<uint32_t>(engB, 0xAD8);
                        const uint32_t r = ZIC83_CallEax1(ZIC83_slot(g, 170), ZIC83_u32(g), h2::rd<uint32_t>(g, 0), v);       // EAX = [esi] (vtable) at the call
                        g = reinterpret_cast<void*>(static_cast<uintptr_t>(r));
                        toRegister = true;
                    } else if ((h2::vcall<uint32_t>(g, 115, 0x001007D1u) & 0xFFu) != 0) {
                        toRegister = true;
                    } else {
                        const uint32_t s1 = ZIC83_CallEax2(ZIC83_slot(g, 113), ZIC83_u32(g), h2::rd<uint32_t>(g, 0), ZIC83_u32(buf1), 1u);
                        h2::callThis<uint32_t>(0x005B3060, reinterpret_cast<void*>(static_cast<uintptr_t>(s1)));
                        const uint32_t s2 = ZIC83_CallEax2(ZIC83_slot(self, 113), ZIC83_u32(self), ZIC83_u32(buf2), ZIC83_u32(buf2), 1u);   // EAX = &buf2 (lea eax,[esp+0x24])
                        h2::callThis<uint32_t>(0x005B3060, reinterpret_cast<void*>(static_cast<uintptr_t>(s2)));
                        h2::callThis<uint32_t>(0x005B28D0, buf2);
                        h2::callThis<uint32_t>(0x005B28D0, buf1);
                    }
                    if (toRegister) {
                        void* const engC = h2::rdp(h2::gp(0x006A8C64), 0x98);
                        const uint32_t ref = h2::callThis<uint32_t>(0x00424310, engC, g);
                        h2::vcall<uint32_t>(self, 191, ref);
                    }
                }
                eax = ZIC83_CallEax1(ZIC83_slot(old, 20), ZIC83_u32(old), ZIC83_u32(A), ZIC83_u32(A));
            } while (*reinterpret_cast<volatile uint32_t*>(A) != 0);
        }
    }
    return ZIC83_CallEax2(ZIC83_slot(self, 62), ZIC83_u32(self), eax, 0x10u, 0u);
}

} // namespace h2::impl
