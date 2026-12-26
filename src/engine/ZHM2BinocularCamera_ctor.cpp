// ZHM2BinocularCamera constructor -- 0x004EB870 -- ZCAMERA base constructor, the Binocular vtable, a default 16-byte vec4 {0,0,1.0,1.0} handed to ZCAMERA vf136, field defaults and a
// registered message id.
//
//   ZHM2BinocularCamera* __thiscall ZHM2BinocularCamera_ctor(ZHM2BinocularCamera* this, uint32_t a1, uint32_t a2, uint32_t a3);     // RET 12; EAX = this
//
//   callThis(0x0042FED0, this, a1, a2, a3);                      // ZCAMERA base constructor (RET 12, result ignored)
//   [0x00] = 0x00653C48;                                         // vtable
//   float v[4] = {0, 0, 1.0f, 1.0f};  callThis(0x00430BA0, this, v);   // ZCAMERA vf136 (RET 4); v is a 16-byte local (the original has exactly 16 bytes of room before its SEH record)
//   [0x44] |= 0x290000 (read AFTER the call: it may change the field);  [0x2C] = 5;
//   [0x19A] [0x19E] [0x1A2] [0x1A6] [0x1AA] [0x1AE] [0x1B2] [0x1B6] [0x1BA] [0x1BE] [0x1C2] = 0 (dwords);  [0x1C7] = 0, [0x1C6] = 0 (bytes);  [0x1CC] = [0x1D0] = 0;
//   engine = [0x006A8C64] -> +0x98 (global pointer, used unchecked);
//   [0x1F8] = (uint16_t) engine.0x004206E0(0x0068BAF4 /* "MSG_SETNUMBER" */, 0, 0x0068BF9C /* source file name */, 0x32);   // thiscall, 4 stack args (RET 16); only AX is stored (WORD store)
//   return this;
// EAX AT THE RET: `mov eax,esi` -- the object pointer (single ret, no jump into the tail). Callee-EAX: no callee result reaches EAX (0x004206E0's AX is stored; it ends in MOV AX,BX).
// Globals: 0x006A8C64 (g_pSysInterface, pointer, read once); 0x0068BAF4 / 0x0068BF9C are passed by ADDRESS (h2::gaddr).
// The MSVC 6 exception frame (push -1 / handler / fs:[0]) is not reproduced (not observable).
// Verified in the function lab (tests/lab/ZHM2BinocularCamera_ctor.cpp).
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZHM2BinocularCamera_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x0042FED0, self, a1, a2, a3);
    h2::wr<uint32_t>(self, 0x00, 0x00653C48u);
    uint32_t v[4] = {0u, 0u, 0x3F800000u, 0x3F800000u};
    h2::callThis<uint32_t>(0x00430BA0, self, static_cast<const void*>(v));
    const uint32_t flags = h2::rd<uint32_t>(self, 0x44);
    h2::wr<uint32_t>(self, 0x2C, 5u);
    h2::wr<uint32_t>(self, 0x19A, 0u);
    h2::wr<uint32_t>(self, 0x19E, 0u);
    h2::wr<uint32_t>(self, 0x1A2, 0u);
    h2::wr<uint32_t>(self, 0x1A6, 0u);
    h2::wr<uint32_t>(self, 0x1AA, 0u);
    h2::wr<uint32_t>(self, 0x1AE, 0u);
    h2::wr<uint32_t>(self, 0x1B2, 0u);
    h2::wr<uint32_t>(self, 0x1B6, 0u);
    h2::wr<uint32_t>(self, 0x1BA, 0u);
    h2::wr<uint32_t>(self, 0x1BE, 0u);
    h2::wr<uint32_t>(self, 0x1C2, 0u);
    h2::wr<uint8_t>(self, 0x1C7, 0u);
    h2::wr<uint8_t>(self, 0x1C6, 0u);
    h2::wr<uint32_t>(self, 0x1CC, 0u);
    h2::wr<uint32_t>(self, 0x1D0, 0u);
    h2::wr<uint32_t>(self, 0x44, flags | 0x290000u);
    const void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t id = h2::callThis<uint32_t>(0x004206E0, engine, A(h2::gaddr(0x0068BAF4)), 0u, A(h2::gaddr(0x0068BF9C)), 0x32u);
    h2::wr<uint16_t>(self, 0x1F8, static_cast<uint16_t>(id));
    return A(self);
}

} // namespace h2::impl
