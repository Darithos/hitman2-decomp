// ZActor vtable slot 33 -- 0x00465360 -- copy the 3x3 matrix of the object at this+0x54B into `matOut` and its first vector into `vecOut`; without that object defer to the base method 0x0043D140.
//
//   uint32_t __thiscall ZActor_vf033(ZActor* this, void* matOut, uint32_t* vecOut);       // RET 8
//
// obj = this->0x54B;
// if (obj != 0) {
//     0x005C2080(ECX = matOut, EDX = obj + 0x0C);                    // custom register convention: rep movsd, 9 dwords (36 bytes) from [EDX] to [ECX]
//     obj = this->0x54B;                                             // RE-READ from memory after the call (the original does)
//     vecOut[0] = obj[0]; vecOut[1] = obj[1]; vecOut[2] = obj[2];    // strictly in this order, one load then one store at a time (vecOut may overlap obj)
//     return obj[2];                                                 // EAX = the third dword that was just copied (a loaded value, not a status)
// }
// return callThis(0x0043D140, this, matOut, vecOut);                 // thunk `mov ecx,[ecx+8]; jmp 0x005BD0E0`; EAX = its result
// Verified in the function lab (tests/lab/ZActor_vf033.cpp), direct calls 0x005C2080 / 0x0043D140 mocked. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZActor_vf033(void* self, void* /*edx*/, void* matOut, void* vecOut) {
    if (rd<uint32_t>(self, 0x54B) != 0) {
        reinterpret_cast<void(__fastcall*)(void*, const void*)>(h2::resolveCall(0x005C2080))(matOut, static_cast<const uint8_t*>(rdp(self, 0x54B)) + 0x0C);
        const void* const obj = rdp(self, 0x54B);
        wr<uint32_t>(vecOut, 0, rd<uint32_t>(obj, 0));
        wr<uint32_t>(vecOut, 4, rd<uint32_t>(obj, 4));
        const uint32_t third = rd<uint32_t>(obj, 8);
        wr<uint32_t>(vecOut, 8, third);
        return third;
    }
    return h2::callThis<uint32_t>(0x0043D140, self, matOut, vecOut);
}

} // namespace h2::impl
