// ZSlider vtable slot 82 -- 0x004C3120 -- (re)initialise the slider after (re)loading: run the base initialisation, find the slider's thumb object among the control's children, and position the
// thumb from the slider value.
//
//   uint32_t __thiscall ZSlider_vf082(ZSlider* this);        // plain RET; EAX = the result of this->vf209(0, 0) (see below)
//   fields (packed): [0x50] / [0x54] child-list heads (nodes: [+0x54] object, [+0x60] next), [0xAC] int, [0xB8] float (thumb offset), [0xBC] int, [0xC0] / [0xC4] engine handles
//
//   [0xBC] = 0x10;  callThis(0x004BF0B0, this);                         // ZCONTROL_vf082 (plain RET)
//   node = [0x50];                                                      // list 1: nodes with the flag 0x100000 set
//   if (callThis(0x00429240, node)) {                                   // full EAX tested; the callee returns 0 for a null node
//       for (;;) { esi = [node + 0x54];                                 //   unchecked (the node test implies it is set)
//           if (esi.vf115(0x100033) & 0xFF) {                           //   `call [vtable+0x1CC]`, AL tested
//               h = callThis(0x00424310, [[0x006A8C64]+0x98], esi);  [0xC0] = h;                // engine handle of the object
//               o = this.vf170();                                       //   `call [vtable+0x2A8]`, result = a pointer (full EAX)
//               vt = [o];  slot = ctor(0x004BE970, &slot, [0xC0])       //   __thiscall on the STACK ARGUMENT SLOT (ECX = &slot, arg = [0xC0] re-read): writes the dword into the slot
//               vt[204](o, 0x200000, slot, this, 0x41200000, 1);        //   `call [vt+0x330]`: 5 stack args (RET 0x14); the 2nd one is the value the ctor left in the slot
//               break; }
//           node = [node + 0x60];  if (!callThis(0x00429240, node)) break; } }
//   node = [0x54];                                                      // list 2: nodes WITHOUT the flag
//   if (callThis(0x004347F0, node)) {
//       for (;;) { esi = [node + 0x54];
//           if (esi != 0 && (esi.vf115(0x20002C) & 0xFF) && [esi + 0x24] == 0x80) { ...found2...; break; }
//           node = callThis(0x005BB070, node);  if (!callThis(0x004347F0, node)) break; } }
//   found2:   h = callThis(0x00424310, engine, esi);  [0xC4] = h;  callThis(0x005BCC30, [esi+8], &V);            // RET 4: V = vec3 {x, y, z}
//             T = 0.0f;
//             if ([0xC0] != 0) { obj = callThis(0x00424330, engine, [0xC0]);  callThis(0x005BCC30, [obj+8], &W);  T = float(W.x + W.x); }
//             if ([0xB8] == 0.0f) { [0xB8] = float(V.x + V.x - T);  callThis(0x005BCC70, [esi+8], &V);  V.x = float(V.x - T);  esi.vf29(&V); }       // `call [vtable+0x74]`, 1 arg
//             else { W.x = float(((T + [0xB8]) / V.x) * 0.5f);  W.y = 1.0f;  esi.vf142(&W, 0);              // `call [vtable+0x238]`, 2 args (W.z is whatever the stack held, see below)
//                    callThis(0x005BCC70, [esi+8], &V);  V.x = float(V.x - (T + T));  esi.vf29(&V); }
//   this.vf207([0xAC]);                                                  // `call [vtable+0x33C]`, 1 arg (RET 4)
//   return this.vf209(0, 0);                                             // `call [vtable+0x344]`, 2 args (RET 8): its result IS the function's EAX
//
// EAX AT THE RET (callee-EAX rule): the original returns the EAX of the slot-209 call, and slot 209 of ZSlider (0x004C3600) writes only AL on its paths (`mov al,1` / `xor al,al`, and an early
// out-of-range path that returns the EAX it was entered with). EAX at that call is the result of the slot-207 call just before (ZSlider_vf207 returns arg-1 in EAX). The call therefore goes through a
// naked thunk that loads ECX = this and EAX = the slot-207 result like the original (ZSlider_vf082_CallEax2). Every other call result is tested / used as a pointer (vf170's target 0x004B9180 and
// the helpers 0x00429240 / 0x004347F0 / 0x005BB070 write all of EAX: tools/audit_callee_eax.py leaky=False); the slot 29 / 142 / 204 results are dead.
// x87: every `FADD ST0,ST0` / `FSUB m32` / `FDIV m32` / `FMUL m32` / `FSTP m32` chain is the original's own instruction sequence in an __asm helper (the rounding of the intermediate at the live
// precision control is part of the result); the compare with 0.0f is a plain C++ `==` (the original's FCOMP + `test ah,0x44; jp`: equal only when ordered).
// R2: the original's frame is `sub esp,0x1C`: T at +0, W (vec3) at +4, V (vec3) at +0x10 (28 bytes); kept in one 0x1C-byte struct. W.z is NEVER written when [0xC0] == 0 (the original passes the
// uninitialised stack dword), the lab therefore ignores W.z in that case.
// The stack slot of the `4BE970` call (ECX = ESP at that moment) is the callee-owned argument area of the following call: modelled by a local dword.
// Globals: 0x006A8C64 (g_pSysInterface pointer, read before every engine use, used unchecked; engine +0x98). Verified in the function lab (tests/lab/ZSlider_vf082.cpp); also FNLAB_PC=24 / 53 / 64.
#include <cstddef>
#include <cstdint>
#include <cstring>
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
inline const void* engine() { return h2::rdp(h2::gp(0x006A8C64), 0x98); }

struct SliderFrame {
    float T;            // 0x00
    float W[3];         // 0x04
    float V[3];         // 0x10
};
static_assert(sizeof(SliderFrame) == 0x1C, "frame must be the original's 0x1C bytes");

// preload thunks: fn(this = ecxv, a1, a2) with EAX = eaxIn at the call (the callee pops its two stack arguments)
__declspec(naked) uint32_t __stdcall ZSlider_vf082_CallEax2(uint32_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        call edx
        ret  20
    }
}
// *dst = float(*src + *src)                      fld [src]; fadd st(0),st(0); fstp [dst]
__declspec(noinline) void dbl(float* dst, const float* src) {
    __asm {
        mov  eax, src
        mov  edx, dst
        fld  dword ptr [eax]
        fadd st(0), st(0)
        fstp dword ptr [edx]
    }
}
// *dst = float(2 * *a - *t)                      fld [a]; fadd st(0),st(0); fsub [t]; fstp [dst]
__declspec(noinline) void dblSub(float* dst, const float* a, const float* t) {
    __asm {
        mov  eax, a
        mov  ecx, t
        mov  edx, dst
        fld  dword ptr [eax]
        fadd st(0), st(0)
        fsub dword ptr [ecx]
        fstp dword ptr [edx]
    }
}
// *v = float(*v - *t)                            fld [v]; fsub [t]; fstp [v]
__declspec(noinline) void subT(float* v, const float* t) {
    __asm {
        mov  eax, v
        mov  ecx, t
        fld  dword ptr [eax]
        fsub dword ptr [ecx]
        fstp dword ptr [eax]
    }
}
// *w = float(((*t + *f) / *v) * [0x0063B864])    fld [t]; fadd [f]; fdiv [v]; fmul [c]; fstp [w]
__declspec(noinline) void slope(float* w, const float* t, const float* f, const float* v) {
    __asm {
        mov  eax, t
        mov  ecx, f
        mov  edx, v
        fld  dword ptr [eax]
        fadd dword ptr [ecx]
        fdiv dword ptr [edx]
        fmul dword ptr ds:[0x0063B864]
        mov  eax, w
        fstp dword ptr [eax]
    }
}
// *v = float(*v - 2 * *t)                        fld [t]; fadd st(0),st(0); fsubr [v]; fstp [v]
__declspec(noinline) void subTwice(float* v, const float* t) {
    __asm {
        mov  eax, t
        mov  ecx, v
        fld  dword ptr [eax]
        fadd st(0), st(0)
        fsubr dword ptr [ecx]
        fstp dword ptr [ecx]
    }
}
} // namespace

uint32_t __fastcall ZSlider_vf082(void* self, void* /*edx*/) {
    SliderFrame f;
    wr<uint32_t>(self, 0xBC, 0x10u);
    h2::callThis<uint32_t>(0x004BF0B0, self);
    uint32_t node = rd<uint32_t>(self, 0x50);
    if (h2::callThis<uint32_t>(0x00429240, P(node)) != 0u) {
        for (;;) {
            const uint32_t esi = rd<uint32_t>(P(node), 0x54);
            if ((h2::vcall<uint32_t>(P(esi), 115, 0x00100033u) & 0xFFu) != 0u) {
                const uint32_t h = h2::callThis<uint32_t>(0x00424310, engine(), A(P(esi)));
                wr<uint32_t>(self, 0xC0, h);
                const uint32_t o = h2::vcall<uint32_t>(self, 170);
                const uint32_t vt = rd<uint32_t>(P(o), 0);                           // `mov ebx,[esi]`: the vtable is read BEFORE the slot constructor runs
                uint32_t slot;
                h2::callThis<uint32_t>(0x004BE970, &slot, rd<uint32_t>(self, 0xC0));
                reinterpret_cast<uint32_t(__thiscall*)(const void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t)>(
                    static_cast<uintptr_t>(rd<uint32_t>(P(vt), 204 * 4)))(P(o), 0x00200000u, slot, A(self), 0x41200000u, 1u);
                break;
            }
            node = rd<uint32_t>(P(node), 0x60);
            if (h2::callThis<uint32_t>(0x00429240, P(node)) == 0u) break;
        }
    }
    node = rd<uint32_t>(self, 0x54);
    if (h2::callThis<uint32_t>(0x004347F0, P(node)) != 0u) {
        for (;;) {
            const uint32_t esi = rd<uint32_t>(P(node), 0x54);
            if (esi != 0u && (h2::vcall<uint32_t>(P(esi), 115, 0x0020002Cu) & 0xFFu) != 0u && rd<uint32_t>(P(esi), 0x24) == 0x80u) {
                const uint32_t h = h2::callThis<uint32_t>(0x00424310, engine(), esi);
                wr<uint32_t>(self, 0xC4, h);
                h2::callThis<uint32_t>(0x005BCC30, P(rd<uint32_t>(P(esi), 8)), A(f.V));
                f.T = 0.0f;
                if (rd<uint32_t>(self, 0xC0) != 0u) {
                    const uint32_t obj = h2::callThis<uint32_t>(0x00424330, engine(), rd<uint32_t>(self, 0xC0));
                    h2::callThis<uint32_t>(0x005BCC30, P(rd<uint32_t>(P(obj), 8)), A(f.W));
                    dbl(&f.T, &f.W[0]);
                }
                float* const thumb = reinterpret_cast<float*>(static_cast<uint8_t*>(self) + 0xB8);
                if (*reinterpret_cast<const volatile float*>(thumb) == h2::g<float>(0x0063B7F0)) {
                    dblSub(thumb, &f.V[0], &f.T);
                    h2::callThis<uint32_t>(0x005BCC70, P(rd<uint32_t>(P(esi), 8)), A(f.V));
                    subT(&f.V[0], &f.T);
                    h2::vcall<uint32_t>(P(esi), 29, A(f.V));
                } else {
                    const uint32_t vt = rd<uint32_t>(P(esi), 0);                       // `mov edx,[esi]` before the slot-142 call
                    slope(&f.W[0], &f.T, thumb, &f.V[0]);
                    const uint32_t one = 0x3F800000u;
                    memcpy(&f.W[1], &one, 4);
                    reinterpret_cast<uint32_t(__thiscall*)(const void*, uint32_t, uint32_t)>(static_cast<uintptr_t>(rd<uint32_t>(P(vt), 142 * 4)))(P(esi), A(f.W), 0u);
                    h2::callThis<uint32_t>(0x005BCC70, P(rd<uint32_t>(P(esi), 8)), A(f.V));
                    subTwice(&f.V[0], &f.T);
                    h2::vcall<uint32_t>(P(esi), 29, A(f.V));
                }
                break;
            }
            node = h2::callThis<uint32_t>(0x005BB070, P(node));
            if (h2::callThis<uint32_t>(0x004347F0, P(node)) == 0u) break;
        }
    }
    const uint32_t r207 = h2::vcall<uint32_t>(self, 207, rd<uint32_t>(self, 0xAC));
    const uint32_t fn209 = rd<uint32_t>(P(rd<uint32_t>(self, 0)), 209 * 4);
    return ZSlider_vf082_CallEax2(fn209, A(self), r207, 0u, 0u);
}

} // namespace h2::impl
