// ZHM2CameraClass vtable slot 151 -- 0x004ED310 -- run the base camera method 0x004354E0 on a render context, and (when the owner object's flag +0x1216 asks for it) re-draw the camera
// once more with a temporary state.
//
//   uint32_t __thiscall ZHM2CameraClass_vf151(ZHM2CameraClass* this, void* ctx, uint32_t a2);   // RET 8; EAX: see below
//
// o = this->0x19A                                   (a pointer to the owner object; dword at an odd offset; the original re-reads it after every call)
// if (o->byte 0x1215 != 0) {                        // path 1
//     r = 0x004354E0(this, ctx, a2);                // __thiscall, 2 stack args (RET 8)
//     this->0x196 = 0;   return r;                  // EAX = the 0x004354E0 result
// }
// o->byte 0x1217 = 1;   saved28 = this->0x28;   this->0x28 = 0;
// 0x004354E0(this, ctx, a2);   o1 = this->0x19A;   this->0x28 = saved28;   o1->byte 0x1217 = 0;
// o2 = this->0x19A;   al = o2->byte 0x1216;
// if (al != 0) {                                    // path 2b: a second, special pass; buf = one 0x30-byte frame region, A1 = buf, A2 = buf + 0xC
//     bl = this->byte 0x16C;   this->byte 0x16C = 0;
//     o2.vf33(A2, A1);   this.vf38(A2, A1);                              // `call [vtable+0x84]`, `call [vtable+0x98]`, 2 stack args each (vtable of o2 / this)
//     ebp = this->0x44;   old2c = this->0x2C;                            // read AFTER those two calls
//     this->0x2C = 5;   this->0x44 = ebp & 0xFFBF7FFF;
//     ctx.vf10(this, 0);                                                 // `call [vtable+0x28]`
//     o3 = this->0x19A;   o3.vf55(ctx, this, A2, A1);                    // `call [vtable+0xDC]`, 4 stack args, vtable of the re-read o3
//     0x00430070(this, ctx);                                             // __thiscall, 1 stack arg (RET 4)
//     eax = ctx.vf11();                                                  // `mov eax,[edi]; mov ecx,edi; call [eax+0x2C]`: the result stays in EAX
//     this->0x44 = ebp;   this->0x2C = old2c;   this->byte 0x16C = bl;
// }
// this->0x196 = 0;
// return eax;
//
// EAX AT THE RET:
//   path 1                     the 0x004354E0 result (that routine writes EAX at its 5th instruction `mov eax,[edi]`, before any exit; never the EAX it was entered with)
//   path 2, al == 0            (o1 & 0xFFFFFF00) | al          o1 = this->0x19A as re-read right after the call; `mov al,[ecx+0x1216]` replaces only AL
//   path 2, al != 0            the result of ctx.vf11 in FULL. The receiver is a pointer argument (any class); in the original EAX at that call is the vtable pointer `[ctx]`
//                              (`mov eax,[edi]; ... call [eax+0x2c]`). A virtual method may return without writing EAX, which hands that vtable pointer back, so the call goes through
//                              a small naked thunk that loads ECX and EAX = [ctx] like the original (ZHM2CameraClass_vf151_VcallEax11).
// R2: the two vectors passed by address (A1, A2) live in the original's `sub esp,0x30` frame region (A1 = its first byte, A2 = +0xC); a callee may write up to the whole region, so
// buf is 0x30 bytes. (The original also reuses its a2 stack slot as a spill slot for old2c; that slot is popped by the RET 8 and not observable.)
// Verified in the function lab (tests/lab/ZHM2CameraClass_vf151.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
inline uint32_t u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
// mov ecx, obj ; mov eax, [obj] ; call [eax + 0x2C]   -- virtual call of slot 11 with EAX = the vtable pointer at the call, like the original (the method may return without writing EAX).
__declspec(naked) uint32_t __stdcall ZHM2CameraClass_vf151_VcallEax11(void* obj) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        call dword ptr [eax + 0x2C]
        ret  4
    }
}
} // namespace

uint32_t __fastcall ZHM2CameraClass_vf151(void* self, void* /*edx*/, void* ctx, uint32_t a2) {
    uint8_t buf[0x30];                                                       // the original's frame region (sub esp,0x30): A1 = buf, A2 = buf + 0xC
    void* const o0 = rdp(self, 0x19A);
    if (rd<uint8_t>(o0, 0x1215) != 0) {
        const uint32_t r = h2::callThis<uint32_t>(0x004354E0, self, ctx, a2);
        wr<uint32_t>(self, 0x196, 0u);
        return r;
    }
    wr<uint8_t>(o0, 0x1217, 1);
    const uint32_t saved28 = rd<uint32_t>(self, 0x28);
    wr<uint32_t>(self, 0x28, 0u);
    h2::callThis<uint32_t>(0x004354E0, self, ctx, a2);
    void* const o1 = rdp(self, 0x19A);
    wr<uint32_t>(self, 0x28, saved28);
    wr<uint8_t>(o1, 0x1217, 0);
    void* const o2 = rdp(self, 0x19A);
    const uint8_t al = rd<uint8_t>(o2, 0x1216);
    uint32_t eax = (u32(o1) & 0xFFFFFF00u) | al;
    if (al != 0) {
        uint8_t* const a1p = buf;
        uint8_t* const a2p = buf + 0xC;
        const uint8_t bl = rd<uint8_t>(self, 0x16C);
        wr<uint8_t>(self, 0x16C, 0);
        h2::vcall<uint32_t>(o2, 33, a2p, a1p);
        h2::vcall<uint32_t>(self, 38, a2p, a1p);
        const uint32_t ebp = rd<uint32_t>(self, 0x44);
        const uint32_t old2c = rd<uint32_t>(self, 0x2C);
        wr<uint32_t>(self, 0x2C, 5u);
        wr<uint32_t>(self, 0x44, ebp & 0xFFBF7FFFu);
        h2::vcall<uint32_t>(ctx, 10, self, 0u);
        void* const o3 = rdp(self, 0x19A);
        h2::vcall<uint32_t>(o3, 55, ctx, self, a2p, a1p);
        h2::callThis<uint32_t>(0x00430070, self, ctx);
        eax = ZHM2CameraClass_vf151_VcallEax11(ctx);
        wr<uint32_t>(self, 0x44, ebp);
        wr<uint32_t>(self, 0x2C, old2c);
        wr<uint8_t>(self, 0x16C, bl);
    }
    wr<uint32_t>(self, 0x196, 0u);
    return eax;
}

} // namespace h2::impl
