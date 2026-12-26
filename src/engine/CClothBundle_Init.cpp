// CClothBundle_Init -- 0x004CB9E0 -- clothbundle.cpp: CClothBundle::Init(ZGEOM* geom, DBREAD& rd): load the bundle's parameters, look up the "ChangeClothes" action, and, unless the bundle's geometry
// hangs directly under the scene root, either make it visible or register it with the "ClothBundleControl" object and make its geometry dynamic; finally send message 0x100001 to the geometry
// referenced by [this+0x74]. Vtable slot only (data reference 0x00652C68: no direct caller).
//
//   uint32_t __thiscall CClothBundle_Init(CClothBundle* this, ZGEOM* geom /*unused*/, DBREAD* rd);   // RET 8; EAX = 0 or the result of the final virtual call
//
//   0x004CBAF0(this, rd);                                                         // LoadInit (thiscall, RET 4)
//   [this+0x7C] = [[sys+0x98]+0xAE0]->vf0(0x0068734C, 0x0068B388);              // "AllLevels_Actions", "ChangeClothes"; slot 0 = [vtbl+0], two arguments (EAX preloaded = the vtable, as the original)
//   eng = [sys+0x98];
//   if ([this+0x6E]->vf9() != [eng+0xAD8]) {                                     // slot 9 = [vtbl+0x24] of the bundle's ZGEOM: its parent (EAX preloaded = the vtable)
//       if (!BYTE [this+0x80]) 0x004CBC00(this);                                   // MakeVisible
//       else {
//           ref = 0; 0x00422270(eng)->vf34(0x0068B374, &ref);                      // GetSceneCom ; slot 34 = [vtbl+0x88]: find "ClothBundleControl" (out ref; the original keeps it in its rd argument slot)
//           ctrl = 0x0040D7D0(ref); if (!ctrl) return 0;                           // ref -> pointer
//           0x004CC110(ctrl, 0x00424310([sys+0x98], [this+0x6E]), [this+0x74]);   // AddClothBundleToList(GeomPtrToRef(geom), [this+0x74]); 0x00424310 is thiscall RET 4 (one argument)
//           [this+0x6E]->vf48(1);  0x005BBD20([[this+0x6E]+8], 0);  [this+0x6E]->vf11();    // slots 48 = [vtbl+0xC0] (one argument), 11 = [vtbl+0x2C]; MakeDynamic (thiscall RET 4)
//       }
//   }
//   p = 0x00424330([sys+0x98], [this+0x74]);                                    // GeomRefToPtr (thiscall RET 4, writes EAX on every path)
//   if (!p) return 0;
//   return p->vf115(0x100001);                                                    // slot 115 = [vtbl+0x1CC], one argument; EAX preloaded = p (callee-EAX rule)
//
// C++ with naked preload thunks for the three virtual calls whose EAX the original defines at the call (slot 0 and 9: EAX = the vtable pointer; slot 115: EAX = p). The push of [this+0x74]
// before the 0x00424310 call is the second argument of 0x004CC110 (RET 8), not a leftover. Receivers: slots 9 / 48 / 11 on the bundle's ZGEOM ([this+0x6E]); slot 0 on the engine's action
// table [eng+0xAE0] (receiver unknown slot 0, pops 2 from the pushes; as in CButton_Init); slot 34 on the scene ZCom; slot 115 on the geometry the ref names (receiver unknown slot 115, pops 1).
// The original writes its own argument slot (the `rd` slot holds `ref`; RET 8, callee pops). Global read: g_pSysInterface (0x006A8C64, pointer, re-read where the original re-reads it).
// Verified in tests/lab/CClothBundle_Init.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// obj->vf0(a, b) with EAX = obj's vtable pointer at the call (as the original's `mov eax,[ecx] ; call [eax]`).
__declspec(naked) uint32_t __fastcall CClothBundle_Init_Vf0(void* /*obj*/, void* /*edx*/, uint32_t /*a*/, uint32_t /*b*/) {
    __asm {
        mov  eax, dword ptr [ecx]
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        call dword ptr [eax]
        ret  8
    }
}
// obj->vf9() with EAX = obj's vtable pointer at the call.
__declspec(naked) uint32_t __fastcall CClothBundle_Init_Vf9(void* /*obj*/) {
    __asm {
        mov  eax, dword ptr [ecx]
        call dword ptr [eax + 24h]
        ret
    }
}
// p->vf115(a) with EAX = p and EDX = p's vtable at the call (`mov edx,[eax] ; mov ecx,eax ; call [edx+0x1CC]`).
__declspec(naked) uint32_t __fastcall CClothBundle_Init_Vf115(void* /*p*/, void* /*edx*/, uint32_t /*a*/) {
    __asm {
        mov  eax, ecx
        mov  edx, dword ptr [eax]
        push dword ptr [esp + 4]
        call dword ptr [edx + 1CCh]
        ret  4
    }
}
} // namespace

uint32_t __fastcall CClothBundle_Init(void* self, void* /*edx*/, void* /*geom*/, void* rdr) {
    using h2::rd;
    using h2::rdp;
    h2::callThis<void>(0x004CBAF0, self, rdr);
    void* const tbl = rdp(rdp(h2::gp(0x006A8C64), 0x98), 0xAE0);
    const uint32_t act = CClothBundle_Init_Vf0(tbl, nullptr, 0x0068734Cu, 0x0068B388u);
    void* const g0 = rdp(self, 0x6E);
    h2::wr<uint32_t>(self, 0x7C, act);
    void* const eng = rdp(h2::gp(0x006A8C64), 0x98);
    if (CClothBundle_Init_Vf9(g0) != rd<uint32_t>(eng, 0xAD8)) {
        if (rd<uint8_t>(self, 0x80) == 0) {
            h2::callThis<void>(0x004CBC00, self);
        } else {
            void* const scene = h2::callThis<void*>(0x00422270, eng);
            uint32_t ref = 0;
            h2::vcall<void>(scene, 34, 0x0068B374u, &ref);
            const uint32_t ctrl = h2::callThis<uint32_t>(0x0040D7D0, reinterpret_cast<void*>(static_cast<uintptr_t>(ref)));
            if (ctrl == 0) return 0;
            const uint32_t a74 = rd<uint32_t>(self, 0x74);
            void* const g1 = rdp(self, 0x6E);
            const uint32_t gref = h2::callThis<uint32_t>(0x00424310, rdp(h2::gp(0x006A8C64), 0x98), g1);
            h2::callThis<void>(0x004CC110, reinterpret_cast<void*>(static_cast<uintptr_t>(ctrl)), gref, a74);
            h2::vcall<void>(rdp(self, 0x6E), 48, 1u);
            h2::callThis<void>(0x005BBD20, rdp(rdp(self, 0x6E), 8), 0u);
            h2::vcall<void>(rdp(self, 0x6E), 11);
        }
    }
    const uint32_t a = rd<uint32_t>(self, 0x74);
    void* const p = h2::callThis<void*>(0x00424330, rdp(h2::gp(0x006A8C64), 0x98), a);
    if (!p) return 0;
    return CClothBundle_Init_Vf115(p, nullptr, 0x00100001u);
}

} // namespace h2::impl
