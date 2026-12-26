// CreateNewSuit -- 0x005275C0 -- zhitman2actions.cpp: CreateNewSuit(ZHITMAN2*). Creates a cloth bundle at the hitman's root transform through the scene's
// "ClothBundleControl", makes it dynamic, places it at its own geom's position and hands the hitman's suit geom (ref) to its "ClothBundle" part.
//
//   uint32_t CreateNewSuit(ZHITMAN2* hm);    // hm in ECX (read before written), no stack argument, plain RET: written as __thiscall / __fastcall(self, edx)
//
//   hm->vf33(&mat, &pos);                         // [vt+0x84] ZHITMAN2 (0x00658B60) slot 33 = GetRootTM 0x0043D140, RET 8 (mat: 36 bytes of frame room)
//   suit = [hm+0x1148] (read once);
//   ref  = 0x00424310(eng(), suit);               // GeomPtrToRef, __thiscall, tail jmp to 0x004283E0 RET 4; eng() = [[0x006A8C64]+0x98] (re-read)
//   com  = 0x00422270(eng());                     // GetSceneCom, __thiscall RET 0
//   h = 0; com->vf34(0x0068B374 "ClothBundleControl", &h);   // [vt+0x88] RET 8 (receiver class unknown)
//   ctl  = 0x0040D7D0(h);                         // handle -> object, ECX = the handle, RET 0
//   b    = 0x004CC1F0(ctl, &mat, &pos, ref);      // CClothBundleControl::CreateBundle, __thiscall RET 12
//   if (!b) return 0;
//   b->vf32(&mat, &pos); b->vf12();               // ZCloth family (0x00640860): slot 32 RET 8, slot 12 RET 0
//   0x005BBD20([b+8], 1); 0x005BEEF0([b+8], 1);   // MakeDynamic / SetAutoRoomAssign, __thiscall RET 4 (ECX re-read from b+8 for each)
//   b->vf48(0);                                    // RET 4
//   0x005BBFA0([b+8], 0, 0x20);                   // SetControl, __thiscall RET 8
//   g = [b+8]; pos = {[g+0x30], [g+0x34], [g+0x38]}; b->vf34(&pos);    // RET 4
//   r = b->vf58(0x0068B368 "ClothBundle");        // [vt+0xE8] RET 4
//   if (!r) return 0;
//   vt = *r; ref2 = 0x00424310(eng(), suit);      // r's vtable is read BEFORE this call
//   return vt[33](r, ref2);                        // [vt+0x84], RET 4 (see below)
//
// Receivers: r is the "ClothBundle" part returned by the bundle's slot 58, class unknown (receiver unknown slot 33): one dword is pushed and the
// original's ESP-relative epilogue (`pop ebx ; pop edi ; pop esi ; add esp,0x34 ; ret`) needs it popped by that call, so the receiver pops 1 (the
// ZGEOM-family slot 33, GetRootTM 0x0043D140 RET 8, cannot be it; the PS2 twin calls it with one argument too). The census's SPLIT-FAR chain for this
// function comes from reading that site with the ZGEOM family; with a pop of 1 every push is popped by its own call.
// EAX: 0 on both early exits (the CreateBundle result / the vf58 result), else the slot-33 result. Callee-EAX: that slot may return without writing EAX,
// so it is called through a naked thunk that enters with EAX = ref2, as the original (`push eax ; mov ecx,esi ; call [ebx+0x84]`).
// Verified in the function lab (tests/lab/CreateNewSuit.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ECX = obj, EAX = ref, push ref ; call [vt+0x84] (vt read by the caller before the GeomPtrToRef call)
__declspec(naked) uint32_t __stdcall CreateNewSuit_VCall33(void* /*obj*/, void* /*vt*/, uint32_t /*ref*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  edx, dword ptr [esp + 8]
        mov  eax, dword ptr [esp + 12]
        push eax
        call dword ptr [edx + 84h]
        ret  12
    }
}
} // namespace

uint32_t __fastcall CreateNewSuit(void* self, void* /*edx*/) {
    uint32_t pos[3];
    uint32_t mat[9];
    h2::vcall<uint32_t>(self, 33, mat, pos);
    const uint32_t suit = h2::rd<uint32_t>(self, 0x1148);
    const uint32_t ref = h2::callThis<uint32_t>(0x00424310, h2::rdp(h2::gp(0x006A8C64), 0x98), suit);
    void* com = h2::callThis<void*>(0x00422270, h2::rdp(h2::gp(0x006A8C64), 0x98));
    uint32_t h = 0;
    h2::vcall<uint32_t>(com, 34, 0x0068B374u, &h);
    void* ctl = h2::callThis<void*>(0x0040D7D0, reinterpret_cast<void*>(static_cast<uintptr_t>(h)));
    void* b = h2::callThis<void*>(0x004CC1F0, ctl, mat, pos, ref);
    if (b == nullptr) return 0;
    h2::vcall<uint32_t>(b, 32, mat, pos);
    h2::vcall<uint32_t>(b, 12);
    h2::callThis<uint32_t>(0x005BBD20, h2::rdp(b, 0x8), 1u);
    h2::callThis<uint32_t>(0x005BEEF0, h2::rdp(b, 0x8), 1u);
    h2::vcall<uint32_t>(b, 48, 0u);
    h2::callThis<uint32_t>(0x005BBFA0, h2::rdp(b, 0x8), 0u, 0x20u);
    void* g = h2::rdp(b, 0x8);
    pos[0] = h2::rd<uint32_t>(g, 0x30);
    pos[1] = h2::rd<uint32_t>(g, 0x34);
    pos[2] = h2::rd<uint32_t>(g, 0x38);
    h2::vcall<uint32_t>(b, 34, pos);
    void* r = h2::vcall<void*>(b, 58, 0x0068B368u);
    if (r == nullptr) return 0;
    void* vt = h2::rdp(r, 0);
    const uint32_t ref2 = h2::callThis<uint32_t>(0x00424310, h2::rdp(h2::gp(0x006A8C64), 0x98), suit);
    return CreateNewSuit_VCall33(r, vt, ref2);
}

} // namespace h2::impl
