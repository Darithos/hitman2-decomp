// ZHM2ScopeCamera_EnterKeyHoleMode -- 0x004F0F60 -- hm2scopecamera.cpp: ZHM2ScopeCamera::EnterKeyHoleMode(): switch the scope camera into key-hole view: set the camera geometry's fov / flags /
// distance, give it the key-hole colour, initialise and show the binocular overlay camera (when [this+0x7E] names one), set the sound mixer state and flag the "HitmanGround" object.
// Called from FUN_004f1530 (0x004F1A87).
//
//   uint32_t __thiscall ZHM2ScopeCamera_EnterKeyHoleMode(ZHM2ScopeCamera* this);     // plain RET, no stack argument; EAX = the result of the last virtual call (slot 264 of "HitmanGround")
//
//   g = [this+0x6E] (re-read for each access): [g+0x58] = 0x3F5F66F3 (0.873f); [g+0x44] |= 2; [g+0x60] = 10.0f;
//   g->vf136(&{0.35f, 0, 0.3f, 0.85f});                                          // slot 136 = [vtbl+0x220], one argument (a 16-byte local)
//   cam = GeomRefToPtr([sys+0x98], [this+0x7E]);                                 // 0x00424330, thiscall RET 4
//   if (cam) { 0x004EBB10(cam); [sys+0x170C]->vf31(cam, 1200.0f); cam->vf141(); 0x004EB980(cam, 0); BYTE [this+0x1AB] = 1; }   // InitDistToOverlay ; slot 31 = [vtbl+0x7C] (two args);
//                                                                                // slot 141 = [vtbl+0x234] (no argument) ; HideOverlay(false) (thiscall RET 4)
//   [sys+0x1704]->vf3(0x006AEF28, 0x0068C4AC, 0);  [sys+0x1704]->vf26(0x0068C4AC);   // slots 3 = [vtbl+0x0C] (three args), 26 = [vtbl+0x68] (one arg)
//   ref = 0; GetSceneCom([sys+0x98])->vf34(0x00684EB4, &ref);                    // 0x00422270 ; slot 34 = [vtbl+0x88]: find "HitmanGround"
//   p = GeomRefToPtr([sys+0x98], ref);                                           // not checked for 0 by the original
//   r = p->vf264();  if (!(BYTE)r) BYTE [p+0x1018] = 1;  return r;              // slot 264 = [vtbl+0x420], EAX preloaded = p (callee-EAX rule)
//
// C++ with a naked preload thunk for slot 264 (EAX = p at the call, as the original's `mov esi,eax ; mov edx,[esi] ; call [edx+0x420]`). Mixed-pop candidate 0x004F0FEE slot 141
// (ZGateLightSpot 0 vs ZOMNILIGHT 1, SPLIT-FAR): not real here, the receiver is the binocular overlay CAMERA (ZHM2BinocularCamera per PS2 / InitDistToOverlay 0x004EBB10 / HideOverlay
// 0x004EB980), not a light; its slot 141 takes no argument (no push before the call, and 0x004EB980's `push 0` right after belongs to that call, RET 4). Receivers unknown: slot 31 on
// [sys+0x170C], slots 3 / 26 on [sys+0x1704], slot 136 on the camera geometry [this+0x6E], slot 264 on the "HitmanGround" geometry (pops from the pushes). The 16-byte local and the ref
// local are sized from the original's 0x14-byte frame. Global read: g_pSysInterface (0x006A8C64, pointer, re-read where the original re-reads it).
// Verified in tests/lab/ZHM2ScopeCamera_EnterKeyHoleMode.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// p->vf264() with EAX = p and EDX = p's vtable at the call.
__declspec(naked) uint32_t __fastcall ZHM2ScopeCamera_EnterKeyHoleMode_Vf264(void* /*p*/) {
    __asm {
        mov  eax, ecx
        mov  edx, dword ptr [eax]
        call dword ptr [edx + 420h]
        ret
    }
}
} // namespace

uint32_t __fastcall ZHM2ScopeCamera_EnterKeyHoleMode(void* self, void* /*edx*/) {
    using h2::rd;
    using h2::rdp;
    using h2::wr;
    wr<uint32_t>(rdp(self, 0x6E), 0x58, 0x3F5F66F3u);
    void* g = rdp(self, 0x6E);
    wr<uint32_t>(g, 0x44, rd<uint32_t>(g, 0x44) | 2u);
    wr<uint32_t>(rdp(self, 0x6E), 0x60, 0x41200000u);
    g = rdp(self, 0x6E);
    uint32_t frame[5];                                           // the original's 0x14-byte frame: [0] = ref, [1..4] = the colour
    frame[1] = 0x3EB33333u;
    frame[2] = 0;
    frame[3] = 0x3E99999Au;
    frame[4] = 0x3F59999Au;
    h2::vcall<void>(g, 136, &frame[1]);
    const uint32_t r7e = rd<uint32_t>(self, 0x7E);
    void* const cam = h2::callThis<void*>(0x00424330, rdp(h2::gp(0x006A8C64), 0x98), r7e);
    if (cam) {
        h2::callThis<void>(0x004EBB10, cam);
        h2::vcall<void>(rdp(h2::gp(0x006A8C64), 0x170C), 31, cam, 0x44960000u);
        h2::vcall<void>(cam, 141);
        h2::callThis<void>(0x004EB980, cam, 0u);
        h2::wr<uint8_t>(self, 0x1AB, 1);
    }
    h2::vcall<void>(rdp(h2::gp(0x006A8C64), 0x1704), 3, 0x006AEF28u, 0x0068C4ACu, 0u);
    h2::vcall<void>(rdp(h2::gp(0x006A8C64), 0x1704), 26, 0x0068C4ACu);
    void* const scene = h2::callThis<void*>(0x00422270, rdp(h2::gp(0x006A8C64), 0x98));
    frame[0] = 0;
    h2::vcall<void>(scene, 34, 0x00684EB4u, &frame[0]);
    void* const p = h2::callThis<void*>(0x00424330, rdp(h2::gp(0x006A8C64), 0x98), frame[0]);
    const uint32_t r = ZHM2ScopeCamera_EnterKeyHoleMode_Vf264(p);
    if (static_cast<uint8_t>(r) == 0) h2::wr<uint8_t>(p, 0x1018, 1);
    return r;
}

} // namespace h2::impl
