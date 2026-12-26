// ZWINDOWS vtable slot 85 -- 0x004BD3B0 -- per-frame focus / hover update of the window manager: refreshes (slots 179, 175), and when enabled (this.byte[0x5F3])
// resolves the stored focus / hover references (this[0x19C] = A, this[0x198] = B) through the engine's reference table, notifies the windows involved and stores
// the new references.
//
//   uint32_t __thiscall ZWINDOWS_vf085(ZWINDOWS* this);    plain RET
//
//   vf179(); vf175();  if (!this.b[0x5F3]) return (EAX & ~0xFF);                          (`mov al,[esi+0x5F3]` on vf175's EAX)
//   R = [g_pSysInterface]+0x98 (re-read per call);  A = R->0x424330(this[0x19C]);  B = R->0x424330(this[0x198]);
//   if (A) this->vf176(2, S(this[0x70]), S(this[0x74]), A);                              (S = a stack slot filled by 0x4BE970 inside the push sequence)
//   bl = [g]+0x80D >> 7;  C = this->vf189();  E = R->0x424330(C);  this[0x1CC] = 0;  D = 0;
//   if (E && E->vf9() && (d = E->vf9())->vf115(0x80100032) (AL)) { D = d; this[0x1CC] = C; }
//   if (bl) {
//       if (D) {
//           if (!A && !this.b[0x5F0]) { D->vf184(1); this[0x19C] = R->0x424310(D); this.b[0x5F0] = 1; return that; }
//           if (A == D) D->vf184(0);  if (B != A && A) { A->vf182(); }  this.b[0x5F0] = 1; return EAX;
//       }
//       if (A) A->vf182();  this[0x198] = 0;  this.b[0x5F0] = 1;  return EAX;
//   }
//   if (D) {
//       if (D != B) { D->vf183(0); if (B) B->vf182(); }
//       else if (D == A) { D->vf185(); D->vf183(1); this[0x19C] = 0; A = 0; X = R->0x424310(D);
//                          this->vf176(0x80, S(this[0x70]), S(this[0x74]), D) (vtable read before the slot stores);  D = R->0x424330(X); }
//       if (D) this[0x198] = R->0x424310(D); else this[0x198] = 0;
//   } else if (B) { B->vf182(); this[0x198] = 0; }
//   if (A) A->vf182();  this[0x19C] = 0;  this.b[0x5F0] = 0;  return EAX;
//
// EAX AT THE RETs: the original returns whatever EAX the last instruction left; traced per path:
//   * 0x424310's result (full: 0x4283E0 / 0x428370 write EAX on every path) on the first `bl` exit;
//   * otherwise the EAX after the last call or `mov al` of the path: vf182 / vf184 / vf183 results of windows A/B/D (pointers from the reference table: ANY class,
//     so each such call goes through a naked thunk that loads EAX exactly as the original has it at the call: the receiver's vtable when the original loads it into
//     EAX, else the running EAX), the C value (`mov eax,[esp+0x1c]`), (EAX & ~0xFF) | this.b[0x5F0], the vf115 result, or 0 (E == 0 / E->vf9() == 0).
//   The EAX that reaches E's first vf9 is E; the second vf9 gets E's vtable; vf115 gets D (`mov ecx,eax`).
//   Calls whose entry EAX cannot matter: this's slots 179 (0x4BD360, may return without writing EAX, but vf175 = 0x4BD670 starts with `mov eax,[g]`), 175,
//   176 (0x4BD200 starts with `mov eax,[esp+0x1C]`), 189 (0x4BDC80 starts with `mov eax,[g]`); 0x424330 (-> 0x428470 starts with `mov eax,[esp+4]`), 0x424310 (-> 0x4283E0 same).
//   ZWINDOWS has no subclasses in data/vtables_raw.json, so this's slots are those targets. EAX after 0x4BE970 (= the slot address) only reaches vf176 and is overwritten there.
// Nested pushes: `push A; push ecx; mov ecx,esp; push [this+0x74]; call 0x4BE970` builds the outer vf176 argument slots in place (0x4BE970 = `*ecx = arg`); here
// two locals are filled by 0x4BE970 and passed by value (the same 4 stack arguments reach vf176).
// Verified in the function lab (tests/lab/ZWINDOWS_vf085.cpp).
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// call [[obj]+off] with ECX = obj, EAX = eaxIn, no stack argument; returns the callee's EAX
__declspec(naked) uint32_t __stdcall W085_VC0(uint32_t /*eaxIn*/, const void* /*obj*/, uint32_t /*off*/) {
    __asm {
        mov  ecx, [esp + 8]
        mov  edx, [ecx]
        add  edx, [esp + 0Ch]
        mov  eax, [esp + 4]
        call dword ptr [edx]
        ret  0Ch
    }
}
// same with one stack argument
__declspec(naked) uint32_t __stdcall W085_VC1(uint32_t /*eaxIn*/, const void* /*obj*/, uint32_t /*off*/, uint32_t /*a*/) {
    __asm {
        push dword ptr [esp + 10h]
        mov  ecx, [esp + 0Ch]
        mov  edx, [ecx]
        add  edx, [esp + 10h]
        mov  eax, [esp + 8]
        call dword ptr [edx]
        ret  10h
    }
}
inline void* Refs() { return h2::rdp(h2::gp(0x006A8C64), 0x98); }
inline uint32_t Lookup(uint32_t ref) { return h2::callThis<uint32_t>(0x00424330, Refs(), ref); }
inline uint32_t RefOf(uint32_t obj) { return h2::callThis<uint32_t>(0x00424310, Refs(), obj); }
inline const void* P(uint32_t v) { return reinterpret_cast<const void*>(static_cast<uintptr_t>(v)); }
inline uint32_t Vt(uint32_t obj) { return h2::rd<uint32_t>(P(obj), 0); }
// vf176(arg1, S(this[0x70]), S(this[0x74]), last) with the vtable read before the two 0x4BE970 slot stores
void Notify(void* self, uint32_t arg1, uint32_t last) {
    typedef uint32_t(__fastcall * VF4)(void*, void*, uint32_t, uint32_t, uint32_t, uint32_t);
    const uint32_t* const vt = static_cast<const uint32_t*>(h2::rdp(self, 0));
    uint32_t s74 = 0, s70 = 0;
    h2::callThis<uint32_t>(0x004BE970, &s74, h2::rd<uint32_t>(self, 0x74));
    h2::callThis<uint32_t>(0x004BE970, &s70, h2::rd<uint32_t>(self, 0x70));
    reinterpret_cast<VF4>(static_cast<uintptr_t>(vt[176]))(self, nullptr, arg1, s70, s74, last);
}
} // namespace

uint32_t __fastcall ZWINDOWS_vf085(void* self, void* /*edx*/) {
    using h2::rd;
    using h2::wr;
    h2::vcall<uint32_t>(self, 179);
    uint32_t eax = h2::vcall<uint32_t>(self, 175);
    eax = (eax & 0xFFFFFF00u) | rd<uint8_t>(self, 0x5F3);
    if ((eax & 0xFFu) == 0u) return eax;
    uint32_t A = Lookup(rd<uint32_t>(self, 0x19C));
    const uint32_t B = Lookup(rd<uint32_t>(self, 0x198));
    if (A != 0u) Notify(self, 2u, A);
    const uint8_t bl = static_cast<uint8_t>(rd<uint8_t>(h2::gp(0x006A8C64), 0x80D) >> 7);
    const uint32_t C = h2::vcall<uint32_t>(self, 189);
    const uint32_t E = Lookup(C);
    uint32_t D = 0;
    wr<uint32_t>(self, 0x1CC, 0u);
    eax = E;
    if (E != 0u) {
        eax = W085_VC0(E, P(E), 0x24);
        if (eax != 0u) {
            const uint32_t d = W085_VC0(Vt(E), P(E), 0x24);
            eax = W085_VC1(d, P(d), 0x1CC, 0x80100032u);
            if ((eax & 0xFFu) != 0u) {
                eax = C;
                D = d;
                wr<uint32_t>(self, 0x1CC, C);
            }
        }
    }
    if (bl != 0) {
        if (D != 0u) {
            if (A == 0u) {
                eax = (eax & 0xFFFFFF00u) | rd<uint8_t>(self, 0x5F0);
                if ((eax & 0xFFu) == 0u) {
                    W085_VC1(eax, P(D), 0x2E0, 1u);
                    const uint32_t r = RefOf(D);
                    wr<uint32_t>(self, 0x19C, r);
                    wr<uint8_t>(self, 0x5F0, 1);
                    return r;
                }
            }
            if (A == D) eax = W085_VC1(eax, P(D), 0x2E0, 0u);
            if (B != A && A != 0u) {
                eax = W085_VC0(Vt(A), P(A), 0x2D8);
                wr<uint8_t>(self, 0x5F0, 1);
                return eax;
            }
            wr<uint8_t>(self, 0x5F0, 1);
            return eax;
        }
        if (A != 0u) eax = W085_VC0(eax, P(A), 0x2D8);
        wr<uint32_t>(self, 0x198, 0u);
        wr<uint8_t>(self, 0x5F0, 1);
        return eax;
    }
    if (D != 0u) {
        uint32_t edi = D;
        if (D != B) {
            eax = W085_VC1(Vt(D), P(D), 0x2DC, 0u);
            if (B != 0u) eax = W085_VC0(eax, P(B), 0x2D8);
        } else if (D == A) {
            eax = W085_VC0(Vt(D), P(D), 0x2E4);
            W085_VC1(eax, P(D), 0x2DC, 1u);
            wr<uint32_t>(self, 0x19C, 0u);
            A = 0u;
            const uint32_t X = RefOf(D);
            Notify(self, 0x80u, D);
            edi = Lookup(X);
            eax = edi;
        }
        if (edi != 0u) {
            eax = RefOf(edi);
            wr<uint32_t>(self, 0x198, eax);
        } else {
            wr<uint32_t>(self, 0x198, 0u);
        }
    } else if (B != 0u) {
        eax = W085_VC0(Vt(B), P(B), 0x2D8);
        wr<uint32_t>(self, 0x198, 0u);
    }
    if (A != 0u) eax = W085_VC0(eax, P(A), 0x2D8);
    wr<uint32_t>(self, 0x19C, 0u);
    wr<uint8_t>(self, 0x5F0, 0);
    return eax;
}

} // namespace h2::impl
