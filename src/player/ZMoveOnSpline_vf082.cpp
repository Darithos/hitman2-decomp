// ZMoveOnSpline vtable slot 82 -- 0x00592600 -- (re)initialise the spline mover: reset via slot 67, look up two stored names in the system object, then walk the child list at this->0x50
// and bind the children called "...": three name tests (0x005B2020) each with its own action, finally call slot 16.
//
//   uint32_t __thiscall ZMoveOnSpline_vf082(ZMoveOnSpline* this);     // plain RET; EAX = the EAX of this.vf16(1)
//
// this.vf67(1, 0, 0, 0);                                      // slot 0x10C/4, FOUR stack args (RET 16): pushed 0,0,0,1 -> first argument 1
// 0x00425D50(this);                                           // `jmp 0x00404C80` (a bare ret: leaves EAX alone, result unused); ECX = this
// this.vf171([this+0xD2], 0);                                 // slot 0x2AC/4, TWO stack args (RET 8)
// s = [[g_pSysInterface]+0x189C];                             // g_pSysInterface 0x006A8C64 (global POINTER); s is tested for null
// if (s) {
//     [this+0x177] = s.vf24([this+0xEA], 0x006962E8);         // slot 0x60/4, TWO stack args (RET 8); the result is STORED: EAX AT THE CALL = the first argument (see below)
//     s = [[g]+0x189C];                                       // g_pSysInterface and the field are RE-READ (not tested again), and [this+0xEA] is re-read
//     [this+0x17F] = s.vf24([this+0xEA], 0x00696420);
// }
// for (n = [this+0x50]; n != 0; n = [n+0x60]) {               // do { } while: the head is tested once before the loop
//     if (0x005B2020(0x005BDED0(n) /*ECX = name*/, 0x00696418 /*EDX*/) == 0)            // __fastcall-style register call, plain RET, 0 = match
//         if ((uint8_t)[n+0x54].vf115(0x200002) != 0)                                    // slot 0x1CC/4, one stack arg, only AL is tested
//             [this+0xDE] = 0x00424300([[g]+0x98] /*ECX*/, n);                           // GeomPtrToRef-like thunk, one stack arg
//     if (0x005B2020(0x005BDED0(n), 0x0069640C) == 0) {
//         0x005BDED0(n);  0x005BC210(n, 1);                                              // RET 4, one arg; the name call's result is ignored
//         o = [this+0xE2];  vt = [o];  e = 0x00424300([[g]+0x98], n);                    // the vtable pointer is read BEFORE the call, `this` (ECX) is re-read AFTER it
//         [this+0xE2]->(vt+4)(e);                                                        // slot 1 of the OLD vtable pointer, one stack arg (RET 4), result ignored
//     }
//     if (0x005B2020(0x005BDED0(n), 0x006963FC) == 0) {
//         0x005BDED0(n);  0x005BC210(n, 1);
//         o = [this+0xE6];  vt = [o];  e = 0x00424300([[g]+0x98], n);
//         r = o.vf1(e) [through vt+4];                                                   // EAX AT THE CALL = e (the result of 0x00424300 pushed as the argument; nothing writes EAX since)
//         [r+4] = 0;                                                                     // `mov [eax+4],0`: the call's RESULT is dereferenced
//     }
// }
// return this.vf16(1);                                       // slot 0x40/4, ONE stack arg (RET 4); the EAX of the original's last call
//
// EAX AT THE RET: the result of slot 16 with argument 1. The ZMoveOnSpline vtable's slot 16 is 0x0043BA90 (RET 4) which starts `mov al,[esp+4]; test al,al` and, for a non-zero argument, continues
// with `mov eax,[esi+0x10]` / the result of slot 17: EAX never depends on the entry value with argument 1, so a plain vcall is exact (audit_callee_eax flags 0x0043BA90 as leaky only because of
// its argument-0 path). Only ZMoveOnSpline's own vtable holds 0x00592600 in slot 82 (ZVehicle / ZCar override it), so the receiver's slot 16 is always that method.
// CALLEE-EAX of the stored / dereferenced results: s.vf24 (class of [[g]+0x189C], unknown) results are STORED into this+0x177 / +0x17F: EAX at each call = the argument [this+0xEA], so a callee that
// returns without writing EAX would store that argument; and slot 1 of the object at this+0xE6 has its RESULT dereferenced (`mov [eax+4],0`) with EAX = e at the call: both go through naked
// helpers that load ECX, EAX and the stack arguments like the original. All other call results are overwritten or only compared (0x005B2020: `test eax,eax`, full EAX).
// No stack buffers (the original uses no locals).
//
// NOT CHECKED BY THE LAB (assumptions): (1) 0x005B2020's EDX argument is the ADDRESS of a .data string (0x00696418 / 0x0069640C / 0x006963FC / 0x006962E8 / 0x00696420 are passed with gaddr, the
// lab only compares the pointer value); (2) the child list nodes are valid (n+0x54 is an object with slot 115; its result's AL only); (3) the object at this+0xE2 / +0xE6 / [[g]+0x189C] have
// slot 1 / 1 / 24 methods that pop exactly the argument counts derived from the original's pushes (RET 4 / RET 4 / RET 8), and the node-name functions 0x005BDED0 / 0x005B2020 do not write memory
// the lab cannot see (they are mocked); (4) the three name-compare strings are never written by the game while this runs.
// Verified in the function lab (tests/lab/ZMoveOnSpline_vf082.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
inline uint32_t u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
// mov ecx, ecxv ; mov eax, eaxIn ; push a1 ; call fn           -- an original __thiscall method with ONE stack argument (RET 4) that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZMoveOnSpline_vf082_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        push dword ptr [esp + 16]       // a1
        mov  ecx, [esp + 12]            // ecxv   (the push moved ESP by 4)
        mov  eax, [esp + 16]            // eaxIn
        call dword ptr [esp + 8]        // fn
        ret  16
    }
}
// the same with TWO stack arguments (RET 8)
__declspec(naked) uint32_t __stdcall ZMoveOnSpline_vf082_CallEax2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    __asm {
        push dword ptr [esp + 20]       // a2
        push dword ptr [esp + 20]       // a1
        mov  ecx, [esp + 16]            // ecxv   (two pushes: ESP moved by 8)
        mov  eax, [esp + 20]            // eaxIn
        call dword ptr [esp + 12]       // fn
        ret  20
    }
}
// 0x005B2020: __fastcall-style (ECX = candidate name, EDX = pattern), plain RET, 0 = match
inline uint32_t Match(const void* name, uint32_t pattern) {
    return reinterpret_cast<uint32_t(__fastcall*)(const void*, uint32_t)>(h2::resolveCall(0x005B2020))(name, pattern);
}
} // namespace

uint32_t __fastcall ZMoveOnSpline_vf082(void* self, void* /*edx*/) {
    h2::vcall<uint32_t>(self, 67, 1u, 0u, 0u, 0u);
    h2::callThis<uint32_t>(0x00425D50, self);
    h2::vcall<uint32_t>(self, 171, rd<uint32_t>(self, 0xD2), 0u);
    void* s = h2::rdp(h2::gp(0x006A8C64), 0x189C);
    if (s != nullptr) {
        uint32_t a = rd<uint32_t>(self, 0xEA);
        uint32_t r = ZMoveOnSpline_vf082_CallEax2(rd<uint32_t>(rdp(s, 0), 0x60), u32(s), a, a, u32(h2::gaddr(0x006962E8)));
        wr<uint32_t>(self, 0x177, r);
        s = h2::rdp(h2::gp(0x006A8C64), 0x189C);
        a = rd<uint32_t>(self, 0xEA);
        r = ZMoveOnSpline_vf082_CallEax2(rd<uint32_t>(rdp(s, 0), 0x60), u32(s), a, a, u32(h2::gaddr(0x00696420)));
        wr<uint32_t>(self, 0x17F, r);
    }
    void* n = rdp(self, 0x50);
    if (n != nullptr) {
        do {
            const void* name = h2::callThis<const void*>(0x005BDED0, n);
            if (Match(name, u32(h2::gaddr(0x00696418))) == 0u) {
                void* const o = rdp(n, 0x54);
                const uint32_t al = h2::vcall<uint32_t>(o, 115, 0x200002u);
                if ((al & 0xFFu) != 0u) {
                    const void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
                    wr<uint32_t>(self, 0xDE, h2::callThis<uint32_t>(0x00424300, eng, u32(n)));
                }
            }
            name = h2::callThis<const void*>(0x005BDED0, n);
            if (Match(name, u32(h2::gaddr(0x0069640C))) == 0u) {
                h2::callThis<const void*>(0x005BDED0, n);
                h2::callThis<uint32_t>(0x005BC210, n, 1u);
                void* const o = rdp(self, 0xE2);
                void* const gs = h2::gp(0x006A8C64);
                const uint32_t vt = rd<uint32_t>(o, 0);
                const void* const eng = h2::rdp(gs, 0x98);
                const uint32_t e = h2::callThis<uint32_t>(0x00424300, eng, u32(n));
                void* const o2 = rdp(self, 0xE2);
                reinterpret_cast<uint32_t(__thiscall*)(void*, uint32_t)>(static_cast<uintptr_t>(rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 4)))(o2, e);
            }
            name = h2::callThis<const void*>(0x005BDED0, n);
            if (Match(name, u32(h2::gaddr(0x006963FC))) == 0u) {
                h2::callThis<const void*>(0x005BDED0, n);
                h2::callThis<uint32_t>(0x005BC210, n, 1u);
                void* const gs = h2::gp(0x006A8C64);
                void* const o = rdp(self, 0xE6);
                const void* const eng = h2::rdp(gs, 0x98);
                const uint32_t vt = rd<uint32_t>(o, 0);
                const uint32_t e = h2::callThis<uint32_t>(0x00424300, eng, u32(n));
                const uint32_t r = ZMoveOnSpline_vf082_CallEax1(rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 4), u32(o), e, e);
                wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(r)), 4, 0u);
            }
            n = rdp(n, 0x60);
        } while (n != nullptr);
    }
    return h2::vcall<uint32_t>(self, 16, 1u);
}

} // namespace h2::impl
