// ZHM2NightvisionCamera constructor -- 0x004EECB0 -- ZCAMERA base constructor, the Nightvision vtable, a default 16-byte vec4 {0,0,1.0,1.0} handed to ZCAMERA vf136, field defaults and a
// registered message id.
//
//   ZHM2NightvisionCamera* __thiscall ZHM2NightvisionCamera_ctor(ZHM2NightvisionCamera* this, uint32_t a1, uint32_t a2, uint32_t a3);     // RET 12; EAX = this
//
//   callThis(0x0042FED0, this, a1, a2, a3);                      // ZCAMERA base constructor (RET 12, result ignored)
//   [0x00] = 0x006542F8;                                         // vtable
//   float v[4] = {0, 0, 1.0f, 1.0f};  callThis(0x00430BA0, this, v);   // ZCAMERA vf136 (RET 4); v is a 16-byte local (the original has exactly 16 bytes of room before its SEH record)
//   [0x44] |= 0x210000 (read AFTER the call: it may change the field);  [0x2C] = 5;
//   [0x19B] [0x19F] [0x1A3] [0x1A7] [0x1AB] = 0 (unaligned dwords);  [0x44] stored;  [0x192] = 0 (byte);
//   engine = [0x006A8C64] -> +0x98 (global pointer, used unchecked);
//   [0x1AF] = (uint16_t) engine.0x004206E0(0x0068BAF4 /* "MSG_SETNUMBER" */, 0, 0x0068C124 /* source file name */, 0x2E);   // thiscall, 4 stack args (RET 16); only AX is stored (WORD store)
//   return this;
// EAX AT THE RET: `mov eax,esi` -- the object pointer (single ret, no jump into the tail). Callee-EAX: no callee result reaches EAX (0x004206E0's AX is stored; it ends in MOV AX,BX).
// Globals: 0x006A8C64 (g_pSysInterface, pointer, read once); 0x0068BAF4 / 0x0068C124 are passed by ADDRESS (h2::gaddr).
// The MSVC 6 exception frame (push -1 / handler / fs:[0]) is not reproduced (not observable).
// Verified in the function lab (tests/lab/ZHM2NightvisionCamera_ctor.cpp).
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZHM2NightvisionCamera_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x0042FED0, self, a1, a2, a3);
    h2::wr<uint32_t>(self, 0x00, 0x006542F8u);
    uint32_t v[4] = {0u, 0u, 0x3F800000u, 0x3F800000u};
    h2::callThis<uint32_t>(0x00430BA0, self, static_cast<const void*>(v));
    const uint32_t flags = h2::rd<uint32_t>(self, 0x44);
    h2::wr<uint32_t>(self, 0x2C, 5u);
    h2::wr<uint32_t>(self, 0x19B, 0u);
    h2::wr<uint32_t>(self, 0x19F, 0u);
    h2::wr<uint32_t>(self, 0x1A3, 0u);
    h2::wr<uint32_t>(self, 0x1A7, 0u);
    h2::wr<uint32_t>(self, 0x1AB, 0u);
    h2::wr<uint32_t>(self, 0x44, flags | 0x210000u);
    h2::wr<uint8_t>(self, 0x192, 0u);
    const void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t id = h2::callThis<uint32_t>(0x004206E0, engine, A(h2::gaddr(0x0068BAF4)), 0u, A(h2::gaddr(0x0068C124)), 0x2Eu);
    h2::wr<uint16_t>(self, 0x1AF, static_cast<uint16_t>(id));
    return A(self);
}

} // namespace h2::impl
