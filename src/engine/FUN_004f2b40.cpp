// FUN_004f2b40 -- 0x004F2B40 -- hm2scopecamera.cpp: the scope camera's save method. Clears bit 0x40 of this->0x08, then writes its state into the save game `save`
// with the ZSaveGame operator<< overloads (all thiscall RET 4, each returns its `this` in full EAX): 0x0042BDC0 (a dword, 4 bytes), 0x0042BE00 (a bool, 1 byte),
// 0x0042BE80 (a 12-byte vector by pointer), 0x0042BEC0 (a 36-byte matrix by pointer). Chained `save << a << b` calls use the previous call's result as the receiver,
// and both operands are read (or their addresses taken) before the first call of the chain, as the original does. The geometry pointer this->0x186 is written as a
// reference: GeomPtrToRef 0x00424310(g_pSysInterface->0x98, ptr) (thiscall RET 4).
//
//   bool __thiscall FUN_004f2b40(ZHM2ScopeCamera* this, ZSaveGame* save);   // RET 4; vtable slot only (referenced from 0x00654848), no direct caller
//   EAX: `mov al,1` over the last operator<< (0x0042BE00) result: (that result & 0xFFFFFF00) | 1. 0x0042BE00 writes all of EAX (`mov eax,esi`) on its only path.
//
// Global 0x006A8C64 read once (pointer: ->0x98).
// Verified in the function lab (tests/lab/FUN_004f2b40.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
constexpr uint32_t kSaveDword = 0x0042BDC0;
constexpr uint32_t kSaveBool = 0x0042BE00;
constexpr uint32_t kSaveVec3 = 0x0042BE80;
constexpr uint32_t kSaveMat = 0x0042BEC0;

void* FUN_004f2b40_Dw(void* save, uint32_t v) { return reinterpret_cast<void*>(h2::callThis<uint32_t>(kSaveDword, save, v)); }
void* FUN_004f2b40_Vec(void* save, void* p) { return reinterpret_cast<void*>(h2::callThis<uint32_t>(kSaveVec3, save, p)); }
void* FUN_004f2b40_Mat(void* save, void* p) { return reinterpret_cast<void*>(h2::callThis<uint32_t>(kSaveMat, save, p)); }
} // namespace

uint32_t __fastcall FUN_004f2b40(void* self, void* /*edx*/, void* save) {
    uint8_t* const s = static_cast<uint8_t*>(self);
    h2::wr<uint32_t>(self, 0x08, h2::rd<uint32_t>(self, 0x08) & 0xFFFFFFBFu);
    FUN_004f2b40_Dw(save, h2::rd<uint32_t>(self, 0x86));
    FUN_004f2b40_Dw(save, h2::rd<uint32_t>(self, 0x8A));
    FUN_004f2b40_Dw(save, h2::rd<uint32_t>(self, 0x8E));
    FUN_004f2b40_Dw(save, h2::rd<uint32_t>(self, 0x92));
    FUN_004f2b40_Dw(save, h2::rd<uint32_t>(self, 0xBE));
    FUN_004f2b40_Mat(save, s + 0xC2);
    FUN_004f2b40_Vec(save, s + 0xE6);
    FUN_004f2b40_Vec(FUN_004f2b40_Mat(save, s + 0xF2), s + 0x116);
    FUN_004f2b40_Vec(FUN_004f2b40_Vec(save, s + 0x122), s + 0x12E);
    {
        const uint32_t b = h2::rd<uint32_t>(self, 0x13E);
        const uint32_t a = h2::rd<uint32_t>(self, 0x13A);
        FUN_004f2b40_Dw(FUN_004f2b40_Dw(save, a), b);
    }
    FUN_004f2b40_Dw(save, h2::rd<uint32_t>(self, 0x142));
    FUN_004f2b40_Dw(save, h2::rd<uint32_t>(self, 0x146));
    FUN_004f2b40_Dw(save, h2::rd<uint32_t>(self, 0x14A));
    {
        const uint32_t b = h2::rd<uint32_t>(self, 0x152);
        const uint32_t a = h2::rd<uint32_t>(self, 0x14E);
        FUN_004f2b40_Dw(FUN_004f2b40_Dw(save, a), b);
    }
    FUN_004f2b40_Dw(save, h2::rd<uint32_t>(self, 0x156));
    FUN_004f2b40_Dw(save, h2::rd<uint32_t>(self, 0x15A));
    FUN_004f2b40_Dw(save, h2::rd<uint32_t>(self, 0x15E));
    FUN_004f2b40_Vec(save, s + 0x162);
    FUN_004f2b40_Vec(save, s + 0x16E);
    FUN_004f2b40_Vec(save, s + 0x17A);
    {
        const uint32_t geom = h2::rd<uint32_t>(self, 0x186);
        void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
        FUN_004f2b40_Dw(save, h2::callThis<uint32_t>(0x00424310, engine, geom));   // GeomPtrToRef
    }
    FUN_004f2b40_Dw(save, h2::rd<uint32_t>(self, 0x18A));
    {
        const uint32_t c3 = h2::rd<uint32_t>(self, 0x196);
        const uint32_t b = h2::rd<uint32_t>(self, 0x192);
        const uint32_t a = h2::rd<uint32_t>(self, 0x18E);
        FUN_004f2b40_Dw(FUN_004f2b40_Dw(FUN_004f2b40_Dw(save, a), b), c3);
    }
    FUN_004f2b40_Dw(save, h2::rd<uint32_t>(self, 0x19A));
    FUN_004f2b40_Dw(save, h2::rd<uint32_t>(self, 0x19E));
    FUN_004f2b40_Dw(save, h2::rd<uint32_t>(self, 0x1A2));
    uint32_t last = 0;
    for (uint32_t off = 0x1A6; off <= 0x1AF; ++off)
        last = h2::callThis<uint32_t>(kSaveBool, save, static_cast<uint32_t>(h2::rd<uint8_t>(self, off)));
    return (last & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
