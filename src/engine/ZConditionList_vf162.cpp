// ZConditionList vtable slot 162 -- 0x0046EB80 -- for every geometry reference in the list at this+0x18 whose object is closer than 2000 units to a3, refresh the item's cached distance
// and tell this.vf166 about it.
//
//   uint32_t __thiscall ZConditionList_vf162(ZConditionList* this, ZObj* a1, uint32_t a2, const float* a3);     // RET 0xC; EAX = entry EAX (empty), else 0 (see below)
//
//   child = this[0x18]; if (child == 0) return <the CALLER's EAX unchanged>;       // never writes EAX on that path -> `uint32_t entryEax` second parameter (hook stub copies EAX into EDX)
//   child.vf18(&A);                                                                 // iterator begin (slot 18, +0x48, RET 4); A = frame+0x14
//   item = this[0x18].vf21(&A);  if (!item) return 0;                               // iterator next (slot 21, +0x54, RET 4): EAX at the call = the vtable pointer (callee-EAX)
//   do {
//       obj = 0x00424330(g_pSysInterface->0x98 /*ECX*/, item[0]);  frame[0] = obj;  // GeomRefToPtr (RET 4), kept in a frame slot and re-read later
//       if (obj != 0) {
//           s = item + 4;  d = s[0x14];  s[0x10] = 0;                               // `item+0x18` / `item+0x14`
//           if (d != 0 && (int)(d + 0x1000) < (int)g_pSysInterface[0x38]) { if (&s[0x14] != &frame[4]) s[0x14] = 0x7FFFFC00; s[4] = 0; }
//           D = {0,0,0}  (frame+8, 12 bytes);  obj.vf34(&D);                        // slot 34 (+0x88), RET 4, writes the position
//           dist = 0x005C1E70(ECX = a3, EDX = &D);                                  // __fastcall-like, RET 0, float (squared distance) left in ST0
//           if (dist < 4000000.0f) {                                                // FCOM [0x00648190]; FNSTSW AX; TEST AH,5; JP skip (skip when unordered / > / ==)
//               if (&s[0x14] != &g_pSysInterface[0x38]) s[0x14] = g_pSysInterface[0x38];   // [0x006A8C64] re-read; the pointer compare is a pure alias test
//               *(float*)s = dist;                                                  // FSTP dword [esi]
//               a1.vf1(item);                                                       // slot 1 (+4), RET 4
//               this.vf166(a2, a3, frame[0], item + 4);                             // slot 166 (+0x298), RET 0x10, returns a float in ST0 that the original pops (FSTP ST0)
//           } else (pop ST0)
//       }
//       item = this[0x18].vf21(&A);  // `mov ecx,[ebp+0x18]; mov edx,[ecx]; lea eax,[esp+0x24]`: EAX at the call = &A (callee-EAX)
//   } while (item != 0);
//   return 0;                                                                       // EAX = the last (zero) result of vf21
//
// FRAME (R2): the original reserves `sub esp,0x20` = 0x20 bytes: [0] obj (written after 0x424330), [4] a dummy compared with the item's pointer (never equal: skipped here, only the
// store is kept), [8..0x14) the 12-byte vector D, [0x14..0x20) the iterator A (12 bytes: the callee may use all of it). The local `frame[0x20]` has the same layout, so the mocks'
// writes up to the end of the frame (slot 34 may write 0x18 bytes from D) land where they do in the original.
// x87: the call of 0x005C1E70, the compare (FCOM / FNSTSW AX / TEST AH,5 / JP) and the FSTP are done in naked `__asm` helpers (CompareDist / StoreFloat) that keep the 80-bit value
// in memory between them, so the live FPU state (status word, rounding of FSTP m32, NaN handling) is the original's; slot 166's float result is popped by its thunk like `FSTP ST0`.
// Callee-EAX: vf21 (0x005AE2F0 in ZWINOBJSPRITEHOLDER) writes all of EAX on every path (tools/audit_callee_eax.py), but the receiver comes from a loaded pointer, so both vf21 calls go through
// naked thunks that preload EAX like the original. 0x00424330 writes all of EAX on every path. Global read: 0x006A8C64 (pointer, up to 3 reads per item, like the original).
// UNCHECKED by the lab: the real classes of the sub-list (assumed ZWINOBJSPRITEHOLDER for the RET counts of vf18/vf21), of the geometry object (vf34 RET 4) and of a1 (vf1 RET 4);
// the stack-address compare `ebx == &frame[4]` (never true) is not reproduced; a `jp` taken after a non-NaN equal compare is covered by the lab.
// Verified in the function lab (tests/lab/ZConditionList_vf162.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline void* P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }

// ecx = child ; eax = eaxIn ; edx = [ecx] ; push it ; call [edx+0x54] ; ret 8        (vf21 iterator next, RET 4; EAX preloaded like the original)
__declspec(naked) uint32_t __stdcall ZConditionList_vf162_Next(void* /*child*/, uint32_t /*eaxIn*/, void* /*it*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push dword ptr [esp + 12]
        call dword ptr [edx + 0x54]
        ret  12
    }
}

// ST0 = fn(ECX = a3, EDX = d) ; fcom [0x648190] ; fnstsw ax ; test ah,5 ; jp skip ; (keep the 80-bit value at tmp, return 1) / (fstp st(0), return 0)
__declspec(naked) uint32_t __stdcall ZConditionList_vf162_CompareDist(uintptr_t /*fn*/, uint32_t /*a3*/, void* /*d*/, void* /*tmp*/) {
    __asm {
        mov  ecx, [esp + 8]
        mov  edx, [esp + 12]
        call dword ptr [esp + 4]
        fcom dword ptr ds:[0x00648190]
        fnstsw ax
        test ah, 5
        jp   skip
        mov  ecx, [esp + 16]
        fstp tbyte ptr [ecx]
        mov  eax, 1
        ret  16
    skip:
        fstp st(0)
        xor  eax, eax
        ret  16
    }
}

// fld tbyte [tmp] ; fstp dword [dst]       (the FSTP float [esi] of the original, from the saved 80-bit value)
__declspec(naked) void __stdcall ZConditionList_vf162_StoreFloat(const void* /*tmp*/, void* /*dst*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [esp + 8]
        fld  tbyte ptr [ecx]
        fstp dword ptr [edx]
        ret  8
    }
}

// eax = [ecx] ; push item4 ; push obj ; push a3 ; push a2 ; call [eax+0x298] ; fstp st(0) ; ret 16        (this.vf166, RET 0x10, float result popped)
__declspec(naked) void __fastcall ZConditionList_vf162_Call166(void* /*self*/, void* /*edx*/, uint32_t /*a2*/, uint32_t /*a3*/, uint32_t /*obj*/, uint32_t /*item4*/) {
    __asm {
        mov  eax, [ecx]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        call dword ptr [eax + 0x298]
        fstp st(0)
        ret  16
    }
}
} // namespace

uint32_t __fastcall ZConditionList_vf162(void* self, uint32_t entryEax, void* a1, uint32_t a2, const void* a3) {
    void* child = h2::rdp(self, 0x18);
    if (child == nullptr) return entryEax;
    uint8_t frame[0x20];
    uint8_t* const A_ = frame + 0x14;
    uint8_t* const D = frame + 8;
    uint8_t tmp[16];
    h2::vcall<uint32_t>(child, 18, A(A_));
    child = h2::rdp(self, 0x18);
    uint32_t item = ZConditionList_vf162_Next(child, h2::rd<uint32_t>(child, 0), A_);
    if (item == 0) return 0u;
    for (;;) {
        const uint32_t obj = h2::callThis<uint32_t>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), h2::rd<uint32_t>(P(item), 0));
        h2::wr<uint32_t>(frame, 0, obj);
        if (obj != 0) {
            void* const s = static_cast<uint8_t*>(P(item)) + 4;                  // esi
            const uint32_t d = h2::rd<uint32_t>(s, 0x14);
            h2::wr<uint32_t>(s, 0x10, 0u);
            if (d != 0) {
                const void* const sys = h2::gp(0x006A8C64);
                if (static_cast<int32_t>(d + 0x1000u) < static_cast<int32_t>(h2::rd<uint32_t>(sys, 0x38))) {
                    h2::wr<uint32_t>(s, 0x14, 0x7FFFFC00u);
                    h2::wr<uint32_t>(s, 4, 0u);
                }
            }
            h2::wr<uint32_t>(D, 0, 0u);
            h2::wr<uint32_t>(D, 4, 0u);
            h2::wr<uint32_t>(D, 8, 0u);
            h2::vcall<uint32_t>(P(obj), 34, A(D));
            if (ZConditionList_vf162_CompareDist(h2::resolveCall(0x005C1E70), A(a3), D, tmp) != 0) {
                const void* const sys = h2::gp(0x006A8C64);
                const uint32_t v = h2::rd<uint32_t>(sys, 0x38);
                if (static_cast<uint8_t*>(s) + 0x14 != static_cast<const uint8_t*>(sys) + 0x38) h2::wr<uint32_t>(s, 0x14, v);
                ZConditionList_vf162_StoreFloat(tmp, s);
                h2::vcall<uint32_t>(a1, 1, item);
                ZConditionList_vf162_Call166(self, nullptr, a2, A(a3), h2::rd<uint32_t>(frame, 0), A(static_cast<uint8_t*>(s)));
            }
        }
        child = h2::rdp(self, 0x18);
        item = ZConditionList_vf162_Next(child, A(A_), A_);
        if (item == 0) break;
    }
    return 0u;
}

} // namespace h2::impl
