// ZItemButton_ClassInfo_init -- 0x00472730 -- startup function that fills in the static ZItemButton ClassInfo object (0x006ABB0C).
//
//   uint32_t __cdecl ZItemButton_ClassInfo_init(void);             // no this, no arguments, plain RET; ECX/EDX at entry are not used
//
// It only forwards to the ClassInfo constructor 0x0042CE60 (__thiscall, ECX = the ClassInfo object, 7 stack args, RET 28):
//   (name "ZItemButton" 0x006871B0, 0x88, parent name "ZItem" 0x0068719C, 0x001007D7, 0, 0, create function 0x0047A7A0).
// EAX at the RET is the result of that constructor call (the original leaves it untouched), so it is returned here.
// Written as a __fastcall with two dummy register parameters so it fits the hook stub; the original reads neither.
// Verified in the function lab (tests/lab/ZItemButton_ClassInfo_init.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZItemButton_ClassInfo_init(void* /*ecx*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0042CE60, reinterpret_cast<const void*>(0x006ABB0Cu),
                                  0x006871B0u, 0x88u, 0x0068719Cu, 0x001007D7u, 0u, 0u, 0x0047A7A0u);
}

} // namespace h2::impl
