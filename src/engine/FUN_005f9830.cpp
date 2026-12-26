// FUN_005f9830 -- 0x005F9830 -- soundgraph.cpp: constructor body of a sound-graph class (vtable 0x006621D8): stores the vtable, sets two fields to 0x10, clears fifteen others and calls 0x005FA120 on this.
//
//   uint32_t __thiscall FUN_005f9830(void* this);        // plain RET, no stack argument; ECX read (ESI = this); returns this
//
//   [this+0x805D] = [this+0x8029] = 0x10;  [this] = 0x006621D8;  [this+4], +0x804D, +0x8051, +0x8049, +0x8065, +0x8061, +0x802D, +0x8031, +0x8025, +0x801D = 0 (dwords);  byte [this+0x801C] = 0;
//   [this+0x8014], +0x8018, +0x8035 = 0 (dwords);  FUN_005fa120(this);  return this;          // `mov eax,esi` after the call: all of EAX
//
// The callee 0x005FA120 (__thiscall, no stack argument, plain RET) is a 31-byte helper; its result is overwritten (EAX = ESI), so no EAX pass-through is needed. The vtable value is the one this
// constructor stores (0x006621D8). No SEH frame, no global, no virtual call. Size 120. Verified in tests/lab/FUN_005f9830.cpp.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005f9830(void* self, void* /*edx*/) {
    using h2::wr;
    wr<uint32_t>(self, 0x805D, 0x10u);
    wr<uint32_t>(self, 0x8029, 0x10u);
    wr<uint32_t>(self, 0, 0x006621D8u);
    wr<uint32_t>(self, 0x4, 0u);
    wr<uint32_t>(self, 0x804D, 0u);
    wr<uint32_t>(self, 0x8051, 0u);
    wr<uint32_t>(self, 0x8049, 0u);
    wr<uint32_t>(self, 0x8065, 0u);
    wr<uint32_t>(self, 0x8061, 0u);
    wr<uint32_t>(self, 0x802D, 0u);
    wr<uint32_t>(self, 0x8031, 0u);
    wr<uint32_t>(self, 0x8025, 0u);
    wr<uint32_t>(self, 0x801D, 0u);
    wr<uint8_t>(self, 0x801C, 0u);
    wr<uint32_t>(self, 0x8014, 0u);
    wr<uint32_t>(self, 0x8018, 0u);
    wr<uint32_t>(self, 0x8035, 0u);
    h2::callThis<uint32_t>(0x005FA120, self);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
