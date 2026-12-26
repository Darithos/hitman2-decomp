// FUN_004619e0 -- 0x004619E0 -- zactionarbiter.cpp, method that fills a (handle, handle, value, time) record of `this` from an argument record: resolves the two geometry references
// arg[0] and arg[1] with 0x00424330 (GeomRefToPtr, __thiscall on [g_pSysInterface+0x98], one stack argument, RET 4; the first result is NOT used), stores the second result at this+0x20,
// arg[1] at this+0x24, arg[2] at this+0x28, copies the dword at g_pSysInterface+0x38 to this+0x2C (unless this+0x2C IS that address) and stores arg[0] at this+0x30.
//
//   uint32_t __thiscall FUN_004619e0(void* this, const uint32_t* arg);     // RET 4
//
//   0x00424330(sys->0x98, arg[0]);  r = 0x00424330(sys->0x98, arg[1]);          // sys = [0x006A8C64] re-read before each call
//   this[0x28] = arg[2];  this[0x20] = r;  this[0x24] = arg[1];
//   if (this+0x2C != sys+0x38) { this[0x2C] = [sys+0x38];  this[0x30] = arg[0];  return arg[0]; }
//   this[0x30] = arg[0];  return sys+0x38;                                       // EAX = the ADDRESS sys+0x38 on the aliased path
//
// EAX: arg[0] (full dword) on the copy path, sys+0x38 (a pointer) on the alias path. Callee-EAX: 0x00424330 is `mov ecx,[ecx+4] ; jmp 0x00428470`, which writes the full EAX on both its paths
// (see src/items/ZItem_vf177.cpp), and its result is only stored in memory here, never returned: a plain call is enough. Global g_pSysInterface 0x006A8C64 is a pointer read three times (the
// original re-reads it: before the first call, before the second call and before the compare). Callers: thiscall confirmed by the asm (ECX read first as `mov esi,ecx`, RET 4). Size 102.
// Verified in the function lab (tests/lab/FUN_004619e0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004619e0(void* self, void* /*edx*/, const void* arg) {
    const uint32_t a0 = h2::rd<uint32_t>(arg, 0);
    h2::callThis<uint32_t>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), a0);
    const uint32_t a1 = h2::rd<uint32_t>(arg, 4);
    const uint32_t r = h2::callThis<uint32_t>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), a1);
    h2::wr<uint32_t>(self, 0x28, h2::rd<uint32_t>(arg, 8));
    h2::wr<uint32_t>(self, 0x20, r);
    h2::wr<uint32_t>(self, 0x24, h2::rd<uint32_t>(arg, 4));
    uint8_t* const src = static_cast<uint8_t*>(h2::gp(0x006A8C64)) + 0x38;
    uint8_t* const dst = static_cast<uint8_t*>(self) + 0x2C;
    if (dst == src) {
        h2::wr<uint32_t>(self, 0x30, h2::rd<uint32_t>(arg, 0));
        return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(src));
    }
    h2::wr<uint32_t>(dst, 0, h2::rd<uint32_t>(src, 0));
    const uint32_t v = h2::rd<uint32_t>(arg, 0);
    h2::wr<uint32_t>(self, 0x30, v);
    return v;
}

} // namespace h2::impl
