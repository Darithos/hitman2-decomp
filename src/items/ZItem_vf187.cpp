// ZItem vtable slot 187 -- 0x004745D0 -- (x87) look up the object handle of `p` in the game's memory system and forward (handle, a2 * K, 0) to the sub-object at this+0x78 (vtable slot 32).
//
//   uint32_t __thiscall ZItem_vf187(ZItem* this, void* p, int32_t a2);      // RET 8; EAX = the slot-32 call's result (see below)
//
//   this.vf183();                                        // vtable +0x2DC, no args, result ignored
//   if (p == 0) h = 0;
//   else {
//       sm = [0x006A8C58];                               // g_pSysMem (class ZSysMem, vtable 0x0063C158), a global POINTER used unchecked
//       if (sm.vf7(p) != 0) h = 0;                       // vtable +0x1C, 1 stack arg; only the whole EAX is tested
//       else {
//           sm = [0x006A8C58];                           // RE-READ
//           f = [sm+8];
//           if (f != 0 && [sm+0xC] <= p && p < [sm+0x10])   // unsigned compares
//               h = f(ecx = p);                          // `call eax` through the function pointer, no stack args, EAX at the call = f (see below)
//           else {
//               h = [p-4];
//               if (h == 0) { sm.vf41(p); h = [p-4]; }   // vtable +0xA4, 1 stack arg (RET 4), result ignored; the word before p is RE-READ
//           }
//       }
//   }
//   o = [this+0x78];
//   return o.vf32(h, (float)((double)a2 * (float)[0x0063B854]), 0);      // vtable +0x80, 3 stack args (RET 12 in the original's convention: the three pushes); EAX AT THE CALL = h
//
// X87: `fild dword ptr [a2]; fmul dword ptr [0x0063B854]; fstp dword ptr [esp]` -- done in the naked thunk below, in the live precision control (24-bit in the game's main thread), exactly like the original.
// EAX AT THE RET: the slot-32 call's result as is (`call [edx+0x80]` is the last instruction that writes it). Callee-EAX: the slot-32 targets of the classes that can be at this+0x78 (0x0043D160 thunk ->
// 0x005BC970, 0x0047F460, 0x00465400, 0x005ADF40) are not statically flagged as partial-EAX writers, but the call goes through the naked thunk ZItem_vf187_Final that loads ECX = obj, EDX = its vtable
// and EAX = h exactly like the original (`push eax` leaves EAX = h at the call), so a target that returns without writing EAX hands h back (the lab mock does that half of the time). The function pointer
// `call eax` is entered with EAX = f (it was `mov eax,[ecx+8]`) and ECX = p: ZItem_vf187_CallFp preloads EAX = f, and its result is the handle h. The ZSysMem slot 7 (0x0041A6C0) and slot 41
// (0x0041AC70) targets are statically not partial-EAX writers (tools/audit_callee_eax.py leaky False), their results are only tested / ignored.
// Unchecked by the lab: the real function pointer [sm+8] (set at runtime, its code is not in the image), the register use of the slot-32 targets (ECX/EAX/EDX loaded as above), the real sm.vf7 / vf41.
// Locals: none passed by address (the float is pushed by value). Global read: 0x006A8C58 (pointer, once or twice per call). Address-of: none; .rdata constant 0x0063B854 read in the thunk.
// Verified in the function lab (tests/lab/ZItem_vf187.cpp), also at FNLAB_PC=24/53/64. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov edx,fn ; mov ecx,ecxv ; mov eax,edx ; call edx   -- the global function pointer is entered with EAX = its own address, ECX = p (an original `call eax`)
__declspec(naked) uint32_t __stdcall ZItem_vf187_CallFp(uint32_t /*fn*/, uint32_t /*ecxv*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, edx
        call edx
        ret  8
    }
}
// ecx = obj ; edx = [obj] ; fild a2 ; push 0 ; fmul [K] ; push ecx (the slot of the float) ; fstp [esp] ; push eax=h ; call [edx+0x80]
__declspec(naked) uint32_t __stdcall ZItem_vf187_Final(void* /*obj*/, uint32_t /*h*/, int32_t /*a2*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        fild dword ptr [esp + 12]
        push 0
        fmul dword ptr ds:[0x0063B854]
        push ecx
        fstp dword ptr [esp]
        mov  eax, [esp + 16]
        push eax
        call dword ptr [edx + 0x80]
        ret  12
    }
}
inline const void* P(uint32_t a) { return reinterpret_cast<const void*>(static_cast<uintptr_t>(a)); }
} // namespace

uint32_t __fastcall ZItem_vf187(void* self, void* /*edx*/, uint32_t p, int32_t a2) {
    h2::vcall<uint32_t>(self, 183);
    uint32_t h;
    if (p == 0u) {
        h = 0u;
    } else {
        void* const sm = h2::gp(0x006A8C58);
        if (h2::vcall<uint32_t>(sm, 7, p) != 0u) {
            h = 0u;
        } else {
            void* const sm2 = h2::gp(0x006A8C58);
            const uint32_t f = h2::rd<uint32_t>(sm2, 8);
            if (f != 0u && h2::rd<uint32_t>(sm2, 0xC) <= p && p < h2::rd<uint32_t>(sm2, 0x10)) {
                h = ZItem_vf187_CallFp(f, p);
            } else {
                h = h2::rd<uint32_t>(P(p - 4u), 0);
                if (h == 0u) {
                    h2::vcall<uint32_t>(sm2, 41, p);
                    h = h2::rd<uint32_t>(P(p - 4u), 0);
                }
            }
        }
    }
    return ZItem_vf187_Final(h2::rdp(self, 0x78), h, a2);
}

} // namespace h2::impl
