// ZParticleController vtable slot 162 -- 0x00447830 -- scale the 128 packed ARGB entries of the colour table at (this->0x6E)->0xD8 by a float read from the scene's settings (name at 0x0068561C);
// nothing is done when that float is 0.0.
//
//   uint32_t __thiscall ZParticleController_vf162(ZParticleController* this, uint32_t unused1, uint32_t unused2);            // RET 8, both stack arguments are ignored; EAX: see below
//
// h = [0x006A8C64]->0x98;                                        // g_pSysInterface (global POINTER, used unchecked), read once
// com = 0x00422270(h);                                           // GetSceneCom, __thiscall, no args: h + 0x1C4B
// f = 0.0f;                                                      // 16-byte frame (sub esp,0x10): f at +0, int temporaries at +4 / +0xC, the table pointer at +8
// com.vf33(0x0068561C /*address of a .data string*/, &f);        // vtable +0x84, 2 stack args; may return without writing EAX (0x005AEF80): EAX at the call = com, preloaded by a naked thunk
// sw = FLD [f] ; FCOMP [0x0063B7F0 = 0.0f] ; FNSTSW AX           // x87, the live FPU
// if (C3 xor C2 (exactly one set: "equal"))  return (EAX_after_the_call & 0xFFFF0000) | sw;   // jnp: `test ah,0x44` has odd parity; only AX is written, the upper 16 bits are the call's EAX
// t = (this->0x6E)->0xD8;                                        // pointer to the 128 dwords (read unchecked; stored in the frame)
// for (i = 0; i < 128; ++i) {
//     v = t[i];  a = v >> 24 (byte 3);  r = ftol((float)((v >> 16) & 0xFF) * f);  g = ftol((float)((v >> 8) & 0xFF) * f);  b = ftol((float)(v & 0xFF) * f);   // FILD m32 ; FMUL m32 [f] ; CALL 0x005A145C (real __ftol)
//     r = min(r, 255); g = min(g, 255); b = min(b, 255);          // SIGNED compares (JLE): negative values stay negative
//     t[i] = (((a << 8 | r) << 8 | g) << 8) | b;                  // negative r / g / b smear into the upper bytes
// }
// return b;                                                       // EAX at the RET = the last clamped blue (the last value the original left in EAX)
// x87: the FILD/FMUL/call sequences run as the original's instructions in a naked helper (live precision control, real __ftol: truncating FISTP, EAX = low dword).
// Callee-EAX: slot 33 may leave EAX untouched (0x005AEF80), so the status-word path returns the original's EAX bits 16..31 through the thunk; 0x00422270 (lea) and __ftol write all of EAX.
// Global read: 0x006A8C64 (pointer, once). Verified in the function lab (tests/lab/ZParticleController_vf162.cpp), also at FNLAB_PC=24/53/64. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push a2 ; push a1 ; mov edx,fn ; mov ecx,ecxv ; mov eax,eaxIn ; call edx   -- a __thiscall virtual method with TWO stack arguments that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZParticleController_vf162_CallEax2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    __asm {
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        mov  edx, [esp + 12]
        mov  ecx, [esp + 16]
        mov  eax, [esp + 20]
        call edx
        ret  20
    }
}
// n = __ftol( (float)[ip] * [fp] ):  FILD m32 [ip] ; FMUL m32 [fp] ; CALL fnFtol   (EAX = low dword of the truncated value)
__declspec(naked) uint32_t __stdcall ZParticleController_vf162_IntMulFtol(const void* ip, const void* fp, uintptr_t fnFtol) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [esp + 8]
        fild dword ptr [ecx]
        fmul dword ptr [edx]
        mov  eax, [esp + 12]
        call eax
        ret  12
    }
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZParticleController_vf162(void* self, void* /*edx*/, uint32_t /*unused1*/, uint32_t /*unused2*/) {
    alignas(4) uint32_t frame[4];                                  // sub esp,0x10: [0] = float, [1] / [3] = int temporaries, [2] = table pointer
    const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const com = h2::callThis<void*>(0x00422270, helper);
    frame[0] = 0u;
    const uint32_t vt = h2::rd<uint32_t>(com, 0);                  // mov edx,[eax]
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x84);
    const uint32_t eaxAfter = ZParticleController_vf162_CallEax2(static_cast<uintptr_t>(fn), ptrBits(com), ptrBits(com), ptrBits(h2::gaddr(0x0068561C)), ptrBits(&frame[0]));
    const uint32_t kv = h2::g<uint32_t>(0x0063B7F0);               // .rdata constant (real value in the lab)
    uint32_t sw;
    const uint32_t* const fp0 = &frame[0];
    __asm {
        mov   ecx, fp0
        fld   dword ptr [ecx]
        fcomp dword ptr [kv]
        fnstsw ax
        movzx eax, ax
        mov   sw, eax
    }
    const uint32_t cc = (sw >> 8) & 0x44u;                         // test ah,0x44 ; jnp: odd parity = exactly one of C3 / C2 set
    if (cc == 0x40u || cc == 0x04u) return (eaxAfter & 0xFFFF0000u) | (sw & 0xFFFFu);
    const void* const o = h2::rdp(self, 0x6E);
    frame[2] = h2::rd<uint32_t>(o, 0xD8);
    uint32_t blue = 0;
    int32_t i = 0;
    do {
        uint8_t* const t = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(frame[2]));
        const uint32_t v = h2::rd<uint32_t>(t, static_cast<uintptr_t>(i) * 4u);
        const uint32_t a = (v >> 24) & 0xFFu;
        frame[1] = static_cast<uint32_t>((static_cast<int32_t>(v) >> 16) & 0xFF);
        int32_t r = static_cast<int32_t>(ZParticleController_vf162_IntMulFtol(&frame[1], &frame[0], h2::resolveCall(0x005A145C)));
        frame[1] = static_cast<uint32_t>((static_cast<int32_t>(v) >> 8) & 0xFF);
        int32_t g = static_cast<int32_t>(ZParticleController_vf162_IntMulFtol(&frame[1], &frame[0], h2::resolveCall(0x005A145C)));
        frame[3] = v & 0xFFu;
        int32_t b = static_cast<int32_t>(ZParticleController_vf162_IntMulFtol(&frame[3], &frame[0], h2::resolveCall(0x005A145C)));
        if (r > 0xFF) r = 0xFF;
        if (g > 0xFF) g = 0xFF;
        if (b > 0xFF) b = 0xFF;
        uint32_t px = a;
        px = (px << 8) | static_cast<uint32_t>(r);
        px = (px << 8) | static_cast<uint32_t>(g);
        px = (px << 8) | static_cast<uint32_t>(b);
        h2::wr<uint32_t>(t, static_cast<uintptr_t>(i) * 4u, px);
        blue = static_cast<uint32_t>(b);
        ++i;
    } while (i < 0x80);
    return blue;
}

} // namespace h2::impl
