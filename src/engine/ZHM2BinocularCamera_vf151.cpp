// ZHM2BinocularCamera vtable slot 151 -- 0x004EBD90 -- place the camera and the object it refers to (an orientation matrix per object, the second one lifted by this->0x192 on Z), then finish with the base camera update 0x004354E0.
//
//   uint32_t __thiscall ZHM2BinocularCamera_vf151(ZHM2BinocularCamera* this, uint32_t a1, uint32_t a2);   // RET 8; EAX = the result of 0x004354E0 (ZCAMERA_vf151)
//
// uint32_t frame[27];                                  // `sub esp,0x6c`, 0x6C bytes, all contiguous: [0..2] axis, [3..5] pos0, [6..8] pos2, [9..17] matrix A (36 bytes), [18..26] matrix B (36 bytes)
// axis = (0, 0, 1.0f);  0x005C4090(ECX = &A, EDX = &axis, push 0)                  // builds a 3x3 matrix, RET 4, register argument in EDX
// pos0 = (0, 0, 0);     this.vf30(&A, &pos0)                                       // vtable +0x78, RET 8 (set orientation / position)
// obj = 0x00424330(sys->0x98 /*ECX*/, this->0x19A);  sys = [0x006A8C64] (global POINTER, read unchecked, after this->0x19A was loaded)
// if (obj) {                                           // callee 0x00424330 = GeomRefToPtr: may return null
//     axis = (0, 0, 1.0f);  0x005C4090(&B, &axis, 0);
//     pos2 = (0, 0, this->0x192 as a float loaded with FLD and stored with FSTP: a signalling NaN comes out quiet);   // this->0x192 is read AFTER the 0x005C4090 call
//     obj.vf30(&B, &pos2);
// }
// return 0x004354E0(this /*ECX*/, a1, a2);              // __thiscall, RET 8, a1 is the first argument
//
// EAX AT THE RET: the result of 0x004354E0, which ends with `call [vtable+0x248]` of this and then reloads nothing into EAX; its EAX never depends on the EAX it is entered with (it starts with `mov eax,[edi]`),
// so a plain call returns the right value (no preload thunk needed). The results of 0x005C4090 / vf30 are not used (EAX overwritten before any use).
// R2: the original's frame is 0x6C bytes: both 36-byte matrices and the vectors form one contiguous region that the mocks of the lab scribble over; the local array has the same size and layout.
// Global read: 0x006A8C64 (pointer). Verified in the function lab (tests/lab/ZHM2BinocularCamera_vf151.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZHM2BinocularCamera_vf151(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    uint32_t frame[27];                                          // 0x6C bytes, same layout as the original's frame
    uint32_t* const axis = &frame[0];
    uint32_t* const pos0 = &frame[3];
    uint32_t* const pos2 = &frame[6];
    uint32_t* const matA = &frame[9];
    uint32_t* const matB = &frame[18];
    axis[0] = 0u; axis[1] = 0u; axis[2] = 0x3F800000u;
    reinterpret_cast<uint32_t(__fastcall*)(void*, void*, uint32_t)>(h2::resolveCall(0x005C4090))(matA, axis, 0u);
    pos0[0] = 0u; pos0[1] = 0u; pos0[2] = 0u;
    h2::vcall<uint32_t>(self, 30, matA, pos0);
    const uint32_t id = h2::rd<uint32_t>(self, 0x19A);
    const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const obj = h2::callThis<void*>(0x00424330, helper, id);
    if (obj != nullptr) {
        axis[0] = 0u; axis[1] = 0u; axis[2] = 0x3F800000u;
        reinterpret_cast<uint32_t(__fastcall*)(void*, void*, uint32_t)>(h2::resolveCall(0x005C4090))(matB, axis, 0u);
        const uint32_t f = h2::x87QuietF32(h2::rd<uint32_t>(self, 0x192));   // FLD m32 / FSTP m32
        pos2[0] = 0u; pos2[1] = 0u; pos2[2] = f;
        h2::vcall<uint32_t>(obj, 30, matB, pos2);
    }
    return h2::callThis<uint32_t>(0x004354E0, self, a1, a2);
}

} // namespace h2::impl
