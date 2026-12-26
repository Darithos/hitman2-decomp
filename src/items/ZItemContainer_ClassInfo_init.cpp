// ZItemContainer_ClassInfo_init -- 0x004727F0 -- startup function that fills in the static ZItemContainer ClassInfo object (0x006ABAAC).
//
//   uint32_t __cdecl ZItemContainer_ClassInfo_init(void);          // no this, no arguments, plain RET; ECX/EDX at entry are not used
//
// It only forwards to the ClassInfo constructor 0x0042CE60 (__thiscall, ECX = the ClassInfo object, 7 stack args, RET 28):
//   (name "ZItemContainer" 0x006871C8, 0x8D, parent name "ZItem" 0x0068719C, 0x001007DA, 0, 0, create function 0x0047A920).
// EAX at the RET is the result of that constructor call (the original leaves it untouched), so it is returned here.
// Written as a __fastcall with two dummy register parameters so it fits the hook stub; the original reads neither.
// Verified in the function lab (tests/lab/ZItemContainer_ClassInfo_init.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZItemContainer_ClassInfo_init(void* /*ecx*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0042CE60, reinterpret_cast<const void*>(0x006ABAACu),
                                  0x006871C8u, 0x8Du, 0x0068719Cu, 0x001007DAu, 0u, 0u, 0x0047A920u);
}

} // namespace h2::impl
