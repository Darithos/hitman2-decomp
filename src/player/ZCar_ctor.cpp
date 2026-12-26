// ZCar_ctor -- 0x0058FA70 -- constructor: run the base constructor (0x00595090), initialise the sub-object at this+0x32E (0x00593680), install the ZCar vtable, set the field defaults and
// register a message name with the engine (RegisterZMsg 0x004206E0); the 16-bit message id is stored at this+0x1035.
//
//   ZCar* __thiscall ZCar_ctor(ZCar* this, uint32_t a1, uint32_t a2, uint32_t a3);        // RET 12; EAX = this
//
// callThis(0x00595090, this, a1, a2, a3);                                    // base constructor (RET 12), result dead
// callThis(0x00593680, this + 0x32E);                                        // sub-object initialiser (thiscall, no stack args, RET 0), result dead
// stores, in the original's order:  [0x1031]=0  [0]=vtable 0x0065DCA8  byte[0xFEA]=0  [0xFEB]=0  [0xFEF]=0  [0xFF4]=0  [0xFF8]=120.0f  [0x1037]=0  [0xFFC]=0  [0x1000]=0  [0x1004]=0  [0x1008]=0
//   [0x100C]=0  [0x1010]=0  [0x1014]=0  [0x1024]=0  [0x1028]=1.0f  [0x102C]=3  byte[0x1030]=1  [0xFDA]=0  [0xFD6]=0  [0xFD2]=0  [0xFDE]=0  [0xFE2]=0  [0xFE6]=0  [0x101C]=0  [0x1020]=0
// sys = [0x006A8C64];                                                        // g_pSysInterface, pointer global, read ONCE and unchecked
// id = callThis(0x004206E0, [sys + 0x98], &0x0068B4E0, 0, &0x006962C0, 0x2B);   // RegisterZMsg(name, 0, file, line): RET 16; the two pointers are ADDRESSES of .data strings
// word[0x1035] = (uint16_t)id;
// [0x1031] = 0;                                                               // the original guards this store with `this+0x1031 != &(a stack slot)`, which can never be equal: unconditional
// return this;                                                                // `mov eax,esi` before the guard: EAX = this on every path
//
// Callee-EAX: only the LOW 16 BITS of 0x004206E0's result are used (`mov [esi+0x1035],ax`) and both of its returns write AX (`mov ax,si` / `mov ax,bx`), so no preload thunk is needed;
// the function's own EAX is `mov eax,esi`, not a callee result. The MSVC 6 exception frame (push -1 / handler / fs:[0]) is not reproduced (not observable).
// Global read: 0x006A8C64 (pointer). Verified in the function lab (tests/lab/ZCar_ctor.cpp).
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZCar_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    uint8_t* const o = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x00595090, self, a1, a2, a3);
    h2::callThis<uint32_t>(0x00593680, o + 0x32E);
    wr<uint32_t>(self, 0x1031, 0u);
    wr<uint32_t>(self, 0x00, 0x0065DCA8u);
    wr<uint8_t>(self, 0xFEA, 0);
    wr<uint32_t>(self, 0xFEB, 0u);
    wr<uint32_t>(self, 0xFEF, 0u);
    wr<uint32_t>(self, 0xFF4, 0u);
    wr<uint32_t>(self, 0xFF8, 0x42F00000u);
    wr<uint32_t>(self, 0x1037, 0u);
    wr<uint32_t>(self, 0xFFC, 0u);
    wr<uint32_t>(self, 0x1000, 0u);
    wr<uint32_t>(self, 0x1004, 0u);
    wr<uint32_t>(self, 0x1008, 0u);
    wr<uint32_t>(self, 0x100C, 0u);
    wr<uint32_t>(self, 0x1010, 0u);
    wr<uint32_t>(self, 0x1014, 0u);
    wr<uint32_t>(self, 0x1024, 0u);
    wr<uint32_t>(self, 0x1028, 0x3F800000u);
    wr<uint32_t>(self, 0x102C, 3u);
    wr<uint8_t>(self, 0x1030, 1);
    wr<uint32_t>(self, 0xFDA, 0u);
    wr<uint32_t>(self, 0xFD6, 0u);
    wr<uint32_t>(self, 0xFD2, 0u);
    wr<uint32_t>(self, 0xFDE, 0u);
    wr<uint32_t>(self, 0xFE2, 0u);
    wr<uint32_t>(self, 0xFE6, 0u);
    wr<uint32_t>(self, 0x101C, 0u);
    wr<uint32_t>(self, 0x1020, 0u);
    const void* const sys = h2::gp(0x006A8C64);
    const void* const eng = h2::rdp(sys, 0x98);
    const uint32_t id = h2::callThis<uint32_t>(0x004206E0, eng, A(h2::gaddr(0x0068B4E0)), 0u, A(h2::gaddr(0x006962C0)), 0x2Bu);
    wr<uint16_t>(self, 0x1035, static_cast<uint16_t>(id));
    wr<uint32_t>(self, 0x1031, 0u);
    return A(self);
}

} // namespace h2::impl
