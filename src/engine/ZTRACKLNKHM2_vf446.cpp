// ZTRACKLNKHM2 vtable slot 446 -- 0x0050D2D0 -- look up a scene object by a name handle and push (or pull back) an offset on its track, remembering the state in this+0x72/0x73.
//
//   uint32_t __thiscall ZTRACKLNKHM2_vf446(ZTRACKLNKHM2* this);        // plain RET; EAX see below
//
// scene = callThis(0x00422270, [g_pSysInterface+0x98]);                // GetSceneCom: eax = ecx+0x1C4B (plain LEA)
// A = 0;  scene.vf34(0x00684EB4 /*address of a .data name*/, &A);       // slot 34 (0x88): fills the handle A
// obj = callThis(0x00424330, [g_pSysInterface+0x98] /*global RE-READ*/, A);       // GeomRefToPtr (tail-jumps to 0x428470, RET 4, full EAX; 0 = not found)
// if (obj == 0) return 0;                                              // EAX = EDI = 0
// callThis(0x005BCC50, obj->0x8, &V);  obj.vf34(&V);  P = [this+0x6E];  P.vf36(&V);  P = [this+0x6E] (re-read);  al = P.vf91(&V, -10.0f) (only AL tested)
// if (al) { if (this[0x72] == 0 && this[0x73] != 0) goto done;  this[0x73] = 1;  d = {this+0x74, this+0x78, this+0x7C};  call }
// else   { if (this[0x73] == 0) goto done;  this[0x73] = 0;  d = {-this+0x74, -this+0x78, -this+0x7C} (FLD/FCHS/FSTP: x87);  call }
// call:  callThis(0x00503A80, [obj + 0x125F], d.x, d.y, d.z);          // RET 12, adds d to the vec3 at +0x20 of that object
// done:  this[0x72] = 0;
// Frame (the original: sub esp,0x10): A (1 dword) at the bottom, V (3 floats) above it, directly under the return address; one 4-dword array here.
//
// EAX AT THE RET (partial-EAX paths, the full 32 bits are compared):
//   obj == 0 -> 0.   Otherwise EAX = r (the vf91 result) with its low byte replaced by the LAST byte loaded into AL: this[0x72] / this[0x73] (`mov al,[esi+0x72]`, `mov al,[esi+0x73]`);
//   then, when 0x00503A80 is called, it does NOT write EAX (FPU-only, plain stack args), so the EAX at the call is returned: on the "al != 0" path `mov eax,[esi+0x74]` (the whole dword) just before the call,
//   on the "al == 0" path r-with-this[0x73]-in-AL. The call therefore goes through a naked thunk that preloads ECX and EAX (CallThisEax3).
//   LIMIT: vf91 (slot 0x16C, receiver loaded from this+0x6E: any class) is assumed to write all of EAX (a plain vcall); if a target left EAX untouched the original would return the EAX at the call (a stack address).
// Verified in the function lab (tests/lab/ZTRACKLNKHM2_vf446.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uint32_t ptrBits446(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
// mov edx, fn ; mov ecx, ecxv ; push c,b,a ; mov eax, eaxIn ; call edx   -- an original __thiscall callee with 3 stack args (RET 12) that may leave EAX untouched.
__declspec(naked) uint32_t __stdcall CallThisEax3(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a, uint32_t b, uint32_t c) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        mov  eax, [esp + 24]
        call edx
        ret  24
    }
}
} // namespace

uint32_t __fastcall ZTRACKLNKHM2_vf446(void* self, void* /*edx*/) {
    uint32_t fr[4];                                         // fr[0] = A, fr[1..3] = V (the original's 0x10-byte frame)
    volatile uint32_t* const frv = fr;
    void* const sys1 = h2::gp(0x006A8C64);
    void* const scene = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x00422270, h2::rdp(sys1, 0x98))));
    frv[0] = 0;
    h2::vcall<uint32_t>(scene, 34, ptrBits446(h2::gaddr(0x00684EB4)), ptrBits446(fr));
    const uint32_t A = frv[0];
    void* const sys2 = h2::gp(0x006A8C64);
    const uint32_t objBits = h2::callThis<uint32_t>(0x00424330, h2::rdp(sys2, 0x98), A);
    if (objBits == 0u) return 0u;
    void* const obj = reinterpret_cast<void*>(static_cast<uintptr_t>(objBits));
    uint32_t* const V = &fr[1];
    h2::callThis<uint32_t>(0x005BCC50, h2::rdp(obj, 0x8), ptrBits446(V));
    h2::vcall<uint32_t>(obj, 34, ptrBits446(V));
    h2::vcall<uint32_t>(h2::rdp(self, 0x6E), 36, ptrBits446(V));
    const uint32_t r = h2::vcall<uint32_t>(h2::rdp(self, 0x6E), 91, ptrBits446(V), 0xC1200000u);
    uint32_t eax;
    uint32_t x, y, z;
    if ((r & 0xFFu) != 0u) {
        uint32_t al = h2::rd<uint8_t>(self, 0x72);
        eax = (r & 0xFFFFFF00u) | al;
        if (al == 0u) {
            al = h2::rd<uint8_t>(self, 0x73);
            eax = (r & 0xFFFFFF00u) | al;
            if (al != 0u) { h2::wr<uint8_t>(self, 0x72, 0); return eax; }
        }
        z = h2::rd<uint32_t>(self, 0x7C);
        y = h2::rd<uint32_t>(self, 0x78);
        eax = h2::rd<uint32_t>(self, 0x74);
        h2::wr<uint8_t>(self, 0x73, 1);
        x = eax;
    } else {
        const uint32_t al = h2::rd<uint8_t>(self, 0x73);
        eax = (r & 0xFFFFFF00u) | al;
        if (al == 0u) { h2::wr<uint8_t>(self, 0x72, 0); return eax; }
        const uint32_t* const px = reinterpret_cast<const uint32_t*>(static_cast<uint8_t*>(self) + 0x74);
        uint32_t nz, ny, nx;
        __asm {
            mov   ecx, px
            fld   dword ptr [ecx + 8]
            fchs
            fstp  dword ptr [nz]
        }
        h2::wr<uint8_t>(self, 0x73, 0);
        __asm {
            mov   ecx, px
            fld   dword ptr [ecx + 4]
            fchs
            fstp  dword ptr [ny]
            fld   dword ptr [ecx]
            fchs
            fstp  dword ptr [nx]
        }
        x = nx; y = ny; z = nz;
    }
    const uint32_t tgt = h2::rd<uint32_t>(obj, 0x125F);
    const uint32_t res = CallThisEax3(h2::resolveCall(0x00503A80), tgt, eax, x, y, z);
    h2::wr<uint8_t>(self, 0x72, 0);
    return res;
}

} // namespace h2::impl
