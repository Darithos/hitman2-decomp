// FUN_005f2d50 -- 0x005F2D50 (302 bytes, 0x005F2D50..0x005F2E7D) -- sound.cpp (module guess, census r1225). A virtual method: referenced by
// the table at 0x00661DA8 (the dword 0x00661E08 = 0x00661DA8 + 24*4 holds it); no direct caller.
// Sound source update: sends a sound parameter block p to the OpenAL-style source this+0x63BD through two function pointers held in .data:
// [0x006CD16C] = set-float-vector (source, param, const float*) and [0x006CD148] = set-scalar (source, param, value), both __cdecl (the caller
// pops: `add esp,0x38` / `add esp,8` / `add esp,0xC`).
//   pos = p->+0x84/+0x88/+0x8C scaled by 0.01f (0x005C1EF0, __thiscall vec3 *= f, RET 4) -> vector 0x1004
//   dir = p->+0x60/+0x64/+0x68 -> vector 0x1005;  {0,0,0} -> vector 0x1006
//   p->+0xA4 -> scalar 0x1001;  p->+0xA8 -> scalar 0x1002 (raw dwords)
//   p->+0x9C * [0x0063BD34] -> scalar 0x1020;  p->+0xA0 * [0x0063BD34] -> scalar 0x1023   (x87 FLD / FMUL / FSTP kept: inline asm below)
// The source handle this+0x63BD (unaligned) is re-read before every call (a callee may change memory).
//
//   uint32_t __thiscall FUN_005f2d50(void* this, const void* p);   // RET 4; ECX read before written; EDX not read
//   EAX = what the last scalar call ([0x006CD148], 0x1023) returns.
//
// The original builds the last two scalar calls' value in the stack slot left by the previous call (`add esp,0x38` leaves one dword,
// `fstp [esp]` writes the float into it): the callee sees the same three argument dwords as an ordinary push; nothing else reads that slot.
// Globals: 0x006CD148, 0x006CD16C (read, function pointers). No SEH frame. x87: two FLD / FMUL / FSTP, no compare.
// Verified in the function lab (tests/lab/FUN_005f2d50.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
using FUN_005f2d50_Vec = uint32_t(__cdecl*)(uint32_t, uint32_t, const void*);
using FUN_005f2d50_Scl = uint32_t(__cdecl*)(uint32_t, uint32_t, uint32_t);

// [p+off] * [0x0063BD34] rounded to float exactly as the original: FLD dword / FMUL dword / FSTP dword (the live precision control applies).
uint32_t FUN_005f2d50_Scale(const void* p, uint32_t off) {
    uint32_t r;
    __asm {
        mov  eax, p
        add  eax, off
        fld  dword ptr [eax]
        fmul dword ptr ds:[0x0063BD34]
        fstp dword ptr [r]
    }
    return r;
}
} // namespace

uint32_t __fastcall FUN_005f2d50(void* self, void* /*edx*/, const void* p) {
    uint32_t pos[3], dir[3], vel[3];
    pos[0] = h2::rd<uint32_t>(p, 0x84);
    pos[2] = h2::rd<uint32_t>(p, 0x8C);
    pos[1] = h2::rd<uint32_t>(p, 0x88);
    dir[1] = h2::rd<uint32_t>(p, 0x64);
    dir[0] = h2::rd<uint32_t>(p, 0x60);
    dir[2] = h2::rd<uint32_t>(p, 0x68);
    h2::callThis<uint32_t>(0x005C1EF0, pos, 0x3C23D70Au);        // pos *= 0.01f
    vel[0] = 0;
    vel[1] = 0;
    vel[2] = 0;
    ((FUN_005f2d50_Vec)h2::g<uint32_t>(0x006CD16C))(h2::rd<uint32_t>(self, 0x63BD), 0x1004, pos);
    ((FUN_005f2d50_Vec)h2::g<uint32_t>(0x006CD16C))(h2::rd<uint32_t>(self, 0x63BD), 0x1005, dir);
    ((FUN_005f2d50_Vec)h2::g<uint32_t>(0x006CD16C))(h2::rd<uint32_t>(self, 0x63BD), 0x1006, vel);
    ((FUN_005f2d50_Scl)h2::g<uint32_t>(0x006CD148))(h2::rd<uint32_t>(self, 0x63BD), 0x1001, h2::rd<uint32_t>(p, 0xA4));
    ((FUN_005f2d50_Scl)h2::g<uint32_t>(0x006CD148))(h2::rd<uint32_t>(self, 0x63BD), 0x1002, h2::rd<uint32_t>(p, 0xA8));
    const uint32_t refDist = FUN_005f2d50_Scale(p, 0x9C);
    ((FUN_005f2d50_Scl)h2::g<uint32_t>(0x006CD148))(h2::rd<uint32_t>(self, 0x63BD), 0x1020, refDist);
    const uint32_t maxDist = FUN_005f2d50_Scale(p, 0xA0);
    return ((FUN_005f2d50_Scl)h2::g<uint32_t>(0x006CD148))(h2::rd<uint32_t>(self, 0x63BD), 0x1023, maxDist);
}

} // namespace h2::impl
