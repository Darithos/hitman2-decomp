// ZItemContainer vtable slot 232 -- 0x00479B20 -- (message/notification handler with an entity argument) when `a1`'s name matches the pattern: look up the scene object it names and re-attach
// it; when nothing is named, tell the sub-object at g_pSysInterface+0x170C about `a1`.
//
//   uint32_t __thiscall ZItemContainer_vf232(ZItemContainer* this, ZEntity* a1);      // RET 4; EAX = see below
//
//   s = [a1+4];  if (s == 0) s = 0x00684A94 /*address of a global*/;
//   if (0x005B2020(ecx = s, edx = 0x006875F8 /*address of a global*/) == 0) return 0;      // __fastcall pair, plain RET; EAX = 0 here (the whole EAX is zero)
//   sc = 0x00422270(ecx = [g_pSysInterface]->0x98);                                       // GetSceneCom (`lea eax,[ecx+0x1c4b]; ret`)
//   out = 0;                                                                              // the CALLER'S FIRST ARGUMENT SLOT in the original (`lea ecx,[esp+8]`, then `mov [esp+0xc],0`)
//   sc.vf34(0x006875E4 /*address of a global*/, &out);                                    // vtable +0x88, 2 stack args (RET 8); the callee fills `out`; `out` is READ BACK from memory
//   if (out != 0) {
//       g = 0x00424330([g_pSysInterface]->0x98, out);                                     // GeomRefToPtr (global re-read); used unchecked below (EDI)
//       b = 0x004206E0([g_pSysInterface]->0x98, 0x006875D8, 0, 0x0068727C, 0xF0C);        // __thiscall RET 16, 4 args (global re-read); result kept in EBX
//       h = <handle of a1, see ZItem_vf187: sm = [0x006A8C58]; sm.vf7(a1) != 0 -> 0;  else sm re-read: f = [sm+8]; (f && [sm+0xC] <= a1 < [sm+0x10]) -> f(ecx = a1)  (call eax, EAX = f);
//            else { h = [a1-4]; if (h == 0) { sm.vf41(a1); h = [a1-4]; } }>
//       return g.vf70(b, h, 0);                                                           // vtable +0x118, 3 stack args (RET 12); EAX AT THE CALL = h; the result is OURS
//   }
//   sub = [[g_pSysInterface]+0x170C];                                                     // global re-read
//   return sub.vf31(a1, 0x47C35000);                                                      // vtable +0x7C, 2 stack args (RET 8); EAX AT THE CALL = [g_pSysInterface] (the pointer); the result is OURS
//
// EAX AT THE RET: 0 on the pattern-mismatch exit; otherwise the result of the LAST virtual call (vf70 or vf31). Callee-EAX: slot-70 targets include 0x005AE010 (statically able to return without writing
// EAX), so the call goes through a naked thunk (ZItemContainer_vf232_CallVf70) that loads ECX = g, EDX = [g] and EAX = h exactly like the original; slot 31 goes through ZItemContainer_vf232_CallVf31
// (EAX = the g_pSysInterface pointer, EDX = vtable); the function pointer `call eax` through ZItemContainer_vf232_CallFp (EAX = f). The lab mocks are naked pass-throughs returning their entry EAX half of
// the time. ZSysMem slot 7 (0x0041A6C0) / slot 41 (0x0041AC70) are statically not partial-EAX writers; 0x00424330, 0x004206E0, 0x00422270, 0x005B2020 write all of EAX.
// LOCALS (R2): `out` lives in the caller's argument slot in the original (the callee writes a dword there); here a 16-byte local initialised to 0. The lab mock writes exactly one dword.
// The original has no exception frame. Unchecked by the lab: the real sc.vf34 (assumed to write one dword), the real function pointer [sm+8], the register use of the vf70 / vf31 targets
// (ECX, EDX, EAX loaded as in the original).
// Globals: 0x006A8C64 (pointer, read up to 4 times), 0x006A8C58 (pointer, once or twice). Address-of: 0x00684A94, 0x006875F8, 0x006875E4, 0x006875D8, 0x0068727C.
// Verified in the function lab (tests/lab/ZItemContainer_vf232.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov edx,fn ; mov ecx,ecxv ; mov eax,edx ; call edx   -- the global function pointer is entered with EAX = its own address, ECX = a1 (an original `call eax`)
__declspec(naked) uint32_t __stdcall ZItemContainer_vf232_CallFp(uint32_t /*fn*/, uint32_t /*ecxv*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, edx
        call edx
        ret  8
    }
}
// ecx = g ; edx = [g] ; eax = h ; push 0 ; push h ; push b ; call [edx+0x118]
__declspec(naked) uint32_t __stdcall ZItemContainer_vf232_CallVf70(void* /*g*/, uint32_t /*b*/, uint32_t /*h*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        mov  eax, [esp + 12]
        push 0
        push eax
        push dword ptr [esp + 16]
        call dword ptr [edx + 0x118]
        ret  12
    }
}
// ecx = sub ; edx = [sub] ; eax = eaxIn ; push 0x47C35000 ; push a1 ; call [edx+0x7C]
__declspec(naked) uint32_t __stdcall ZItemContainer_vf232_CallVf31(void* /*sub*/, uint32_t /*eaxIn*/, uint32_t /*a1*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        mov  eax, [esp + 8]
        push 0x47C35000
        push dword ptr [esp + 16]
        call dword ptr [edx + 0x7C]
        ret  12
    }
}
inline const void* P(uint32_t a) { return reinterpret_cast<const void*>(static_cast<uintptr_t>(a)); }
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZItemContainer_vf232(void* self, void* /*edx*/, void* a1) {
    (void)self;
    const void* s = h2::rdp(a1, 4);
    if (s == nullptr) s = h2::gaddr(0x00684A94);
    const uint32_t m = reinterpret_cast<uint32_t(__fastcall*)(const void*, const void*)>(h2::resolveCall(0x005B2020))(s, h2::gaddr(0x006875F8));
    if (m == 0u) return 0u;
    const void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const sc = h2::callThis<void*>(0x00422270, engine);
    volatile uint32_t out[4] = {0u, 0u, 0u, 0u};               // the original's out slot (the caller's 1st argument slot, cleared) with 16 bytes of room
    h2::vcall<uint32_t>(sc, 34, h2::gaddr(0x006875E4), const_cast<uint32_t*>(&out[0]));
    const uint32_t o = out[0];
    if (o != 0u) {
        const void* const engine2 = h2::rdp(h2::gp(0x006A8C64), 0x98);
        void* const g = h2::callThis<void*>(0x00424330, engine2, o);
        const void* const engine3 = h2::rdp(h2::gp(0x006A8C64), 0x98);
        const uint32_t b = h2::callThis<uint32_t>(0x004206E0, engine3, A(h2::gaddr(0x006875D8)), 0u, A(h2::gaddr(0x0068727C)), 0xF0Cu);
        const uint32_t me = A(a1);
        uint32_t h;
        void* const sm = h2::gp(0x006A8C58);
        if (h2::vcall<uint32_t>(sm, 7, me) != 0u) {
            h = 0u;
        } else {
            void* const sm2 = h2::gp(0x006A8C58);
            const uint32_t f = h2::rd<uint32_t>(sm2, 8);
            if (f != 0u && h2::rd<uint32_t>(sm2, 0xC) <= me && me < h2::rd<uint32_t>(sm2, 0x10)) {
                h = ZItemContainer_vf232_CallFp(f, me);
            } else {
                h = h2::rd<uint32_t>(P(me - 4u), 0);
                if (h == 0u) {
                    h2::vcall<uint32_t>(sm2, 41, me);
                    h = h2::rd<uint32_t>(P(me - 4u), 0);
                }
            }
        }
        return ZItemContainer_vf232_CallVf70(g, b, h);
    }
    void* const sys = h2::gp(0x006A8C64);
    void* const sub = h2::rdp(sys, 0x170C);
    return ZItemContainer_vf232_CallVf31(sub, A(sys), A(a1));
}

} // namespace h2::impl
