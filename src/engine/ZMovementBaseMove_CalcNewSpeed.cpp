// ZMovementBaseMove::CalcNewSpeed(float const* a, float const* b, float* speed, float* rot) -- 0x00458880 (zmovement.cpp)
// Picks the current movement animation record (this->0x1C) from the movement flag word owner->0x440 (owner = this->4) and builds the speed vector:
//   speed = 0, rot = 0;  flag 0x20 / 0x40: turning record (+0x2B4 / +0x2CC) and rot.y = -1 / +1;
//   flag 0x2000 / 0x4000 (sideways): with 0x10000 record +0x344 / +0x35C and speed +-= a[6..8] (sign from 0x8000), else record +0x314 / +0x32C;
//   then obj = this->vf24(); flag 8 / 0x10: record = obj->vf1(2 / 3), speed += / -= a[6..8];  rot.y *= the .rdata constant 0x0064674C;
//   flag 1: record = obj->vf1(1 / 0) (flag 4), speed += / -= a[0..2];  else flag 2: record +0x1C4 (flag 4, speed += a) or +0x194 / +0x1AC / +0x17C (flags 8 / 0x10 / none,
//   speed -= a);  finally vsetlen(speed, record ? record->4 : 1.0f) (0x005C1F70).
// Argument b is not read.
//
//   uint32_t __thiscall ZMovementBaseMove_CalcNewSpeed(ZMovementBaseMove* this, const float* a, const float* b, float* speed, float* rot);   // RET 0x10
//
// x87: every vector add / subtract and the rot.y scaling keep the original's x87 instructions (FLD / FADD|FSUB / FXCH / FSTP, FLD / FMUL / FSTP) in small naked
// helpers (rule: x87 loads and stores are kept, not replaced by C++ float expressions); the control flow is C++.
// EAX at return (R1): vsetlen's EAX. vsetlen 0x005C1F70 (thiscall RET 4) writes only AX (`fnstsw ax`), so bits 16..31 are the EAX it was entered with: the original
// enters it with EAX = the dword it pushes (the record's +4 field or 0x3F800000). The call goes through a naked preload thunk that enters it with that EAX (callee-EAX rule).
// Virtual calls: this->vf24 (slot 24 = +0x60, no arguments, receiver = own this, family pops 0); obj->vf1 (slot 1 = +4, one argument; receiver = the object vf24 returns,
// class unknown: the pop count 1 comes from the original's frame, which reads its arguments at the same [esp+0x18] / [esp+0x20] after the call).
// Verified in the function lab (tests/lab/ZMovementBaseMove_CalcNewSpeed.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// dst[0..2] += src[0..2], the original's x87 sequence (ECX = dst, EDX = src).
__declspec(naked) void __fastcall ZMovementBaseMove_CalcNewSpeed_Add(float* /*dst*/, const float* /*src*/) {
    __asm {
        fld   dword ptr [ecx]
        fadd  dword ptr [edx]
        fld   dword ptr [ecx + 4]
        fadd  dword ptr [edx + 4]
        fld   dword ptr [ecx + 8]
        fadd  dword ptr [edx + 8]
        fxch  st(2)
        fstp  dword ptr [ecx]
        fstp  dword ptr [ecx + 4]
        fstp  dword ptr [ecx + 8]
        ret
    }
}
// dst[0..2] -= src[0..2], the original's x87 sequence (ECX = dst, EDX = src).
__declspec(naked) void __fastcall ZMovementBaseMove_CalcNewSpeed_Sub(float* /*dst*/, const float* /*src*/) {
    __asm {
        fld   dword ptr [ecx]
        fsub  dword ptr [edx]
        fld   dword ptr [ecx + 4]
        fsub  dword ptr [edx + 4]
        fld   dword ptr [ecx + 8]
        fsub  dword ptr [edx + 8]
        fxch  st(2)
        fstp  dword ptr [ecx]
        fstp  dword ptr [ecx + 4]
        fstp  dword ptr [ecx + 8]
        ret
    }
}
// rot[1] *= [0x0064674C] (.rdata constant), the original's x87 sequence (ECX = rot).
__declspec(naked) void __fastcall ZMovementBaseMove_CalcNewSpeed_Scale(float* /*rot*/, void* /*edx*/) {
    __asm {
        fld   dword ptr [ecx + 4]
        fmul  dword ptr ds:[64674Ch]
        fstp  dword ptr [ecx + 4]
        ret
    }
}
uint32_t ZMovementBaseMove_CalcNewSpeed_tgt;
// __fastcall(vec, eaxIn, len): enter the (resolved) 0x005C1F70 with ECX = vec, EAX = eaxIn and the one stack argument; it pops it and returns to our caller.
__declspec(naked) uint32_t __fastcall ZMovementBaseMove_CalcNewSpeed_SetLen(float* /*vec*/, uint32_t /*eaxIn*/, uint32_t /*len*/) {
    __asm {
        mov  eax, edx
        jmp  dword ptr [ZMovementBaseMove_CalcNewSpeed_tgt]
    }
}
} // namespace

uint32_t __fastcall ZMovementBaseMove_CalcNewSpeed(void* self, void* /*edx*/, float* a, const float* /*b*/, float* speed, float* rot) {
    uint8_t* const s = static_cast<uint8_t*>(self);
    const uint32_t flags = h2::rd<uint32_t>(h2::rdp(self, 0x04), 0x440);
    h2::wr<uint32_t>(speed, 0x0, 0u);
    h2::wr<uint32_t>(speed, 0x4, 0u);
    h2::wr<uint32_t>(speed, 0x8, 0u);
    h2::wr<uint32_t>(rot, 0x0, 0u);
    h2::wr<uint32_t>(rot, 0x4, 0u);
    h2::wr<uint32_t>(rot, 0x8, 0u);
    if (flags & 0x20u) {
        h2::wr<void*>(self, 0x1C, s + 0x2B4);
        h2::wr<uint32_t>(rot, 0x4, 0xBF800000u);   // -1.0f
    } else if (flags & 0x40u) {
        h2::wr<void*>(self, 0x1C, s + 0x2CC);
        h2::wr<uint32_t>(rot, 0x4, 0x3F800000u);   // +1.0f
    }
    float* const a6 = a + 6;
    if (flags & 0x2000u) {
        if (flags & 0x10000u) {
            h2::wr<void*>(self, 0x1C, s + 0x344);
            if (flags & 0x8000u) ZMovementBaseMove_CalcNewSpeed_Sub(speed, a6);
            else ZMovementBaseMove_CalcNewSpeed_Add(speed, a6);
        } else {
            h2::wr<void*>(self, 0x1C, s + 0x314);
        }
    } else if (flags & 0x4000u) {
        if (flags & 0x10000u) {
            h2::wr<void*>(self, 0x1C, s + 0x35C);
            if (flags & 0x8000u) ZMovementBaseMove_CalcNewSpeed_Add(speed, a6);
            else ZMovementBaseMove_CalcNewSpeed_Sub(speed, a6);
        } else {
            h2::wr<void*>(self, 0x1C, s + 0x32C);
        }
    }
    void* const obj = h2::vcall<void*>(self, 24);   // this->vf24() (+0x60)
    const uint32_t f8 = flags & 0x8u;
    if (f8) {
        h2::wr<uint32_t>(self, 0x1C, h2::vcall<uint32_t>(obj, 1, 2u));   // obj->vf1(2) (+4)
        ZMovementBaseMove_CalcNewSpeed_Add(speed, a6);
    } else if (flags & 0x10u) {
        h2::wr<uint32_t>(self, 0x1C, h2::vcall<uint32_t>(obj, 1, 3u));
        ZMovementBaseMove_CalcNewSpeed_Sub(speed, a6);
    }
    ZMovementBaseMove_CalcNewSpeed_Scale(rot, nullptr);
    if (flags & 0x1u) {
        if (flags & 0x4u) {
            h2::wr<uint32_t>(self, 0x1C, h2::vcall<uint32_t>(obj, 1, 1u));
            ZMovementBaseMove_CalcNewSpeed_Add(speed, a);
        } else {
            h2::wr<uint32_t>(self, 0x1C, h2::vcall<uint32_t>(obj, 1, 0u));
            ZMovementBaseMove_CalcNewSpeed_Sub(speed, a);
        }
    } else if (flags & 0x2u) {
        if (flags & 0x4u) {
            h2::wr<void*>(self, 0x1C, s + 0x1C4);
            ZMovementBaseMove_CalcNewSpeed_Add(speed, a);
        } else {
            if (f8) h2::wr<void*>(self, 0x1C, s + 0x194);
            else if (flags & 0x10u) h2::wr<void*>(self, 0x1C, s + 0x1AC);
            else h2::wr<void*>(self, 0x1C, s + 0x17C);
            ZMovementBaseMove_CalcNewSpeed_Sub(speed, a);
        }
    }
    void* const rec = h2::rdp(self, 0x1C);
    uint32_t len = 0x3F800000u;   // 1.0f
    if (rec) len = h2::rd<uint32_t>(rec, 0x04);
    ZMovementBaseMove_CalcNewSpeed_tgt = static_cast<uint32_t>(h2::resolveCall(0x005C1F70));
    return ZMovementBaseMove_CalcNewSpeed_SetLen(speed, len, len);
}

} // namespace h2::impl
