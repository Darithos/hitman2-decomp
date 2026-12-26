// ZActor vtable slot 351 -- 0x00469DF0 (also ZTRACKLNKHM2) -- a jump-table switch (`dec eax; cmp eax,0x11; ja default; jmp [eax*4+0x469E14]`), a pure function.
//
//   uint32_t __thiscall ZActor_vf351(ZActor* this, uint32_t a1);    // RET 4; reads neither `this` nor any global
//
//   i = a1 - 1  (unsigned);   if (i > 0x11)  return 0x400;           // a1 == 0 wraps to 0xFFFFFFFF: default as well
//   i in 4..8 (a1 = 5..9):    return 0x40C;                          // jump-table entries 4..8 -> 0x00469E01 (`mov eax,0x40C; ret 4`)
//   every other i in 0..17:   return 0x400;                          // the other 13 entries -> 0x00469E09 (`mov eax,0x400; ret 4`), same block as the out-of-range default
//
// The table (18 dwords at 0x00469E14) was read from the exe: only two distinct targets exist. EAX is set in full by both (`mov eax,imm`), so the result is a uint32_t constant.
// Verified in the function lab (tests/lab/ZActor_vf351.cpp): both targets and the range check are driven. Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall ZActor_vf351(void* /*self*/, void* /*edx*/, uint32_t a1) {
    const uint32_t i = a1 - 1u;
    if (i > 0x11u) return 0x400u;
    switch (i) {
        case 4: case 5: case 6: case 7: case 8:
            return 0x40Cu;
        default:
            return 0x400u;
    }
}

} // namespace h2::impl
