// CUnderCarriageCar_Init -- 0x00593B40 -- undercarriagecar.cpp CUnderCarriageCar::Init(ZGROUP* group, ECarType type, float scale): set up the undercarriage of a car.
//
//   uint32_t __thiscall CUnderCarriageCar_Init(void* this, void* group, uint32_t type, uint32_t scale);   // RET 0xC; EAX = g_pSysInterface + 0x38 (see below)
//
//   [this+0x84] = group;  [this+0x38] = 0;  [this+0x30] = 0;
//   group->vtable[33](this + 0x0C, this);                 // `call [eax+0x84]`: ZGROUP::GetRootTM (slot 33), two stack arguments, popped by the callee; result ignored
//   0x00594260(this);                                     // InitWheels (__thiscall, plain RET)
//   switch (type) {                                       // `cmp eax,3 ; ja default ; jmp [eax*4+0x593BD0]`: unsigned, table = 0x593B79, 0x593B87, 0x593B95, 0x593BA3
//     case 0: 0x00593BE0(this, scale); case 1: 0x00593C90(this, scale); case 2: 0x00593D40(this, scale); case 3: 0x00593D40(this, scale); default: nothing }   // each RET 4
//   0x00593EC0(this);                                     // InitGlobalDamperPositions (__thiscall, plain RET)
//   sys = [0x006A8C64];  p = sys + 0x38;                  // global POINTER, unchecked
//   if (this + 0x48 != p) [this+0x48] = [p];
//   return p;                                             // `lea eax,[ecx+0x38]` is the last write of EAX (the vcall and the calls are before it)
//
// The vtable slot 33 (`call [eax+0x84]`): the receiver is a ZGROUP-family object (PS2 twin: `(**(code **)(*group + 0x84))(group, this + 0xc, this)`); every ZGROUP-family class in data/vtables_raw.json
// (38 classes) holds the same target 0x0043D140 (`mov ecx,[ecx+8] ; jmp 0x005BD0E0`) in slot 33, so the pop count is the same for the whole receiver family (two stack arguments, 8 bytes).
// The slot number is read from the call's displacement 0x84 / 4 (the receiver's constructor is not in this function: the object is an argument).
// Convention from the asm: `mov esi,ecx` (ECX = this), three stack arguments, `ret 0xC` (the third, the float `scale`, is passed through as the raw dword to the type's setup function).
// Jump table: switch with four cases, the lab drives 0..3 and values above 3 (unsigned compare). Verified in the function lab (tests/lab/CUnderCarriageCar_Init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CUnderCarriageCar_Init(void* self, void* /*edx*/, void* group, uint32_t type, uint32_t scale) {
    uint8_t* const p = static_cast<uint8_t*>(self);
    h2::wr<uint32_t>(self, 0x84, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(group)));
    h2::wr<uint32_t>(self, 0x38, 0u);
    h2::wr<uint32_t>(self, 0x30, 0u);
    h2::vcall<uint32_t>(group, 33, p + 0x0C, self);
    h2::callThis<uint32_t>(0x00594260, self);
    switch (type) {
        case 0: h2::callThis<uint32_t>(0x00593BE0, self, scale); break;
        case 1: h2::callThis<uint32_t>(0x00593C90, self, scale); break;
        case 2: h2::callThis<uint32_t>(0x00593D40, self, scale); break;
        case 3: h2::callThis<uint32_t>(0x00593D40, self, scale); break;
        default: break;
    }
    h2::callThis<uint32_t>(0x00593EC0, self);
    uint8_t* const sys = static_cast<uint8_t*>(h2::gp(0x006A8C64));
    uint8_t* const q = sys + 0x38;
    if (p + 0x48 != q) h2::wr<uint32_t>(self, 0x48, h2::rd<uint32_t>(sys, 0x38));
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(q));
}

} // namespace h2::impl
