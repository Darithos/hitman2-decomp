// FUN_005c83b0 -- 0x005C83B0 -- index of the highest set bit of ECX (31 for a negative value): a free function taking its argument in ECX.
//
//   uint32_t __fastcall FUN_005c83b0(uint32_t value /*ECX*/);          // plain RET, ECX is the only input (callers AddMinMax 0x005C7A05, Move 0x005C7E63/0x005C7F50: `cmp ecx,1; jle ..; call`); EAX = result (all of EAX)
//
//   if ((int32_t)value < 0) return 31 ;                                // `test ecx,ecx ; js`
//   eax = 31 ; edx = 0x80000000 ; do { edx >>= 1 ; eax-- ; } while ((value & edx) == 0) ; return eax ;
//   value == 0 never terminates (edx reaches 0 and `test ecx,edx` stays zero): the original has no guard, callers test `ecx > 1`; the lab does not drive 0.
//   EDX is clobbered (the shifted mask: not part of the contract); ECX is preserved. The padding `mov edi,edi` at 0x005C83BE is real code on the fall-through path.
//
// Verified in the function lab (tests/lab/FUN_005c83b0.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall FUN_005c83b0(uint32_t value, void* /*edx*/) {
    if (static_cast<int32_t>(value) < 0) return 31u;
    uint32_t n = 31u;
    uint32_t mask = 0x80000000u;
    do {
        mask >>= 1;
        --n;
    } while ((value & mask) == 0u);
    return n;
}

} // namespace h2::impl
