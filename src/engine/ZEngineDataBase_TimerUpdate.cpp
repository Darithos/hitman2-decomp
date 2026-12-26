// ZEngineDataBase::TimerUpdate -- 0x00423DF0 -- fire the due timers: while the timer queue at this+0xC8 has work (vf2), walk the timer list at this+0xACC, drop the entries whose
// event is gone or not active, and for the first live one advance its due time, re-queue it and either fire it (0x00424B40) or run it with profiling (0x00424B90 + a 64-bit timer
// delta added to a per-event statistics block).
//
//   uint32_t __thiscall ZEngineDataBase_TimerUpdate(ZEngineDataBase* this);       // plain RET
//
//   cur = this[0x5D2B];  Q = this + 0xC8;
//   if (Q.vf2() == 0) return 0;                                           // +8, no args; EAX at the call = cur (later calls: Q's vtable pointer) -> naked thunk
//   do {
//       for (n = this[0xACC]; n; n = next) {
//           next = n[0x10];  e = 0x0040D7D0(ECX = n[0]);                   // handle -> event (thiscall, no args)
//           if (e) { s = [0x006A8C64];  if (!(s[0x38] > e[0x18])) return s;          // signed; EAX = g_pSysInterface
//                    g = 0x00424330(s[0x98], e[0x48]);  if (g && (g[8][0x3C] & 0x800000)) goto fire; }
//           0x0041BCE0(Q, n);                                              // remove (thiscall RET 4)
//       }
//       goto next;
//   fire:
//       if (g[0x10] == 0)      { g.vf113(&b1, 1); 0x005B28D0(&b1); h = [0x006A8C88]; if (h) h(); else int3; }   // +0x1C4; string dtor; h gets ECX = what 0x005B28D0 left
//       if (g[0x10][0x10] == 0) { g.vf113(&b2, 1); 0x005B28D0(&b2); same }
//       s = [0x006A8C64];  if (s + 0x30 != &e[0x18]) s[0x30] = e[0x18];
//       e[0x18] += __ftol(e[0x14] * float[0x0063BC20]);  Q.vf0(n, e[0x18]);  // FLD/FMUL/call 0x005A145C in __asm; +0, 2 args
//       if (byte this[0xB9C] && !(e[0x20] & 0x100)) goto next;
//       if (e[0x1C] && (int)e[0x18] < (int)e[0x1C]) goto next;
//       if (e[0x28] == 0) { if (!cur || cur == e) 0x00424B40(ECX = &g_6A8330, e); goto next; }
//       if ([0x006A8C5C][0xC] == 0) e[0x30] = 0;
//       t0 = s.vf75(0x006844F0, 0x106D);                                   // +0x12C; EDX:EAX, only EAX is used (the EDX halves are dead stores)
//       if (!cur || cur == e) 0x00424B90(ECX = &g_6A8330, g);
//       if ([0x006A8C5C][0xC] == 0) goto next;
//       d = s.vf75(0x006844F0, 0x1077) - t0;
//       if (e[0x30] == 0) { q = [0x006A8C5C][0xC].vf1(0) - 4;  e[0x30] = q;  zero 6 dwords at q;
//                           e[0x30][8] = 0x00424310([0x006A8C64][0x98], g);
//                           G = [0x006A8C58]; x = G.vf7(e) ? 0 : (G[2] && !(G[3] > e) && e < G[4]) ? G[2](ECX = e) : (e[-1] ? e[-1] : (G.vf41(e), e[-1]));
//                           e[0x30][0xC] = x;  e[0x30][4] = 0x08000008;  e[0x30][0x10] = *g[0xC]; }
//       e[0x30][0] += d;
//   next:
//   } while (Q.vf2() != 0);
//   return 0;
//
// EAX: 0 (the vf2 test failed: EAX is that 0) or the g_pSysInterface pointer. Callee-EAX (results used as values or branch conditions; every virtual call through a naked thunk
// that preloads EAX like the original): Q.vf2 (cur / Q's vtable), s.vf75 ([0x006A8C5C][0xC] at the first call, [0x006A8C5C] at the second), T.vf1 ([0x006A8C5C]), G.vf7 (the
// result of 0x00424310), G[2] (the function pointer). 0x0040D7D0, 0x00424330, 0x00424310, __ftol write EAX on every path.
// FRAME (R2): 0x114 bytes of locals; the two string buffers handed to g.vf113 / 0x005B28D0 are at +0x14 and +0x94 (0x80 bytes each): `frame[0x114]` keeps that layout.
// UNCHECKED by the lab: the classes behind the virtual slots; pop counts inferred from the pushes (the frame is ESP-relative afterwards): Q.vf2 0, Q.vf0 8, g.vf113 8, s.vf75 8,
// T.vf1 4, G.vf7 4, G.vf41 4. 0x00424330 / 0x00424310 are `mov ecx,[ecx+4]; jmp` thunks whose targets end in RET 4 (read).
// Globals read: 0x006A8C58, 0x006A8C5C, 0x006A8C64 (pointers), 0x006A8C88 (the int3 handler); addresses passed: 0x006844F0, 0x006A8330.
// Verified in the function lab (tests/lab/ZEngineDataBase_TimerUpdate.cpp).
#include <cstdint>
#include <intrin.h>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline void* P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }

// ecx = obj ; edx = [[obj] + byteOff] ; eax = eaxIn ; call edx ; ret 12
__declspec(naked) uint32_t __stdcall TU_Vc0(void* /*obj*/, uint32_t /*byteOff*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        mov  edx, [esp + 8]
        mov  edx, [eax + edx]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
// one stack argument ; ret 16
__declspec(naked) uint32_t __stdcall TU_Vc1(void* /*obj*/, uint32_t /*byteOff*/, uint32_t /*eaxIn*/, uint32_t /*a*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        mov  edx, [esp + 8]
        mov  edx, [eax + edx]
        mov  eax, [esp + 12]
        push dword ptr [esp + 16]
        call edx
        ret  16
    }
}
// two stack arguments ; ret 20
__declspec(naked) uint32_t __stdcall TU_Vc2(void* /*obj*/, uint32_t /*byteOff*/, uint32_t /*eaxIn*/, uint32_t /*a*/, uint32_t /*b*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        mov  edx, [esp + 8]
        mov  edx, [eax + edx]
        mov  eax, [esp + 12]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        call edx
        ret  20
    }
}
// ecx = ecxv ; eax = fn ; call eax ; ret 8          (G[2](ECX = e), and the int3 handler h() with the ECX the original has at that point)
__declspec(naked) uint32_t __stdcall TU_CallFn(uint32_t /*fn*/, uint32_t /*ecxv*/) {
    __asm {
        mov  ecx, [esp + 8]
        mov  eax, [esp + 4]
        call eax
        ret  8
    }
}
// ecx = buf ; call fn ; return the ECX the callee left (its EAX result is not used by the original) ; ret 8
__declspec(naked) uint32_t __stdcall TU_CallKeepEcx(uintptr_t /*fn*/, void* /*buf*/) {
    __asm {
        mov  ecx, [esp + 8]
        call dword ptr [esp + 4]
        mov  eax, ecx
        ret  8
    }
}
// FLD float [e+0x14] ; FMUL float [0x0063BC20] ; call __ftol (0x005A145C) -> EAX
inline uint32_t FtolStep(const void* e, uintptr_t ftol) {
    uint32_t r;
    __asm {
        mov  eax, e
        fld  dword ptr [eax + 14h]
        fmul dword ptr ds:[63BC20h]
        call dword ptr [ftol]
        mov  r, eax
    }
    return r;
}
void StringDtorAndHandler(void* buf) {
    const uint32_t ecx = TU_CallKeepEcx(h2::resolveCall(0x005B28D0), buf);
    const uint32_t h = h2::g<uint32_t>(0x006A8C88);
    if (h != 0) TU_CallFn(h, ecx);
    else __debugbreak();
}
} // namespace

uint32_t __fastcall ZEngineDataBase_TimerUpdate(void* self, void* /*edx*/) {
    uint8_t frame[0x114];
    uint8_t* const b1 = frame + 0x14;
    uint8_t* const b2 = frame + 0x94;
    const uint32_t cur = h2::rd<uint32_t>(self, 0x5D2B);
    void* const Q = static_cast<uint8_t*>(self) + 0xC8;
    if (TU_Vc0(Q, 8, cur) == 0) return 0u;
    do {
        void* n = h2::rdp(self, 0xACC);
        void* e = nullptr;
        void* g = nullptr;
        bool fire = false;
        while (n != nullptr) {
            void* const next = h2::rdp(n, 0x10);
            e = h2::callThis<void*>(0x0040D7D0, h2::rdp(n, 0));
            if (e != nullptr) {
                void* const s = h2::gp(0x006A8C64);
                if (!(static_cast<int32_t>(h2::rd<uint32_t>(s, 0x38)) > static_cast<int32_t>(h2::rd<uint32_t>(e, 0x18)))) return A(s);
                g = h2::callThis<void*>(0x00424330, h2::rdp(s, 0x98), h2::rd<uint32_t>(e, 0x48));
                if (g != nullptr && (h2::rd<uint32_t>(h2::rdp(g, 8), 0x3C) & 0x800000u) != 0) { fire = true; break; }
            }
            h2::callThis<uint32_t>(0x0041BCE0, Q, n);
            n = next;
        }
        if (fire) {
            if (h2::rd<uint32_t>(g, 0x10) == 0) {
                h2::vcall<uint32_t>(g, 113, A(b1), 1u);
                StringDtorAndHandler(b1);
            }
            if (h2::rd<uint32_t>(h2::rdp(g, 0x10), 0x10) == 0) {
                h2::vcall<uint32_t>(g, 113, A(b2), 1u);
                StringDtorAndHandler(b2);
            }
            {
                uint8_t* const s30 = static_cast<uint8_t*>(h2::gp(0x006A8C64)) + 0x30;
                uint8_t* const e18 = static_cast<uint8_t*>(e) + 0x18;
                if (s30 != e18) h2::wr<uint32_t>(s30, 0, h2::rd<uint32_t>(e18, 0));
            }
            const uint32_t x = FtolStep(e, h2::resolveCall(0x005A145C));
            const uint32_t v = h2::rd<uint32_t>(e, 0x18) + x;
            h2::wr<uint32_t>(e, 0x18, v);
            h2::vcall<uint32_t>(Q, 0, A(n), v);
            do {
                if (h2::rd<uint8_t>(self, 0xB9C) != 0 && (h2::rd<uint32_t>(e, 0x20) & 0x100u) == 0) break;
                const uint32_t lim = h2::rd<uint32_t>(e, 0x1C);
                if (lim != 0 && static_cast<int32_t>(h2::rd<uint32_t>(e, 0x18)) < static_cast<int32_t>(lim)) break;
                if (h2::rd<uint32_t>(e, 0x28) == 0) {
                    if (cur == 0 || cur == A(e)) h2::callThis<uint32_t>(0x00424B40, h2::gaddr(0x006A8330), e);
                    break;
                }
                const uint32_t c0 = h2::rd<uint32_t>(h2::gp(0x006A8C5C), 0xC);
                if (c0 == 0) h2::wr<uint32_t>(e, 0x30, 0u);
                const uint32_t t0 = TU_Vc2(h2::gp(0x006A8C64), 0x12C, c0, A(h2::gaddr(0x006844F0)), 0x106Du);
                if (cur == 0 || cur == A(e)) h2::callThis<uint32_t>(0x00424B90, h2::gaddr(0x006A8330), g);
                void* const g5c = h2::gp(0x006A8C5C);
                if (h2::rd<uint32_t>(g5c, 0xC) == 0) break;
                const uint32_t d = TU_Vc2(h2::gp(0x006A8C64), 0x12C, A(g5c), A(h2::gaddr(0x006844F0)), 0x1077u) - t0;
                if (h2::rd<uint32_t>(e, 0x30) == 0) {
                    void* const g5c2 = h2::gp(0x006A8C5C);
                    const uint32_t r = TU_Vc1(h2::rdp(g5c2, 0xC), 4, A(g5c2), 0u);
                    uint8_t* const q = static_cast<uint8_t*>(P(r - 4u));
                    h2::wr<uint32_t>(e, 0x30, A(q));
                    for (int j = 0; j < 6; ++j) h2::wr<uint32_t>(q, 4 * j, 0u);
                    const uint32_t v8 = h2::callThis<uint32_t>(0x00424310, h2::rdp(h2::gp(0x006A8C64), 0x98), g);
                    h2::wr<uint32_t>(h2::rdp(e, 0x30), 8, v8);
                    uint32_t xv;
                    void* G = h2::gp(0x006A8C58);
                    if (TU_Vc1(G, 0x1C, v8, A(e)) != 0) {
                        xv = 0;
                    } else {
                        G = h2::gp(0x006A8C58);
                        const uint32_t fn = h2::rd<uint32_t>(G, 8);
                        if (fn != 0 && !(h2::rd<uint32_t>(G, 0xC) > A(e)) && A(e) < h2::rd<uint32_t>(G, 0x10)) {
                            xv = TU_CallFn(fn, A(e));
                        } else {
                            if (h2::rd<uint32_t>(e, static_cast<uintptr_t>(-4)) == 0) h2::vcall<uint32_t>(G, 41, A(e));
                            xv = h2::rd<uint32_t>(e, static_cast<uintptr_t>(-4));
                        }
                    }
                    h2::wr<uint32_t>(h2::rdp(e, 0x30), 0xC, xv);
                    h2::wr<uint32_t>(h2::rdp(e, 0x30), 4, 0x08000008u);
                    h2::wr<uint32_t>(h2::rdp(e, 0x30), 0x10, h2::rd<uint32_t>(h2::rdp(g, 0xC), 0));
                }
                void* const q = h2::rdp(e, 0x30);
                h2::wr<uint32_t>(q, 0, h2::rd<uint32_t>(q, 0) + d);
            } while (false);
        }
    } while (TU_Vc0(Q, 8, h2::rd<uint32_t>(self, 0xC8)) != 0);
    return 0u;
}

} // namespace h2::impl
