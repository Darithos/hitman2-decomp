// ZGeomParticle_End -- 0x004B34C0 -- zgeomparticle.cpp (engine/eventsbase): ZGeomParticle::End(), plain RET, no stack argument (x87).
//
//   uint32_t __thiscall ZGeomParticle_End(void* this);
//
// Copies the six dwords this[0x145..0x15C] (unaligned) to this[0xFC..0x113] (two float[3]: P = this+0xFC, Q = this+0x108). With geom = this[0x6E] (re-read before
// every call) and the original's frame buffers Y (12 bytes, esp+0xC), X (0x58 bytes, esp+0x20) and M (36 bytes, esp+0x78), sized and laid out as in the original:
//   X[0] = 0 ; geom->vf70(0x4004, X, 0) ; geom->vf33(M, Y)
//   if (X[0]): P = X[1..12], this[0xE4..0xF8] = X[13..36] (six dwords), Y = X[37..48], M = X[49..84] (0x005C2080: 9-dword copy, ECX = destination, EDX = source:
//              a register convention, called through a __fastcall pointer from this body, EDX is the source address as in the original),
//              geom->vf9()->vf39(M, Y), geom->vf32(M, Y)
//   P = P x M (row vector times the 3x3 matrix M, x87: r0 = (P0*M6 + P1*M3) + P2*M0, r1 = (P0*M7 + P1*M4) + P2*M1, r2 = (P0*M8 + P1*M5) + P2*M2 in the original's
//       order, each product and sum rounded by the live precision control as the FMUL / FADDP chain is, all three computed before the stores)
//   return 0x005CA480(this+0x72, Y, P, Q, this[0x114], (float)((int)this[0x120] * float@0x0063B854))   (thiscall RET 20)
// EAX = the result of 0x005CA480 (a direct callee that writes EAX itself before every RET: `mov eax,[esp+0x14]` / `fnstsw ax` at its start).
// Receiver geom = this[0x6E]: a ZGEOM; slots 70 (3 pops), 33 (2), 9 (0), 32 (2) agree over the ZGEOM family (vtable 0x006412F8 and every subclass vtable read);
// receiver of slot 39 (the object vf9 returns) unknown: ZGEOM family pops 2, the original pushes 2. No x87 status word reaches EAX: written in C++ (R7).
// Size 461. Verified in tests/lab/ZGeomParticle_End.cpp at FNLAB_PC=24 and 53.
#include <cstdint>
#include <cstring>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZGeomParticle_End(void* self, void* /*edx*/) {
    uint8_t* const s = static_cast<uint8_t*>(self);
    h2::wr<uint32_t>(s, 0xFC, h2::rd<uint32_t>(s, 0x145));
    h2::wr<uint32_t>(s, 0x100, h2::rd<uint32_t>(s, 0x149));
    h2::wr<uint32_t>(s, 0x104, h2::rd<uint32_t>(s, 0x14D));
    h2::wr<uint32_t>(s, 0x108, h2::rd<uint32_t>(s, 0x151));
    h2::wr<uint32_t>(s, 0x10C, h2::rd<uint32_t>(s, 0x155));
    h2::wr<uint32_t>(s, 0x110, h2::rd<uint32_t>(s, 0x159));
    struct {
        uint8_t y[0xC];       // esp+0x0C
        uint32_t tmp[2];      // esp+0x18 / 0x1C (the original's spill slots)
        uint8_t x[0x58];      // esp+0x20
        uint8_t m[0x24];      // esp+0x78 .. the end of the frame
    } f;
    f.x[0] = 0;
    h2::vcall<uint32_t>(h2::rdp(s, 0x6E), 70, 0x4004u, (void*)f.x, 0u);
    h2::vcall<uint32_t>(h2::rdp(s, 0x6E), 33, (void*)f.m, (void*)f.y);
    if (f.x[0] != 0) {
        h2::wr<uint32_t>(s, 0xFC, h2::rd<uint32_t>(f.x, 0x01));
        h2::wr<uint32_t>(s, 0x100, h2::rd<uint32_t>(f.x, 0x05));
        h2::wr<uint32_t>(s, 0x104, h2::rd<uint32_t>(f.x, 0x09));
        h2::wr<uint32_t>(s, 0xE4, h2::rd<uint32_t>(f.x, 0x0D));
        h2::wr<uint32_t>(s, 0xE8, h2::rd<uint32_t>(f.x, 0x11));
        h2::wr<uint32_t>(s, 0xEC, h2::rd<uint32_t>(f.x, 0x15));
        h2::wr<uint32_t>(s, 0xF0, h2::rd<uint32_t>(f.x, 0x19));
        h2::wr<uint32_t>(s, 0xF4, h2::rd<uint32_t>(f.x, 0x1D));
        h2::wr<uint32_t>(s, 0xF8, h2::rd<uint32_t>(f.x, 0x21));
        h2::wr<uint32_t>(f.y, 0, h2::rd<uint32_t>(f.x, 0x25));
        h2::wr<uint32_t>(f.y, 4, h2::rd<uint32_t>(f.x, 0x29));
        h2::wr<uint32_t>(f.y, 8, h2::rd<uint32_t>(f.x, 0x2D));
        reinterpret_cast<void(__fastcall*)(void*, const void*)>(h2::resolveCall(0x005C2080))(f.m, f.x + 0x31);
        void* const r = h2::vcall<void*>(h2::rdp(s, 0x6E), 9);
        h2::vcall<uint32_t>(r, 39, (void*)f.m, (void*)f.y);
        h2::vcall<uint32_t>(h2::rdp(s, 0x6E), 32, (void*)f.m, (void*)f.y);
    }
    float* const p = reinterpret_cast<float*>(s + 0xFC);
    const float* const m = reinterpret_cast<const float*>(f.m);
    const double p0 = p[0], p1 = p[1], p2 = p[2];
    const double r0 = (p0 * m[6] + p1 * m[3]) + p2 * m[0];
    const double r1 = (p0 * m[7] + p1 * m[4]) + p2 * m[1];
    const double r2 = (p0 * m[8] + p1 * m[5]) + p2 * m[2];
    p[0] = (float)r0;
    p[1] = (float)r1;
    p[2] = (float)r2;
    const float scale = (float)((double)h2::rd<int32_t>(s, 0x120) * (double)h2::g<float>(0x0063B854));
    return h2::callThis<uint32_t>(0x005CA480, s + 0x72, (void*)f.y, (void*)(s + 0xFC), (void*)(s + 0x108), h2::rd<uint32_t>(s, 0x114), scale);
}

} // namespace h2::impl
