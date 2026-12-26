// ZMoveOnSpline vtable slot 200 -- 0x00593520 -- walk the list of the object at this+0xE6 until an element whose scaled float (+4) is below the limit at g_pSysInterface+0x38; reset that float to
// a value computed from the limit and return the element's first dword.
//
//   uint32_t __thiscall ZMoveOnSpline_vf200(ZMoveOnSpline* this);            // plain RET; EAX = [element] or 0, see below
//
// l = this->0xE6;  l.vf5();                                       // vtable +0x14, no args, result unused; l is used unchecked (null crashes)
// l = this->0xE6 (re-read);  if (l == 0) return 0;                // EAX = 0 (`xor eax,eax`)
// l.vf18(&buf);                                                   // vtable +0x48; buf = the 12 bytes at frame+4 (the original's frame is sub esp,0x10; frame+0 is the int temporary below)
// e = this->0xE6.vf21(&buf);                                      // vtable +0x54 (this->0xE6 re-read before EVERY call of vf21)
// while (e != 0) {
//     n = __ftol(e->4 * [0x0063BC20]);                            // FLD m32 [e+4] ; FMUL m32 [0x63BC20] ; CALL 0x005A145C (real __ftol: truncating FISTP, EAX = low dword)
//     sys = [0x006A8C64];                                         // g_pSysInterface, global POINTER, read once per element
//     if (n < (int)sys->0x38) {                                   // signed compare (JL)
//         t = sys->0x38 + 0x5000;                                 // second read of the limit; stored in the frame's int temporary
//         e->4 = (float)((double)(int)t * [0x0063B854]);          // FILD m32 [t] ; FMUL m32 [0x63B854] ; FSTP m32 [e+4]  (done with the real x87 instructions)
//         return e->0;                                            // EAX = the element's first dword
//     }
//     e = this->0xE6.vf21(&buf);
// }
// return 0;                                                       // EAX = 0
// x87: both float sequences run as the original's instructions in naked helpers (live precision control, signalling NaNs, the real __ftol); the constants 0x63BC20 / 0x63B854 are .rdata (real values
// in the lab, no fixture). Callee-EAX: the vf21 result is used as a pointer and tested (all targets write EAX, audit: not leaky); __ftol writes all of EAX; the returned EAX is loaded here.
// Global read: 0x006A8C64 (pointer, once per element). Verified in the function lab (tests/lab/ZMoveOnSpline_vf200.cpp), also at FNLAB_PC=24/53/64. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// n = __ftol( [e+4] * [mulp] ):  FLD m32 [e+4] ; FMUL m32 [mulp] ; CALL fnFtol   (EAX = low dword of the truncated value)
__declspec(naked) uint32_t __stdcall ZMoveOnSpline_vf200_MulFtol(const void* e, const void* mulp, uintptr_t fnFtol) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [esp + 8]
        fld  dword ptr [ecx + 4]
        fmul dword ptr [edx]
        mov  eax, [esp + 12]
        call eax
        ret  12
    }
}
// FILD m32 [tmp] ; FMUL m32 [mulp] ; FSTP m32 [dst]
__declspec(naked) void __stdcall ZMoveOnSpline_vf200_IntMulStore(const void* tmp, const void* mulp, void* dst) {
    __asm {
        mov  eax, [esp + 4]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        fild dword ptr [eax]
        fmul dword ptr [edx]
        fstp dword ptr [ecx]
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZMoveOnSpline_vf200(void* self, void* /*edx*/) {
    uint32_t frame[4];                                             // sub esp,0x10: [0] = int temporary, bytes 4..15 = the iterator buffer
    void* const buf = reinterpret_cast<uint8_t*>(frame) + 4;
    void* l = h2::rdp(self, 0xE6);
    h2::vcall<uint32_t>(l, 5);
    l = h2::rdp(self, 0xE6);
    if (l == nullptr) return 0u;
    h2::vcall<uint32_t>(l, 18, buf);
    l = h2::rdp(self, 0xE6);
    void* e = h2::vcall<void*>(l, 21, buf);
    while (e != nullptr) {
        const uint32_t n = ZMoveOnSpline_vf200_MulFtol(e, h2::gaddr(0x0063BC20), h2::resolveCall(0x005A145C));
        const void* const sys = h2::gp(0x006A8C64);
        if (static_cast<int32_t>(n) < h2::rd<int32_t>(sys, 0x38)) {
            frame[0] = h2::rd<uint32_t>(sys, 0x38) + 0x5000u;
            ZMoveOnSpline_vf200_IntMulStore(&frame[0], h2::gaddr(0x0063B854), static_cast<uint8_t*>(e) + 4);
            return h2::rd<uint32_t>(e, 0);
        }
        l = h2::rdp(self, 0xE6);
        e = h2::vcall<void*>(l, 21, buf);
    }
    return 0u;
}

} // namespace h2::impl
