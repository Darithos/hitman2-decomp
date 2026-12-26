// FUN_00492980 -- 0x00492980 -- cutsequence.cpp, a CCutSequenceList method (callers: CCutSequenceList::CleanUp at 0x00492CFB and CCutSequenceList::DeactivateSequenceObjects at
// 0x00492239, both `call 0x00492980` with ECX = the list, 2 pushes): release one geom `g` of a cut sequence: drop its registration in the list's object collection, give the
// matching scene objects (same name, through _stricmp) back the transform of the sequence's IK object, notify the geom's event and deactivate the geom.
//
//   uint32_t __thiscall FUN_00492980(void* this, void* g, uint32_t flag);     // RET 8; only the low byte of `flag` is read; the function WRITES ITS OWN ARGUMENT SLOT `flag`
//
//   ev = [g+0x54];                                                                      // the geom's first event (a chain through +0xC, the type id at +0x23)
//   if (ev && [[ev+0xC]+0x23] == 0x80000D) {
//       ref = GeomPtrToRef([sys+0x98], g) (0x00424300, RET 4); coll = this+0x11C (embedded object, never null: `test esi,esi` only for this = -0x11C);
//       coll->vf18(&pos); for (e = coll->vf21(&pos); e && [e] != ref; e = coll->vf21(&pos)) ;      // +0x48 / +0x54, 1 arg each
//       if (e && ![e+0x10]) { o = GeomRefToPtr([sys+0x98], [e+0xC]) (0x00424320, RET 4); if (o) ZBaseGeom::0x005BB160(o); } }
//   if (!(uint8_t)flag) return (EAX of the block above & 0xFFFFFF00) | 0;                // `mov al,[esp+0x54]`: only AL replaced
//   if (0x005BDB40(g, 0x200015) /*AL*/) {                                               // the geom has an event of type 0x200015
//       ref = GeomPtrToRef(...g); coll->vf18(&pos); for (e = coll->vf21(&pos); ; e = coll->vf21(&pos)) { if (!e) return 0; if ([e] == ref) break; }
//       return [e+4] ? [g+0x54]->vf133() : [g+0x54]->vf132();                            // +0x214 / +0x210, no argument; their EAX is returned
//   }
//   if ((info = [this+0x154]) && [info+0x18]) {                                          // walk the sequence's object list
//       [[this+0x154]+0x18]->vf18(&pos); h = [[this+0x154]+0x18]->vf20(&pos);           // +0x48 / +0x50, 1 arg each; the list re-read before every call
//       while (pos) { o = GeomRefToPtr([sys+0x98], h);
//           if (o && _stricmp(name(g), name(o)) == 0) {                                  // name = 0x005BDED0 (thiscall, 0 args); _stricmp 0x00619070 cdecl (2 args)
//               0x005BC210(o, 0); s1 = 0x00490AC0([o+0x54]); s2 = 0x00490AC0([g+0x54]);   // 0x00490AC0: RET 4, ECX = this passed but unread; returns an IsA(0x200027) ZIKLNKOBJ or 0
//               if (s1 && s2) { s2->vf9()->vf33(&A, &B); s1->vf211(&A, &B); s1->vf172(s2); s1->vf48(0); } }   // A = 36-byte matrix, B = 12-byte vector (frame locals)
//           h = [[this+0x154]+0x18]->vf20(&pos); } }
//   if (0x005BDB40(g, 0x400003) && GeomPtrToRef([sys+0x98], g) == [this+0xAE]) 0x00492280(this);
//   (uint8_t)flag = 1; if ([g+0x54]) { [g+0x54]->vf70((uint16_t)[this+0x92], &flag, 0); if (!(uint8_t)flag) return (vf70's EAX & 0xFFFFFF00); }
//   0x005BA620(g); return 0x005BDA30(g) (cdecl, 1 arg);
//
// EAX at the RET: partial (AL = the flag byte) over the first block's last value ([g+0x54], [[g+0x54]+0xC], ref, the found element, 0, the GeomRefToPtr / 0x005BB160 result);
// 0 (no element found); the vf133 / vf132 result; vf70's EAX with AL = 0; the 0x005BDA30 result.
// Callee-EAX (naked preload thunks below, the lab mocks are naked pass-throughs): coll->vf21 / list->vf20 (EAX = &pos at the call), [g+0x54]->vf133 (EAX = the element e),
// vf132 (EAX = the vtable pointer), vf70 (EAX = the zero-extended word), s2->vf9 (EAX = s2; its result is the receiver of vf33). Direct callees that write all of EAX on every
// path: 0x00424300 / 0x00424320 (`mov ecx,[ecx+4] ; jmp 0x00428370 / 0x00428400`, RET 4), 0x005BB160 (its 4th instruction loads EAX), 0x005BDB40 (AL only: only AL is tested),
// 0x005BDED0, 0x00619070, 0x00490AC0, 0x005BDA30 (loads EAX from its argument first).
// Pop counts: the direct callees' RET n; slot 211 (+0x34C) on s1: 2 pops for the receiver family (0x00490AC0 returns only IsA(0x200027) = ZIKLNKOBJ objects; ZActor / ZPlayer /
// ZHITMAN2 slot 211 RET 8, ZIKLNKOBJ / ZCTRLIKLNKOBJ / ZLNKWHANDS 0x0047F460 forwards to vf9()->vf32, RET 8 for the geom classes; the audit's ZScrollArea / ZScrollbar pair cannot
// reach this site); slot 172 (+0x2B0) 1, slot 48 (+0xC0) 1, slot 9 (+0x24) 0, slot 33 (+0x84) 2 (the ZGEOM family); slots 18 / 20 / 21 of the collection / list 1 each (the same
// slots as CCutSequenceList_FindDuplicateObject / _DeactivateSequenceObjects); slots 132 / 133 / 70 of the event [g+0x54] (event classes, no vtable in data/vtables_raw.json): 0 / 0 / 3
// from the pushes (no push before 132 / 133, three before 70; every push popped by its call, no leftover push).
// Frame: `sub esp,0x3C` = pos (+0x00, 12 bytes of room), B (+0x0C, 12 bytes), A (+0x18, 36 bytes): the same layout here (R2).
// pad 0x004929DE / 0x00492A7E / 0x00492B0E (2 bytes each, `mov edi,edi`, executed on the fall-through into the loops): not reproduced (no effect).
// Global: g_pSysInterface 0x006A8C64 (pointer, re-read before every GeomPtrToRef / GeomRefToPtr). Verified in tests/lab/FUN_00492980.cpp. Not hooked.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// obj->[vt+off]() with EAX = eaxIn at entry (ECX = obj); EBX preserved.
__declspec(naked) uint32_t __fastcall FUN_00492980_V0Eax(const void* /*obj*/, uint32_t /*eaxIn*/, uint32_t /*off*/) {
    __asm {
        push ebx
        mov  ebx, dword ptr [ecx]
        add  ebx, dword ptr [esp + 8]
        mov  eax, edx
        call dword ptr [ebx]
        pop  ebx
        ret  4
    }
}
// obj->[vt+off](a1) with EAX = eaxIn at entry.
__declspec(naked) uint32_t __fastcall FUN_00492980_V1Eax(const void* /*obj*/, uint32_t /*eaxIn*/, uint32_t /*off*/, uint32_t /*a1*/) {
    __asm {
        push ebx
        mov  ebx, dword ptr [ecx]
        add  ebx, dword ptr [esp + 8]
        push dword ptr [esp + 12]
        mov  eax, edx
        call dword ptr [ebx]
        pop  ebx
        ret  8
    }
}
// obj->[vt+off](a1, a2, a3) with EAX = eaxIn at entry.
__declspec(naked) uint32_t __fastcall FUN_00492980_V3Eax(const void* /*obj*/, uint32_t /*eaxIn*/, uint32_t /*off*/, uint32_t /*a1*/, uint32_t /*a2*/, uint32_t /*a3*/) {
    __asm {
        push ebx
        mov  ebx, dword ptr [ecx]
        add  ebx, dword ptr [esp + 8]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        mov  eax, edx
        call dword ptr [ebx]
        pop  ebx
        ret  16
    }
}
inline uint32_t FUN_00492980_u(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline void* FUN_00492980_p(uint32_t v) { return reinterpret_cast<void*>(static_cast<uintptr_t>(v)); }
} // namespace

uint32_t __fastcall FUN_00492980(void* self, void* /*edx*/, void* g, uint32_t flag) {
    alignas(4) uint8_t frame[0x3C];                       // the original's `sub esp,0x3C`: pos +0x00, B +0x0C, A +0x18
    uint8_t* const pos = frame;
    uint8_t* const B = frame + 0x0C;
    uint8_t* const A = frame + 0x18;
    const uint32_t posU = FUN_00492980_u(pos);
    uint8_t* const coll = static_cast<uint8_t*>(self) + 0x11C;

    uint32_t eax = h2::rd<uint32_t>(g, 0x54);
    if (eax != 0) {
        eax = h2::rd<uint32_t>(FUN_00492980_p(eax), 0xC);
        if (h2::rd<uint32_t>(FUN_00492980_p(eax), 0x23) == 0x80000Du) {
            const uint32_t ref = h2::callThis<uint32_t>(0x00424300, h2::rdp(h2::gp(0x006A8C64), 0x98), g);
            eax = ref;
            if (coll != nullptr) {
                h2::vcall<uint32_t>(coll, 18, pos);
                uint32_t e = FUN_00492980_V1Eax(coll, posU, 21 * 4, posU);
                while (e != 0 && h2::rd<uint32_t>(FUN_00492980_p(e), 0) != ref) e = FUN_00492980_V1Eax(coll, posU, 21 * 4, posU);
                eax = e;
                if (e != 0 && h2::rd<uint32_t>(FUN_00492980_p(e), 0x10) == 0) {
                    const uint32_t h = h2::rd<uint32_t>(FUN_00492980_p(e), 0xC);
                    eax = h2::callThis<uint32_t>(0x00424320, h2::rdp(h2::gp(0x006A8C64), 0x98), h);
                    if (eax != 0) eax = h2::callThis<uint32_t>(0x005BB160, FUN_00492980_p(eax));
                }
            }
        }
    }
    const uint8_t fb = *reinterpret_cast<const uint8_t*>(&flag);
    if (fb == 0) return eax & 0xFFFFFF00u;

    if (static_cast<uint8_t>(h2::callThis<uint32_t>(0x005BDB40, g, 0x200015u)) != 0) {
        const uint32_t ref = h2::callThis<uint32_t>(0x00424300, h2::rdp(h2::gp(0x006A8C64), 0x98), g);
        if (coll == nullptr) return ref;
        h2::vcall<uint32_t>(coll, 18, pos);
        uint32_t e = FUN_00492980_V1Eax(coll, posU, 21 * 4, posU);
        for (;;) {
            if (e == 0) return 0u;
            if (h2::rd<uint32_t>(FUN_00492980_p(e), 0) == ref) break;
            e = FUN_00492980_V1Eax(coll, posU, 21 * 4, posU);
        }
        const uint32_t e4 = h2::rd<uint32_t>(FUN_00492980_p(e), 4);
        void* const ev = h2::rdp(g, 0x54);
        if (e4 != 0) return FUN_00492980_V0Eax(ev, e, 133 * 4);
        return FUN_00492980_V0Eax(ev, h2::rd<uint32_t>(ev, 0), 132 * 4);
    }

    void* const info = h2::rdp(self, 0x154);
    if (info != nullptr && h2::rdp(info, 0x18) != nullptr) {
        h2::vcall<uint32_t>(h2::rdp(info, 0x18), 18, pos);
        uint32_t h = FUN_00492980_V1Eax(h2::rdp(h2::rdp(self, 0x154), 0x18), posU, 20 * 4, posU);
        while (h2::rd<uint32_t>(pos, 0) != 0) {
            void* const o = FUN_00492980_p(h2::callThis<uint32_t>(0x00424320, h2::rdp(h2::gp(0x006A8C64), 0x98), h));
            if (o != nullptr) {
                const uint32_t n1 = h2::callThis<uint32_t>(0x005BDED0, o);
                const uint32_t n2 = h2::callThis<uint32_t>(0x005BDED0, g);
                if (h2::callCdecl<uint32_t>(0x00619070, n2, n1) == 0) {
                    h2::callThis<uint32_t>(0x005BC210, o, 0u);
                    void* const s1 = FUN_00492980_p(h2::callThis<uint32_t>(0x00490AC0, self, h2::rd<uint32_t>(o, 0x54)));
                    void* const s2 = FUN_00492980_p(h2::callThis<uint32_t>(0x00490AC0, self, h2::rd<uint32_t>(g, 0x54)));
                    if (s1 != nullptr && s2 != nullptr) {
                        void* const gg = FUN_00492980_p(FUN_00492980_V0Eax(s2, FUN_00492980_u(s2), 9 * 4));
                        h2::vcall<uint32_t>(gg, 33, A, B);
                        h2::vcall<uint32_t>(s1, 211, A, B);
                        h2::vcall<uint32_t>(s1, 172, s2);
                        h2::vcall<uint32_t>(s1, 48, 0u);
                    }
                }
            }
            h = FUN_00492980_V1Eax(h2::rdp(h2::rdp(self, 0x154), 0x18), posU, 20 * 4, posU);
        }
    }

    if (static_cast<uint8_t>(h2::callThis<uint32_t>(0x005BDB40, g, 0x400003u)) != 0) {
        if (h2::callThis<uint32_t>(0x00424300, h2::rdp(h2::gp(0x006A8C64), 0x98), g) == h2::rd<uint32_t>(self, 0xAE))
            h2::callThis<uint32_t>(0x00492280, self);
    }
    void* const ev = h2::rdp(g, 0x54);
    *reinterpret_cast<uint8_t*>(&flag) = 1;                // writes own arg slot (byte)
    if (ev != nullptr) {
        const uint32_t msg = h2::rd<uint16_t>(self, 0x92);
        const uint32_t r = FUN_00492980_V3Eax(ev, msg, 70 * 4, msg, FUN_00492980_u(&flag), 0u);
        const uint8_t b = *reinterpret_cast<volatile uint8_t*>(&flag);
        if (b == 0) return r & 0xFFFFFF00u;
    }
    h2::callThis<uint32_t>(0x005BA620, g);
    return h2::callCdecl<uint32_t>(0x005BDA30, g);
}

} // namespace h2::impl
