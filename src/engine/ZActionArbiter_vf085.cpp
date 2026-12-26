// ZActionArbiter vtable slot 85 -- 0x00461570 -- per-frame update of the action arbiter: tick the two helpers, clear the "name changed" flag after 0x2800 ms, then either
// start the pending action (timer at +0x101 expired: pick the target, notify every list entry, read the target's matrix/position, play the start sound / set the name) or
// finish the running one (timer at +0x10D expired: vf140 with the name, free the name buffer at +0x111).
//
//   uint32_t __thiscall ZActionArbiter_vf085(ZActionArbiter* this);          // plain RET; EAX: see below
//   fields (packed): byte [0xEC] flag, [0xE8] time, [0x101] start timer, [0x109] target ref, [0x10D] end timer, [0x111] name buffer, ZString at +0x68 and +0x115,
//                    [0x18] -> entry list (virtual iterator), word [0x64], [0xFD], [0x195..0x1A9]
//
//   callThis(0x00461830, this);  callThis(0x00461850, this);                 // results dead
//   sys = g_pSysInterface (0x006A8C64);
//   if (byte[0xEC] && (int)(sys[0x38] - [0xE8]) > 0x2800) { byte[0xEC] = 0; callThis(0x005B24A0, this+0x68, &g_6A537C); sys = g_pSysInterface; }   // result dead
//   if ((int)[0x101] > 0 && (int)[0x101] < (int)sys[0x38]) {
//       callThis(0x00424330, sys[0x98], [0x109]);                            // GeomRefToPtr, result dead
//       r = callThis(0x00424330, g_pSysInterface[0x98], [0x109]);            // [0x109] and the global re-read
//       ok = 0x004625C0(r)  (RET 4, ECX = this, EAX = r at the call);  if (!(ok & 0xFF)) return ok;      // writes only AL: see EAX below
//       P.a = [0x1A5];
//       if ([0x18]) { [0x18].vf18(&I);  item = [0x18].vf20(&I);                                       // [0x18] re-read before each call
//                     while (I[0]) { if ([0x109] != item) { P.b = [0x1A9]; this.vf71(item, word[0x64], &P); }  item = [0x18].vf20(&I); } }
//       [0x101] = 0xFFFFFC00;   e = [0x109];  [0x1A9] = 0;
//       g = callThis(0x00424330, g_pSysInterface[0x98], e);  if (!g) return 0;
//       g.vf33(&M, &V);                                                       // world matrix (36 bytes) + position (12 bytes)
//       if ([0xFD]) callThis(0x00441320, this.vf9(), &M, &V, [0xFD], 0, 0, 0);   // nested: the 6 pushes belong to 0x441320 (RET 0x18); vf9 (0x0043EDE0) has no args
//       ZString s;  [0x111] ? ctor(&s, [0x111]) : ctor(&s2, &g_6864BC);  assign(this+0x115, &s);  dtor(&s);     // two different 0x80-byte locals
//       [0x199] = V0; [0x19D] = V1; [0x195] = 0x3E7; [0x1A1] = V2;  [0x10D] = g_pSysInterface[0x38] + 0x400;
//       return this + 0x10D;
//   }
//   if ((int)[0x10D] <= 0 || (int)[0x10D] >= (int)sys[0x38]) return [0x10D];
//   this.vf140(this + 0x115);  [0x10D] = 0xFFFFFC00;
//   if (![0x111]) return 0;
//   r = cdecl 0x004029D0([0x111]) with EAX = [0x111] at the call;  [0x111] = 0;  return r;
//
// EAX AT THE RETs (callee-EAX rule): 0x004625C0 writes only AL on every path (`setne al` / `xor al,al`; the upper bits are the EAX it got from its vcalls or, on its null path,
// the EAX at its entry = r): it goes through a naked thunk that loads ECX = this and EAX = r like the original (ZActionArbiter_vf085_CallThisEax1), and the full EAX is returned.
// 0x004029D0 (free) ends in a vcall or a tail jmp to 0x005A0D12, either may leave EAX as it was: called through a naked cdecl thunk with EAX = [0x111] (the original's EAX).
// The vf20 (list class 0x0063B530 -> 0x005AE2D0) and the vf9/0x00424330 results are full-EAX writers; they are used, not returned.
// Not reproduced: the MSVC 6 exception frame (fs:[0], state at [esp+0x15C]); the two `this+0x101 / this+0x10D != &local` guards (a field never equals the stack slot: always stored).
// Frame (R2): `sub esp,0x148`, mirrored by Frame below (vec 12, iterator 12, pair 8, matrix 36, two 0x80-byte strings).
// Verified in the function lab (tests/lab/ZActionArbiter_vf085.cpp). Not hooked into the game.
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

struct ZActionArbiter_vf085_Frame {     // offsets relative to the original's esp+0x0C
    uint32_t cmp;                       // 0x0C
    uint32_t vec[3];                    // 0x10
    uint32_t it[3];                     // 0x1C
    uint32_t pair[2];                   // 0x28
    uint32_t mat[9];                    // 0x30
    uint8_t  strA[0x80];                // 0x54
    uint8_t  strB[0x80];                // 0xD4
};
static_assert(sizeof(ZActionArbiter_vf085_Frame) == 0x148, "the original's frame");

// push a ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- __thiscall callee with ONE stack argument (RET 4) that may leave EAX (or its upper bits) untouched
__declspec(naked) uint32_t __stdcall ZActionArbiter_vf085_CallThisEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
// push a ; mov eax, eaxIn ; call fn ; add esp,4   -- __cdecl callee with one argument that may leave EAX untouched
__declspec(naked) uint32_t __stdcall ZActionArbiter_vf085_CallCdeclEax1(uintptr_t fn, uint32_t eaxIn, uint32_t a) {
    __asm {
        push dword ptr [esp + 12]
        mov  edx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        add  esp, 4
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZActionArbiter_vf085(void* self, void* /*edx*/) {
    uint8_t* const b = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x00461830, self);
    h2::callThis<uint32_t>(0x00461850, self);
    const uint8_t flag = rd<uint8_t>(self, 0xEC);
    void* sys = h2::gp(0x006A8C64);
    if (flag != 0) {
        const uint32_t now = rd<uint32_t>(sys, 0x38);
        const uint32_t t = rd<uint32_t>(self, 0xE8);
        if (static_cast<int32_t>(now - t) > 0x2800) {
            wr<uint8_t>(self, 0xEC, 0);
            h2::callThis<uint32_t>(0x005B24A0, b + 0x68, A(h2::gaddr(0x006A537C)));
            sys = h2::gp(0x006A8C64);
        }
    }
    const int32_t start = rd<int32_t>(self, 0x101);
    if (start > 0 && start < rd<int32_t>(sys, 0x38)) {
        ZActionArbiter_vf085_Frame f;
        const uint32_t t1 = rd<uint32_t>(self, 0x109);
        h2::callThis<uint32_t>(0x00424330, rdp(sys, 0x98), t1);
        const uint32_t t2 = rd<uint32_t>(self, 0x109);
        void* const eng2 = rdp(h2::gp(0x006A8C64), 0x98);
        const uint32_t r = h2::callThis<uint32_t>(0x00424330, eng2, t2);
        const uint32_t ok = ZActionArbiter_vf085_CallThisEax1(h2::resolveCall(0x004625C0), A(self), r, r);
        if ((ok & 0xFFu) == 0) return ok;
        void* const list = rdp(self, 0x18);
        f.pair[0] = rd<uint32_t>(self, 0x1A5);
        if (list != nullptr) {
            h2::vcall<uint32_t>(list, 18, f.it);
            uint32_t item = h2::vcall<uint32_t>(rdp(self, 0x18), 20, f.it);
            while (f.it[0] != 0) {
                if (rd<uint32_t>(self, 0x109) != item) {
                    f.pair[1] = rd<uint32_t>(self, 0x1A9);
                    const uint32_t w = rd<uint16_t>(self, 0x64);
                    h2::vcall<uint32_t>(self, 71, item, w, f.pair);
                }
                item = h2::vcall<uint32_t>(rdp(self, 0x18), 20, f.it);
            }
        }
        wr<uint32_t>(self, 0x101, 0xFFFFFC00u);
        const uint32_t e = rd<uint32_t>(self, 0x109);
        wr<uint32_t>(self, 0x1A9, 0u);
        void* const eng3 = rdp(h2::gp(0x006A8C64), 0x98);
        void* const g = h2::callThis<void*>(0x00424330, eng3, e);
        if (g == nullptr) return 0u;
        h2::vcall<uint32_t>(g, 33, f.mat, f.vec);
        const uint32_t fd = rd<uint32_t>(self, 0xFD);
        if (fd != 0) {
            void* const o = h2::vcall<void*>(self, 9);
            h2::callThis<uint32_t>(0x00441320, o, f.mat, f.vec, fd, 0u, 0u, 0u);
        }
        const uint32_t name = rd<uint32_t>(self, 0x111);
        uint8_t* const s = name != 0 ? f.strA : f.strB;
        h2::callThis<uint32_t>(0x005B2980, s, name != 0 ? name : A(h2::gaddr(0x006864BC)));
        h2::callThis<uint32_t>(0x005B2B60, b + 0x115, s);
        h2::callThis<uint32_t>(0x005B28D0, s);
        const uint32_t v0 = f.vec[0], v1 = f.vec[1], v2 = f.vec[2];
        wr<uint32_t>(self, 0x199, v0);
        wr<uint32_t>(self, 0x19D, v1);
        wr<uint32_t>(self, 0x195, 0x3E7u);
        wr<uint32_t>(self, 0x1A1, v2);
        void* const sys4 = h2::gp(0x006A8C64);
        wr<uint32_t>(self, 0x10D, rd<uint32_t>(sys4, 0x38) + 0x400u);
        return A(b + 0x10D);
    }
    const int32_t end = rd<int32_t>(self, 0x10D);
    if (end <= 0 || end >= rd<int32_t>(sys, 0x38)) return static_cast<uint32_t>(end);
    h2::vcall<uint32_t>(self, 140, b + 0x115);
    wr<uint32_t>(self, 0x10D, 0xFFFFFC00u);
    const uint32_t name = rd<uint32_t>(self, 0x111);
    if (name == 0) return 0u;
    const uint32_t r = ZActionArbiter_vf085_CallCdeclEax1(h2::resolveCall(0x004029D0), name, name);
    wr<uint32_t>(self, 0x111, 0u);
    return r;
}

} // namespace h2::impl
