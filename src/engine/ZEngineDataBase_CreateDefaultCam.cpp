// ZEngineDataBase::CreateDefaultCam -- 0x0041F1C0 -- create (or take) a camera object and configure it as the default camera.
//
//   ZCAMERA* __thiscall CreateDefaultCam(ZEngineDataBase* this, ZCAMERA* cam);     // RET 4; `this` is not used (ECX is overwritten); EAX = the camera (full EAX)
//
// if (cam == 0) {
//     sys = [0x006A8C64];  fac = sys->0x98->0xAD8;               // g_pSysInterface (global POINTER, used unchecked) -> engine -> object
//     cam = fac.vf158(0x006845C4, 0x006845D0 /*ADDRESSES of global strings*/, 0 /*the old cam*/, 1);     // vtable +0x278, __thiscall, 4 stack args
// }
// cam.vf60(0x006845AC /*ADDRESS of a global string*/, -1);       // vtable +0xF0, __thiscall, 2 stack args
// cam->0x44 |= 0x10000;
// float v[3] = { 0.0f, 50.0f, -200.0f };                         // 12 bytes = the whole frame the original reserves (sub esp,0xC); bit patterns 0, 0x42480000, 0xC3480000
// cam.vf29(v);                                                   // vtable +0x74, __thiscall, 1 stack arg
// sys = [0x006A8C64];  edx = sys->0x84;  ecx = cam->0x08;        // the global is read AFTER the vf29 call
// cam->0x68 = edx;  cam->0x48 = 0x40000000;
// 0x005BBFA0(ecx, 0x00800000, 0);                                // __thiscall, 2 stack args (RET 8); result ignored
// return cam;                                                    // mov eax,esi
// Global read: 0x006A8C64 (pointer, once or twice). Verified in the function lab (tests/lab/ZEngineDataBase_CreateDefaultCam.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
}

void* __fastcall ZEngineDataBase_CreateDefaultCam(void* /*self*/, void* /*edx*/, void* cam) {
    if (cam == nullptr) {
        const void* const sys = h2::gp(0x006A8C64);
        const void* const fac = h2::rdp(h2::rdp(sys, 0x98), 0xAD8);
        cam = h2::vcall<void*>(fac, 158, ptrBits(h2::gaddr(0x006845C4)), ptrBits(h2::gaddr(0x006845D0)), ptrBits(cam), 1u);
    }
    h2::vcall<uint32_t>(cam, 60, ptrBits(h2::gaddr(0x006845AC)), 0xFFFFFFFFu);
    h2::wr<uint32_t>(cam, 0x44, h2::rd<uint32_t>(cam, 0x44) | 0x10000u);
    uint32_t v[3] = {0u, 0x42480000u, 0xC3480000u};
    h2::vcall<uint32_t>(cam, 29, v);
    const void* const sys2 = h2::gp(0x006A8C64);
    const uint32_t edx = h2::rd<uint32_t>(sys2, 0x84);
    const void* const ecx = h2::rdp(cam, 0x08);
    h2::wr<uint32_t>(cam, 0x68, edx);
    h2::wr<uint32_t>(cam, 0x48, 0x40000000u);
    h2::callThis<uint32_t>(0x005BBFA0, ecx, 0x00800000u, 0u);
    return cam;
}

} // namespace h2::impl
