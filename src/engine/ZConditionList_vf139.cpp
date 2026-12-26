// ZConditionList vtable slot 139 -- 0x0046E9B0 -- debug-draw every entry of the list's iterator object [this+0x18]: for each entry E it builds a label text (the coordinates of
// the entry or a global default string, optionally followed by the entry's name), asks the geometry object of the entry for its position and draws the label through the engine's text
// object, creating that text object on first use.
//
//   uint32_t __thiscall ZConditionList_vf139(ZConditionList* this);            // plain RET (no stack argument); EAX = ENTRY EAX when [this+0x18] is null, else 0 (loop exit)
//
// Q = [this+0x18];  if (!Q) return <caller's EAX>;                // EAX is not written before this early `ret`: the hook stub passes it as `entryEax`
// frame (`push ebp; mov ebp,esp; and esp,-8; sub esp,0x218`; offsets from the frame base): V3 = +0x00 (3 floats), buf = +0x0C (iterator state), txt = +0x18 (0x200 bytes of text)
// Q->vf18(&buf);                                                  // [eax+0x48]
// for (E = ([this+0x18])->vf21(&buf); E; E = ([this+0x18])->vf21(&buf)) {       // [eax+0x54]; full EAX tested; [this+0x18] RE-READ before every call
//     G = 0x00424330(engine = [[0x006A8C64]+0x98], [E]);           // __thiscall (1 stack arg) GeomRefToPtr
//     if (float[E+0x10] == 0.0f && float[E+0x14] == 0.0f) strcpy(txt, (char*)0x00682EF4);       // x87 FCOMP / FNSTSW AX / `test ah,0x44; jp`: NaN counts as "not equal"; byte loop copying the NUL too
//     else { W = sysif->vf64();  W->vtable[66](W, txt, "fmt" 0x00686A18, (double)float[E+0x10], (double)float[E+0x14]); }      // cdecl, 0x1C bytes cleaned
//     if (id = [E+0x20]) {
//         O = 0x00424330(engine = [[0x006A8C64]+0x98], id);        // global and chain re-read
//         if (O) { Y = O->vf9();  name = [Y+4]; if (!name) name = 0x00684A94;  W = sysif->vf64();  W->vtable[66](W, txt, 0x00686A10, name); }       // cdecl, 4 args
//         else   { W = sysif->vf64();  W->vtable[66](W, txt, 0x006869FC); }                                                                          // cdecl, 3 args
//     }
//     V3 = {0, 0, 0};  G->vf34(&V3);                              // [eax+0x88]
//     if (T = [E+0xC]) T->vf131(&V3, txt, 0x00FFFFFF);            // [edx+0x20C]
//     else { C = [[[0x006A8C64]+0x98]+0xAD8]; [E+0xC] = C->vf140(&V3, txt, 0x00FFFFFF, 0x006869E8); }       // [edx+0x230], thiscall RET 0x10; the full EAX is STORED
// }
// return 0;                                                       // EAX == ESI == 0 on every loop exit (`mov esi,eax; test esi,esi; jz`)
//
// EAX AT THE RET: entry EAX on the null-Q path (never written), otherwise 0 exactly (the exit tests ESI = EAX). Callee-EAX audit: the results that are USED as values: vf21 (non-leaky, 3 known
// targets), 0x00424330 -> 0x00428470 (non-leaky), sysif->vf64 (the singleton's class is not in data/vtables_raw.json: assumed to write EAX fully, as ZGEOM_vf064 0x0043D980 / 0x005ADF40 do: its
// result is dereferenced at once), O->vf9 (receiver of ANY class: all known targets 0x0043EDE0 / 0x005AE0D0 non-leaky, but its result is dereferenced and EAX = ECX = O at the call, so it goes through a
// naked helper with EAX = O like the original), C->vf140 (its EAX is STORED: known targets 0x00403FE0 / 0x004070F0 are LEAKY, EAX at the call = &V3, so a naked helper preloads EAX = &V3 as the
// original; a leaky target would store a stack address, i.e. this is not a path the game takes). vf131 / vf34 / vf18 / vf66 results are dead.
// Locals the game callee gets pointers to (R2): buf (iterator state), V3 and txt live in ONE 0x218-byte frame array at the original's offsets (V3 +0, buf +0xC, txt +0x18); the lab mocks write
// the whole room behind each pointer (vf18: buf to the end of the frame, vf34: V3 to the end, the sprintf mock a text up to 0x1FF bytes).
// The x87 compare of floats and the float->double conversions for the varargs are the original's own FLD/FCOMP/FNSTSW and FLD/FSTP sequences (__asm).
// Unchecked by the lab: the real callees (all mocks), the singleton's slot 64 / 66 targets (the sprintf target 0x00686A18 etc. is mocked as a cdecl function; ECX at that call is W's vtable pointer
// in the original, ours leaves ECX undefined: a cdecl callee must not read it), the exact stack alignment (the original aligns ESP to 8 with `and esp,-8`: our frame array is 8-aligned but the
// stack below it is the compiler's), and the exact contents of the pointer temporaries the compiler keeps in the frame (none are reproduced).
// Verified in the function lab (tests/lab/ZConditionList_vf139.cpp) at FNLAB_PC=24, 53 and 64. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// The original's `fld float [p]; fcomp float [0x0063B7F0]; fnstsw ax; test ah,0x44; jp` : 1 when the `jp` is taken (value != 0.0f, or unordered), 0 when equal to 0.0f.
uint32_t ZConditionList_vf139_NotZero(const void* p) {
    uint32_t r;
    __asm {
        mov  eax, p
        fld  dword ptr [eax]
        fcomp dword ptr ds:[0063B7F0h]
        fnstsw ax
        test ah, 0x44
        jp   L_ne
        mov  r, 0
        jmp  L_done
    L_ne:
        mov  r, 1
    L_done:
    }
    return r;
}
// bits of (double)*(float*)p : FLD m32 / FSTP m64
uint64_t ZConditionList_vf139_F2D(const void* p) {
    uint64_t r;
    __asm {
        mov  eax, p
        fld  dword ptr [eax]
        fstp qword ptr [r]
    }
    return r;
}
// ECX = obj, EAX = eaxIn, call obj->vtable[byteDisp / 4]() (no stack argument, plain RET); the callee's EAX is the result as is.
__declspec(naked) uint32_t __stdcall ZConditionList_vf139_VCallEax(void* obj, uint32_t byteDisp, uint32_t eaxIn) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        add  edx, [esp + 8]
        mov  eax, [esp + 12]
        call dword ptr [edx]
        ret  12
    }
}
// obj->vtable[0x230 / 4](a, b, c, d) with ECX = obj and EAX = a (the original pushes `lea eax,[&V3]` last and calls with EAX still = &V3); the callee pops 16.
__declspec(naked) uint32_t __stdcall ZConditionList_vf139_CallC140(void* obj, void* a, void* b, uint32_t c, uint32_t d) {
    __asm {
        push dword ptr [esp + 20]       // d
        push dword ptr [esp + 20]       // c
        push dword ptr [esp + 20]       // b
        push dword ptr [esp + 20]       // a
        mov  ecx, [esp + 20]            // obj
        mov  eax, [esp]                 // eax = a
        mov  edx, [ecx]
        call dword ptr [edx + 0x230]
        ret  20
    }
}
typedef int(__cdecl* Sprintf5)(void*, void*, const void*, uint64_t, uint64_t);
typedef int(__cdecl* Sprintf4)(void*, void*, const void*, const void*);
typedef int(__cdecl* Sprintf3)(void*, void*, const void*);
inline void** ZConditionList_vf139_Vt(void* o) { return reinterpret_cast<void**>(rdp(o, 0)); }
inline void* ZConditionList_vf139_Engine() { return rdp(h2::gp(0x006A8C64), 0x98); }
inline void* ZConditionList_vf139_P(uint32_t v) { return reinterpret_cast<void*>(static_cast<uintptr_t>(v)); }
} // namespace

uint32_t __fastcall ZConditionList_vf139(void* self, uint32_t entryEax) {
    if (rdp(self, 0x18) == nullptr) return entryEax;
    alignas(8) uint8_t fr[0x218];
    uint8_t* const V3 = fr;
    uint8_t* const buf = fr + 0x0C;
    char* const txt = reinterpret_cast<char*>(fr + 0x18);
    h2::vcall<uint32_t>(rdp(self, 0x18), 18, static_cast<void*>(buf));
    uint32_t e = h2::vcall<uint32_t>(rdp(self, 0x18), 21, static_cast<void*>(buf));
    if (e == 0) return 0u;
    for (;;) {
        void* const E = ZConditionList_vf139_P(e);
        void* const G = ZConditionList_vf139_P(h2::callThis<uint32_t>(0x00424330, ZConditionList_vf139_Engine(), rd<uint32_t>(E, 0)));
        if (ZConditionList_vf139_NotZero(static_cast<uint8_t*>(E) + 0x10) == 0 && ZConditionList_vf139_NotZero(static_cast<uint8_t*>(E) + 0x14) == 0) {
            uint32_t i = 0;
            uint8_t ch;
            do {
                ch = h2::g<uint8_t>(0x00682EF4 + i);
                *reinterpret_cast<volatile uint8_t*>(txt + i) = ch;
                ++i;
            } while (ch != 0);
        } else {
            void* const W = ZConditionList_vf139_P(h2::vcall<uint32_t>(h2::gp(0x006A8C64), 64));
            void** const wvt = ZConditionList_vf139_Vt(W);
            const uint64_t d1 = ZConditionList_vf139_F2D(static_cast<uint8_t*>(E) + 0x10);
            const uint64_t d2 = ZConditionList_vf139_F2D(static_cast<uint8_t*>(E) + 0x14);
            reinterpret_cast<Sprintf5>(wvt[66])(W, txt, h2::gaddr(0x00686A18), d1, d2);
        }
        const uint32_t id = rd<uint32_t>(E, 0x20);
        if (id != 0) {
            const uint32_t o = h2::callThis<uint32_t>(0x00424330, ZConditionList_vf139_Engine(), id);
            if (o != 0) {
                const uint32_t y = ZConditionList_vf139_VCallEax(ZConditionList_vf139_P(o), 0x24, o);
                uint32_t name = rd<uint32_t>(ZConditionList_vf139_P(y), 4);
                if (name == 0) name = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x00684A94)));
                void* const W = ZConditionList_vf139_P(h2::vcall<uint32_t>(h2::gp(0x006A8C64), 64));
                void** const wvt = ZConditionList_vf139_Vt(W);
                reinterpret_cast<Sprintf4>(wvt[66])(W, txt, h2::gaddr(0x00686A10), ZConditionList_vf139_P(name));
            } else {
                void* const W = ZConditionList_vf139_P(h2::vcall<uint32_t>(h2::gp(0x006A8C64), 64));
                void** const wvt = ZConditionList_vf139_Vt(W);
                reinterpret_cast<Sprintf3>(wvt[66])(W, txt, h2::gaddr(0x006869FC));
            }
        }
        wr<uint32_t>(V3, 0, 0u);
        wr<uint32_t>(V3, 4, 0u);
        wr<uint32_t>(V3, 8, 0u);
        h2::vcall<uint32_t>(G, 34, static_cast<void*>(V3));
        const uint32_t t = rd<uint32_t>(E, 0x0C);
        if (t == 0) {
            void* const C = rdp(ZConditionList_vf139_Engine(), 0xAD8);
            const uint32_t r = ZConditionList_vf139_CallC140(C, V3, txt, 0x00FFFFFFu, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x006869E8))));
            wr<uint32_t>(E, 0x0C, r);
        } else {
            h2::vcall<uint32_t>(ZConditionList_vf139_P(t), 131, static_cast<void*>(V3), static_cast<void*>(txt), 0x00FFFFFFu);
        }
        e = h2::vcall<uint32_t>(rdp(self, 0x18), 21, static_cast<void*>(buf));
        if (e == 0) return 0u;
    }
}

} // namespace h2::impl
