// ZActor vtable slot 361 -- 0x0046A030 -- (float at +0x04 of the object that +0x5AD points to) minus (float at +0x66B); 0.0 when that pointer is null.
//
//   float __thiscall ZActor_vf361(ZActor* this);                             // RET, result in ST0
//
// The constant returned for a null pointer is the float at 0x0063B7F0, which is 0.0. The subtraction is done on the x87 stack (extended
// precision) in the original and is compiled to the same FLD/FSUB here. Verified in the function lab (tests/lab/ZActor_vf361.cpp).
// Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

float __fastcall ZActor_vf361(void* self, void* /*edx*/) {
    void* target = rdp(self, 0x5AD);
    if (!target) return 0.0f;
    return rd<float>(target, 0x04) - rd<float>(self, 0x66B);
}

} // namespace h2::impl
