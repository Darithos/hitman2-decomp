// ZHM2ScopeCamera_EnterBinocularMode -- 0x004F0D10 -- hm2scopecamera.cpp: switches the scope camera into binocular mode. With g = [0x006A8C64] (re-read before every use):
//   this->0x18A = 0;  0x004EFCC0(this) (thiscall plain RET);
//   tint = {0.075f, 0.17f, 0.85f, 0.66f} (a 16-byte local);  this->0x6E->vf136(&tint) (+0x220, one argument);
//   id = this->0x76;  this->0x15E = 0;  cam = 0x00424330(g->0x98, id) (thiscall RET 4: tail jump into 0x00428470 with ECX = eng+4);
//   if (cam) { 0x004EBB10(cam); g->0x170C->vf31(cam, 1200.0f) (+0x7C, two arguments); cam->vf141() (+0x234, no argument); 0x004EB980(cam, 0) (RET 4); 0x004EBB30(cam); byte this->0x1AB = 1; }
//   r = this->0x186->vf337() (+0x544, no argument);  if (r && g->0x189C) this->0x8A = g->0x189C->vf24(r, 0x0068C4F0) (+0x60, two arguments);
//   if (this->0x8A == 0) { byte this->0x186->0x1166 = 1; return 0; }
//   if (g->0x189C == 0) { o = this->0x186; this->0x92 = 0; byte o->0x1166 = 1; return o; }
//   this->0x92 = 0x00441300(g->0x98->0xAD8, g->0x189C->vf24(this->0x8A, 0x0068C4E4));
//   e = 0x00441300(g->0x98->0xAD8, g->0x189C->vf24(this->0x8A, 0x0068C4D4));  byte this->0x186->0x1166 = 1;  return e;
//
//   uint32_t __thiscall ZHM2ScopeCamera_EnterBinocularMode(void* this);     // plain RET, no stack argument; ECX = this read first
//   EAX AT THE RETs: 0x00441300's result (main path; 0x00441300 sets EAX itself (0 or the vf63 tail jump with EAX = g) before it can return, so the caller's EAX never leaks through it),
//   this->0x186 (no 0x189C object), 0 (this->0x8A == 0: the register that held the tested 0).
// 0x00441300 does not read ECX (it loads [g+0x189C] into ECX): it is still called like the original (ECX = g->0x98->0xAD8, one stack argument, RET 4).
// Slot 141 on cam: the receiver is the object 0x00424330 returns, a camera whose methods 0x004EBB10 / 0x004EB980 / 0x004EBB30 are called on it (hm2scopecamera.cpp code); the prep's
// ZGateLightSpot / ZOMNILIGHT pop pair is a light family that cannot reach this site; no stack argument is pushed for it (pop 0).
// Global g_pSysInterface 0x006A8C64 read nine times through h2::gp (one machine read each, in the original's order). Not an SEH function.
// Size 412 (queue). Verified in tests/lab/ZHM2ScopeCamera_EnterBinocularMode.cpp at FNLAB_PC=24 and 53.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall ZHM2ScopeCamera_EnterBinocularMode(void* self, void* /*edx*/) {
    constexpr uintptr_t G = 0x006A8C64;
    h2::wr<uint32_t>(self, 0x18A, 0);
    h2::callThis<uint32_t>(0x004EFCC0, self);
    uint32_t tint[4] = {0x3D99999Au, 0x3E2E147Bu, 0x3F59999Au, 0x3F28F5C3u};
    h2::vcall<uint32_t>(h2::rdp(self, 0x6E), 136, tint);
    const uint32_t id = h2::rd<uint32_t>(self, 0x76);
    h2::wr<uint32_t>(self, 0x15E, 0);
    void* const cam = h2::callThis<void*>(0x00424330, h2::rdp(h2::gp(G), 0x98), id);
    if (cam != nullptr) {
        h2::callThis<uint32_t>(0x004EBB10, cam);
        h2::vcall<uint32_t>(h2::rdp(h2::gp(G), 0x170C), 31, cam, 0x44960000u);
        h2::vcall<uint32_t>(cam, 141);
        h2::callThis<uint32_t>(0x004EB980, cam, 0u);
        h2::callThis<uint32_t>(0x004EBB30, cam);
        h2::wr<uint8_t>(self, 0x1AB, 1);
    }
    const uint32_t r = h2::vcall<uint32_t>(h2::rdp(self, 0x186), 337);
    if (r != 0) {
        void* const s = h2::rdp(h2::gp(G), 0x189C);
        if (s != nullptr) h2::wr<uint32_t>(self, 0x8A, h2::vcall<uint32_t>(s, 24, r, 0x0068C4F0u));
    }
    const uint32_t a = h2::rd<uint32_t>(self, 0x8A);
    if (a == 0) {
        h2::wr<uint8_t>(h2::rdp(self, 0x186), 0x1166, 1);
        return 0;
    }
    void* s = h2::rdp(h2::gp(G), 0x189C);
    if (s == nullptr) {
        void* const o = h2::rdp(self, 0x186);
        h2::wr<uint32_t>(self, 0x92, 0);
        h2::wr<uint8_t>(o, 0x1166, 1);
        return (uint32_t)(uintptr_t)o;
    }
    const uint32_t h1 = h2::vcall<uint32_t>(s, 24, a, 0x0068C4E4u);
    h2::wr<uint32_t>(self, 0x92, h2::callThis<uint32_t>(0x00441300, h2::rdp(h2::rdp(h2::gp(G), 0x98), 0xAD8), h1));
    s = h2::rdp(h2::gp(G), 0x189C);
    const uint32_t a2 = h2::rd<uint32_t>(self, 0x8A);
    const uint32_t h2v = h2::vcall<uint32_t>(s, 24, a2, 0x0068C4D4u);
    const uint32_t e = h2::callThis<uint32_t>(0x00441300, h2::rdp(h2::rdp(h2::gp(G), 0x98), 0xAD8), h2v);
    h2::wr<uint8_t>(h2::rdp(self, 0x186), 0x1166, 1);
    return e;
}

} // namespace h2::impl
