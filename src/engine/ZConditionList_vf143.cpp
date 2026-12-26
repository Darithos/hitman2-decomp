// ZConditionList vtable slot 143 -- 0x0046C4D0 -- step through the record array built by vf140 (mode [0x30] != 0): advance the global cursor g_6AB8A0 (when the
// trigger at sys[0x1704].vf14("...", 0) fires or [0x34] is set); at the end of the array stop (release the handle g_6AB86C); otherwise take the world position of the
// reference record [0x2C] and, in mode 1, release the 12 handles/objects of the global tables g_6AB83C / g_6AB870 first; then, unless the cursor record is the same reference,
// a skipped name or flagged, compute a vector pair for the cursor's geometry and replace the handle g_6AB86C by sys[0x98][0xAD8].vf129(&V1, &V3, 0x99EE22).
//
//   uint32_t __thiscall ZConditionList_vf143(ZConditionList* this);          // plain RET; EAX: see below
//   E = sys[0x98] -> [+0xAD8] (re-read from g_pSysInterface for every call);  [0x28] -> array {data, cap, count} of record pointers (record +0x90 = geometry reference)
//
//   if (![0x30]) return 0;
//   old = g_6AB8A0;  if ((sys[0x1704].vf14(&g_68694C, 0) & 0xFF) || [0x34]) ++g_6AB8A0;   (EAX = sys at that call)
//   if (g_6AB8A0 == old) return old;
//   a = [0x28];
//   if (g_6AB8A0 == a->count) { [0x34] = 0; [0x30] = 0; g_6AB8A0 = 0; return E.vf131(g_6AB86C) (EAX = g_6AB86C at the call), then g_6AB86C = 0; }
//   i = [0x2C];  if (!(i < a->count)) ASSERT;  rec = a->data[i];  ref = rec[0x90];
//   r = callThis(0x00424320, sys[0x98], ref);  V1 = 0; callThis(0x005BD700, r, &V1);  callThis(0x005BD0E0, r, &M, &V1);
//   if ([0x30] == 1) { for (k = 0; k < 12; ++k) { rec[4 + 12k] = 0;  if (h = g_6AB83C[k]) { E.vf131(h); o = g_6AB870[k]; g_6AB83C[k] = 0; if (o) o.vf127(1); g_6AB870[k] = 0; } }
//                      g_6AB8A0 = 0;  [0x30] = 2; }
//   a = [0x28];  j = g_6AB8A0;  if (!(j < a->count)) ASSERT;  v = a->data[j][0x90];
//   if (v == ref) return v;
//   r2 = callThis(0x00424320, sys[0x98], v);  if (!r2) return 0;
//   if (h = fastcall 0x005B22E0(callThis(0x005BDED0, r2), &g_6869C4)) return h;
//   if ((b = callThis(0x005BDB40, r2, 0x100001)) & 0xFF) return b;   if (r2 == r) return b;
//   V2 = 0; callThis(0x005BD700, r2, &V2); callThis(0x005BD5D0, r, &V2);  V3 = 0; callThis(0x005BD700, r2, &V3);
//   if (g_6AB86C) E.vf131(g_6AB86C);
//   return g_6AB86C = E.vf129(&V1, &V3, 0x99EE22);                           (EAX = &V1 at the call)
//   ASSERT = { if (g_6A8C88) g_6A8C88(); else int3; }  then continue with the out-of-range index, as the original.
//
// EAX AT THE RETs (callee-EAX rule): 0; the old cursor; E.vf131's EAX (a virtual call on an unknown class: called through a naked thunk with EAX = the handle like the original);
// the loaded reference; 0x005B22E0's result (strstr: full EAX); 0x005BDB40's EAX (its first instruction loads all of EAX, then sets AL); E.vf129's EAX (thunk with EAX = &V1).
// The vf14 trigger only has its AL tested; it is called with EAX = g_pSysInterface like the original. Every E.vf131 call goes through the same EAX thunk.
// Not reproduced: nothing else (no exception frame here). Frame (R2): `sub esp,0x4C`, mirrored by Frame below.
// Verified in the function lab (tests/lab/ZConditionList_vf143.cpp). Not hooked into the game.
#include <intrin.h>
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
inline void* P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }

struct ZConditionList_vf143_Frame {     // offsets: the original's esp after `push esi`
    uint32_t ref;                       // 0x0C
    uint32_t V1[3];                     // 0x10
    uint32_t V3[3];                     // 0x1C
    uint32_t V2[3];                     // 0x28
    uint32_t M[9];                      // 0x34 .. 0x58
};
static_assert(sizeof(ZConditionList_vf143_Frame) == 0x4C, "the original's frame");

// push args ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- virtual __thiscall callees of unknown classes that may leave EAX untouched
__declspec(naked) uint32_t __stdcall ZConditionList_vf143_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
__declspec(naked) uint32_t __stdcall ZConditionList_vf143_CallEax2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a, uint32_t b) {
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
__declspec(naked) uint32_t __stdcall ZConditionList_vf143_CallEax3(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a, uint32_t b, uint32_t c) {
    __asm {
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        mov  edx, [esp + 16]
        mov  ecx, [esp + 20]
        mov  eax, [esp + 24]
        call edx
        ret  24
    }
}
inline uintptr_t Slot(const void* obj, unsigned s) { return static_cast<uintptr_t>(rd<uint32_t>(rdp(obj, 0), 4 * s)); }
// E = g_pSysInterface->[0x98]->[0xAD8]
inline void* Eobj() { return rdp(rdp(h2::gp(0x006A8C64), 0x98), 0xAD8); }
void ZConditionList_vf143_Assert() {
    const uint32_t hook = h2::g<uint32_t>(0x006A8C88);
    if (hook != 0) reinterpret_cast<void(__cdecl*)()>(static_cast<uintptr_t>(hook))();
    else __debugbreak();
}
} // namespace

uint32_t __fastcall ZConditionList_vf143(void* self, void* /*edx*/) {
    if (rd<uint32_t>(self, 0x30) == 0) return 0u;
    ZConditionList_vf143_Frame f;
    void* const sys = h2::gp(0x006A8C64);
    void* const trig = rdp(sys, 0x1704);
    const uintptr_t fn14 = Slot(trig, 14);
    const uint32_t old = h2::g<uint32_t>(0x006AB8A0);
    const uint32_t t = ZConditionList_vf143_CallEax2(fn14, A(trig), A(sys), A(h2::gaddr(0x0068694C)), 0u);
    if ((t & 0xFFu) != 0 || rd<uint32_t>(self, 0x34) != 0) h2::gset<uint32_t>(0x006AB8A0, h2::g<uint32_t>(0x006AB8A0) + 1u);
    const uint32_t cur = h2::g<uint32_t>(0x006AB8A0);
    if (cur == old) return cur;
    void* a = rdp(self, 0x28);
    if (cur == rd<uint32_t>(a, 8)) {
        wr<uint32_t>(self, 0x34, 0u);
        wr<uint32_t>(self, 0x30, 0u);
        void* const sys2 = h2::gp(0x006A8C64);
        h2::gset<uint32_t>(0x006AB8A0, 0u);
        void* const e = rdp(rdp(sys2, 0x98), 0xAD8);
        const uint32_t h = h2::g<uint32_t>(0x006AB86C);
        const uint32_t r = ZConditionList_vf143_CallEax1(Slot(e, 131), A(e), h, h);
        h2::gset<uint32_t>(0x006AB86C, 0u);
        return r;
    }
    const uint32_t cnt = rd<uint32_t>(a, 8);
    const uint32_t i = rd<uint32_t>(self, 0x2C);
    if (!(i < cnt)) ZConditionList_vf143_Assert();
    uint8_t* const rec = static_cast<uint8_t*>(rdp(rdp(a, 0), 4 * i));
    const uint32_t ref = rd<uint32_t>(rec, 0x90);
    f.ref = ref;
    const uint32_t r = h2::callThis<uint32_t>(0x00424320, rdp(h2::gp(0x006A8C64), 0x98), ref);
    f.V1[0] = 0; f.V1[1] = 0; f.V1[2] = 0;
    h2::callThis<uint32_t>(0x005BD700, P(r), f.V1);
    h2::callThis<uint32_t>(0x005BD0E0, P(r), f.M, f.V1);
    if (rd<uint32_t>(self, 0x30) == 1u) {
        uint8_t* p = rec + 4;
        for (uint32_t k = 0; k < 0x30; k += 4) {
            wr<uint32_t>(p, 0, 0u);
            const uint32_t h = h2::g<uint32_t>(0x006AB83C + k);
            if (h != 0) {
                void* const e = Eobj();
                ZConditionList_vf143_CallEax1(Slot(e, 131), A(e), h, h);
                void* const o = P(h2::g<uint32_t>(0x006AB870 + k));
                h2::gset<uint32_t>(0x006AB83C + k, 0u);
                if (o != nullptr) h2::vcall<uint32_t>(o, 127, 1u);
                h2::gset<uint32_t>(0x006AB870 + k, 0u);
            }
            p += 12;
        }
        h2::gset<uint32_t>(0x006AB8A0, 0u);
        wr<uint32_t>(self, 0x30, 2u);
    }
    a = rdp(self, 0x28);
    const uint32_t j = h2::g<uint32_t>(0x006AB8A0);
    if (!(j < rd<uint32_t>(a, 8))) ZConditionList_vf143_Assert();
    const uint32_t v = rd<uint32_t>(rdp(rdp(a, 0), 4 * j), 0x90);
    if (v == f.ref) return v;
    const uint32_t r2 = h2::callThis<uint32_t>(0x00424320, rdp(h2::gp(0x006A8C64), 0x98), v);
    if (r2 == 0) return 0u;
    const uint32_t name = h2::callThis<uint32_t>(0x005BDED0, P(r2));
    const uint32_t hit = reinterpret_cast<uint32_t(__fastcall*)(uint32_t, const void*)>(h2::resolveCall(0x005B22E0))(name, h2::gaddr(0x006869C4));
    if (hit != 0) return hit;
    const uint32_t b = h2::callThis<uint32_t>(0x005BDB40, P(r2), 0x100001u);
    if ((b & 0xFFu) != 0) return b;
    if (r2 == r) return b;
    f.V2[0] = 0; f.V2[1] = 0; f.V2[2] = 0;
    h2::callThis<uint32_t>(0x005BD700, P(r2), f.V2);
    h2::callThis<uint32_t>(0x005BD5D0, P(r), f.V2);
    f.V3[0] = 0; f.V3[1] = 0; f.V3[2] = 0;
    h2::callThis<uint32_t>(0x005BD700, P(r2), f.V3);
    const uint32_t h = h2::g<uint32_t>(0x006AB86C);
    if (h != 0) {
        void* const e = Eobj();
        ZConditionList_vf143_CallEax1(Slot(e, 131), A(e), h, h);
    }
    void* const e = Eobj();
    const uint32_t res = ZConditionList_vf143_CallEax3(Slot(e, 129), A(e), A(f.V1), A(f.V1), A(f.V3), 0x99EE22u);
    h2::gset<uint32_t>(0x006AB86C, res);
    return res;
}

} // namespace h2::impl
