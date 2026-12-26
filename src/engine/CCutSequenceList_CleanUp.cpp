// CCutSequenceList_CleanUp -- 0x00492C50 -- CCutSequenceList::CleanUp() (cutsequence.cpp): ends a cut sequence. Deactivates the camera, pops every object
// of the reference table at +0x138, removes the duplicated objects listed in the table at +0x11C, clears both tables, zeroes two byte arrays of
// [+0x118] entries, gives back a borrowed geom (+0xB2) to the owner geom at +0x6E, re-enables a hidden geom (+0x9E) and finally lets the owner geom finish.
//
//   uint32_t __thiscall CCutSequenceList_CleanUp(CCutSequenceList* this);   // plain RET, no stack argument; EAX = the result of the last virtual call
//                                                                           // ([this+0x6E])->vf72(geom, word [this+0x7A], 0)
//
//   [this+0x77] (byte) = 0 ; DeactivateCamera 0x00492280(this)                                  (__thiscall, no arg, RET)
//   t1 = this+0x138: t1->vf18(&c1); while ((e = t1->vf21(&c1)) != 0) PopObject 0x004927B0(this, e); t1->vf3()   (__thiscall 1 arg RET 4)
//   t2 = this+0x11C: t2->vf18(&c2); e = t2->vf20(&c2); while (c2) { g = GeomRefToBasePtr 0x00424320(db, e); if (g) RemoveDuplicatedObject
//        0x00492980(this, g, 1); e = t2->vf20(&c2); }  ;  t2->vf3() ; t1->vf3()                  (0x00492980: __thiscall, 2 args, RET 8)
//   for (i = 0; i < [this+0x118]; ++i) { byte [[this+0xBA]+i] = 0; byte [[this+0xBE]+i] = 0; }  (the count and both pointers re-read every pass)
//   [this+0xC8] (byte) = 0
//   if ([this+0xB2]) { geom = [this+0x6E]; vt = [geom] (read BEFORE the call); ref = GeomPtrToRef(db, geom); [this+0x6E]->vt[71]([this+0xB2], word [this+0x7A], ref);
//                      [this+0xB2] = 0 }
//   if (byte [this+0xC4] && byte [this+0xCA]) { p = GeomRefToPtr(db, [this+0x9E]); if (p[0x4C] == 0) { p->vf127(1); [this+0x9E] = 0; byte [this+0xCA] = 0 } }
//                      (p is not null-checked by the original)
//   return [this+0x6E]->vf72([this+0x6E], word [this+0x7A], 0)
//
// db = [g_pSysInterface+0x98], re-read for every call. Slots: the tables are REFTAB32 members (constructor 0x005AE590 stores vtable 0x0063B438): slot 3 (+0xC)
// = 0x005ADF70 pops 0, slot 18 (+0x48) 0x005AE270, slot 20 (+0x50) 0x005AE2D0, slot 21 (+0x54) 0x005AE2F0 pop 1 each. The owner geom (ZGEOM family,
// vtable 0x006412F8): slot 71 (+0x11C) 0x0043E460 and slot 72 (+0x120) 0x0043E420 pop 3, slot 127 (+0x1FC) pops 1 in every class (only the UI class
// ZWINOBJSPRITEHOLDER differs for 71 / 72). Callee-EAX: the function's EAX is the vf72 result (entered with EAX = the geom's vtable pointer): naked preload
// thunk CCSLC_Call72. The vf21 results (loop conditions, entered with EAX = &c1) and the vf20 elements (entered with EAX = &c2) go through preload thunks too.
// The `lea reg,[this+0x138 / 0x11C] ; cmp reg,0 ; jz` null tests cannot fire for a real object: kept as tests, the compiler may drop them.
// pad 0x00492C8A (6), 0x00492CDA (6), 0x00492D2D (3): `lea ebx,[ebx]` / `lea ecx,[ecx]` loop-alignment filler, executed by the original, not reproduced.
// Global: g_pSysInterface 0x006A8C64 (pointer, unchecked). Verified in tests/lab/CCutSequenceList_CleanUp.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
void* CCSLC_Db() { return h2::rdp(h2::gp(0x006A8C64), 0x98); }
// t->vf21(cell) (+0x54) with EAX = cell at the call.
__declspec(naked) uint32_t __stdcall CCSLC_Next21(void* /*t*/, uint32_t* /*cell*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push eax
        call dword ptr [edx + 0x54]
        ret  8
    }
}
// t->vf20(cell) (+0x50) with EAX = cell at the call.
__declspec(naked) uint32_t __stdcall CCSLC_Next20(void* /*t*/, uint32_t* /*cell*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push eax
        call dword ptr [edx + 0x50]
        ret  8
    }
}
// geom->vf72(geom, w, 0) (+0x120) with EAX = the geom's vtable pointer at the call.
__declspec(naked) uint32_t __stdcall CCSLC_Call72(void* /*geom*/, uint32_t /*w*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        mov  edx, [esp + 8]
        push 0
        push edx
        push ecx
        call dword ptr [eax + 0x120]
        ret  8
    }
}
} // namespace

uint32_t __fastcall CCutSequenceList_CleanUp(void* self, void* /*edx*/) {
    uint8_t* const p = (uint8_t*)self;
    h2::wr<uint8_t>(self, 0x77, 0);
    h2::callThis<uint32_t>(0x00492280, self);

    void* const t1 = p + 0x138;
    // RefRun: the REFTAB iterator is 12 bytes (slot 18 0x005AE270 writes [it]=head [it+4]=0 [it+8]=1; docs/ENGINE_NOTES.md); the original reserves 12
    uint32_t c1[3], c2[3];
    if (t1 != nullptr) {
        h2::vcall<uint32_t>(t1, 18, c1);
        uint32_t e = CCSLC_Next21(t1, c1);
        while (e != 0) {
            h2::callThis<uint32_t>(0x004927B0, self, e);
            e = CCSLC_Next21(t1, c1);
        }
        h2::vcall<uint32_t>(t1, 3);
    }
    void* const t2 = p + 0x11C;
    if (t2 != nullptr) {
        h2::vcall<uint32_t>(t2, 18, c2);
        uint32_t e = CCSLC_Next20(t2, c2);
        while (c2[0] != 0) {
            void* const g = h2::callThis<void*>(0x00424320, CCSLC_Db(), e);
            if (g != nullptr) h2::callThis<uint32_t>(0x00492980, self, g, 1u);
            e = CCSLC_Next20(t2, c2);
        }
    }
    h2::vcall<uint32_t>(t2, 3);
    h2::vcall<uint32_t>(t1, 3);

    int32_t n = h2::rd<int32_t>(self, 0x118);
    if (n > 0) {
        int32_t i = 0;
        do {
            h2::wr<uint8_t>(h2::rdp(self, 0xBA), (uint32_t)i, 0);
            h2::wr<uint8_t>(h2::rdp(self, 0xBE), (uint32_t)i, 0);
            n = h2::rd<int32_t>(self, 0x118);
            ++i;
        } while (i < n);
    }

    const uint32_t b2 = h2::rd<uint32_t>(self, 0xB2);
    h2::wr<uint8_t>(self, 0xC8, 0);
    if (b2 != 0) {
        void* const geom = h2::rdp(self, 0x6E);
        void* const vt = h2::rdp(geom, 0);
        const uint32_t ref = h2::callThis<uint32_t>(0x00424310, CCSLC_Db(), geom);
        const uint32_t borrowed = h2::rd<uint32_t>(self, 0xB2);
        const uint32_t w = h2::rd<uint16_t>(self, 0x7A);
        void* const owner = h2::rdp(self, 0x6E);
        h2::callThis<uint32_t>(h2::rd<uint32_t>(vt, 71 * 4), owner, borrowed, w, ref);
        h2::wr<uint32_t>(self, 0xB2, 0u);
    }
    if (h2::rd<uint8_t>(self, 0xC4) != 0 && h2::rd<uint8_t>(self, 0xCA) != 0) {
        const uint32_t ref = h2::rd<uint32_t>(self, 0x9E);
        void* const q = h2::callThis<void*>(0x00424330, CCSLC_Db(), ref);
        if (h2::rd<uint32_t>(q, 0x4C) == 0) {
            h2::vcall<uint32_t>(q, 127, 1u);
            h2::wr<uint32_t>(self, 0x9E, 0u);
            h2::wr<uint8_t>(self, 0xCA, 0);
        }
    }
    void* const geom = h2::rdp(self, 0x6E);
    const uint32_t w = h2::rd<uint16_t>(self, 0x7A);
    return CCSLC_Call72(geom, w);
}

} // namespace h2::impl
