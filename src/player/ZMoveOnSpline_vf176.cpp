// ZMoveOnSpline vtable slot 176 -- 0x00592A60 -- ask the engine for a spline position (0x00441320) and register `this` with the object it resolves to.
//
//   uint32_t __thiscall ZMoveOnSpline_vf176(ZMoveOnSpline* this, uint32_t a);          // RET 4; EAX = the result of 0x00441320 (0 when the engine has no object at sys+0x189C)
//
// if (*(uint32_t*)([0x006A8C64] + 0x189C) == 0) return 0;                          // g_pSysInterface (global POINTER, used unchecked); the pointer at +0x189C is only tested
// uint8_t local[0x24];                                                             // the original's 0x24-byte frame; 0x005BCC90 copies 9 dwords into it, 0x00441320 gets local + 8 as first argument
// 0x005BCC90(this->0x8 /*ECX*/, local);                                            // __thiscall, 1 stack arg; the result is dropped
// r = 0x00441320(this /*ECX*/, local + 8, this->0x8 + 0x30, a, 0, 0, 0);           // __thiscall, 6 stack args (RET 0x18); this->0x8 is RE-READ
// o = 0x004242C0(([0x006A8C64])->0x98 /*ECX, ignored by the callee*/, r);          // SRefToPtr, 1 stack arg; the global is RE-READ
// if (o != 0) 0x004543F0(o /*ECX*/, 0x00424310(([0x006A8C64])->0x98 /*ECX*/, this));   // GeomPtrToRef of `this`, then register; the global is re-read again
// return r;                                                                        // EAX = r (kept in EBX)
// Callee-EAX: the returned value is the result of 0x00441320 (callee audit: not leaky, writes all of EAX); the other results are passed on or tested (0x005BCC90 is audit-leaky but its result is dropped
// and EAX is overwritten by the next call result before it is used).
// Globals: 0x006A8C64 (pointer, four reads on the full path; the engine object at +0x98 is only passed on). Verified in tests/lab/ZMoveOnSpline_vf176.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZMoveOnSpline_vf176(void* self, void* /*edx*/, uint32_t a) {
    if (h2::rd<uint32_t>(h2::gp(0x006A8C64), 0x189C) == 0u) return 0u;
    uint8_t local[0x24];                                                            // the original's frame (sub esp,0x24)
    h2::callThis<uint32_t>(0x005BCC90, h2::rdp(self, 0x8), local);
    uint8_t* const o8 = static_cast<uint8_t*>(h2::rdp(self, 0x8));                  // mov eax,[esi+8]
    const uint32_t r = h2::callThis<uint32_t>(0x00441320, self, local + 8, o8 + 0x30, a, 0u, 0u, 0u);
    const void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const o = h2::callThis<void*>(0x004242C0, eng, r);
    if (o != nullptr) {
        const void* const eng2 = h2::rdp(h2::gp(0x006A8C64), 0x98);
        const uint32_t ref = h2::callThis<uint32_t>(0x00424310, eng2, self);
        h2::callThis<uint32_t>(0x004543F0, o, ref);
    }
    return r;
}

} // namespace h2::impl
