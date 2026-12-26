// ZBoid vtable slot 85 -- 0x004F6F50 -- per-frame update of the boid's steering vectors: runs the base update, then (when the boid is active) refreshes the owner's position / forward vectors,
// accumulates the force vectors, runs the optional behaviour modules and pushes the result into the owner object.
//
//   uint32_t __thiscall ZBoid_vf085(ZBoid* this);        // plain RET; EAX: see below (several partial-EAX paths)
//
// 0x0047F300(this);                                                // base update (__thiscall, plain RET), result unused
// if (this->0x1C9 == 0 && this->0x1BF(byte) == 0) return 0;        // EAX = 0 (the byte test: `mov eax,[0x1C9]` = 0, then `mov al,[0x1BF]` = 0)
// owner = this->0x12B (unaligned dword);  0x005BCC90(owner->0x8, this+0x14F);  0x005BCC70(this->0x12B->0x8 (re-read), this+0x137)   // __thiscall RET 4, fill two vec3
// F = this+0x18F;  F[0..2] = this[0x1B3..0x1BB] (3 raw dwords);
// if (this->0x221) { F += (this+0x235) (x87 FLD/FADD/FSTP per component);  0x004F86A0(this, F); }   // each module call is __thiscall, RET 4, arg F; results dropped
// if (this->0x1DD) 0x004F8390(this, F);  if (0x1E9) 0x004F8200;  if (0x201) 0x004F7C40;  if (0x209) 0x004F8050;  if (0x20D) 0x004F7E50;  if (0x211) 0x004F84E0;  if (0x241) 0x004F8BC0;
// 0x005C1F50 (ECX = F, EDX = this+0x1A7: F *= that, x87, custom register convention) (real code);
// if (this->0x126 == 0) 0x004F7210(this, F, this->0x111, this->0x115);                              // RET 12, ECX = this (not read by the callee)
// sysv = g_pSysInterface->0x40;  this[0x143..0x14B] = this[0x137..0x13F] (3 raw dwords);  0x004F7310(this, this+0x137, this+0x177, F, sysv);       // RET 16
// r74 = owner.vf29(this+0x137);  (EAX at the call = the owner's vtable pointer; the callee may leave it)
// EAX := (r74 & ~0xFF) | this->0x125;                                                                // `mov al,[0x125]`
// if (this->0x125 != 0) {
//     if (this->0x1C9 != 0 || this->0x1BF != 0) {                                                    // EAX := 0x1C9 (nonzero), or `mov al,[0x1BF]` after the zero load; both zero -> EAX = 0, skip
//         G = this+0x183;  0x005C1F10(G) (negate vec3, real);  r7500 = 0x004F7500(this, this+0x14F, G, F);  0x005C1F10(G);          // RET 12; EAX stays = r7500 (5C1F10 does not write EAX)
//         EAX := this->0x12B(re-read).vf28(this+0x14F);                                              // EAX at the call = r7500
//     } else EAX := 0
// }
// 0x005C1EF0(this+0x19B, 0.5f);  0x005C1EF0(F, 0.5f);  this+0x19B += F  (x87);  return EAX;          // 0x005C1EF0 / x87 code does not write EAX
// So EAX at the RET is one of: 0, (r74 & ~0xFF) [byte 0x125 == 0], 0 [0x1C9 == 0 and 0x1BF == 0], or the vf28 result. r74 and r28 keep the original's entry EAX semantics through the naked thunk
// ZBoid_vf085_CallThisEax1 (ECX, EAX and the stack argument loaded like the original: the callee may leave EAX untouched or write only AL).
// Global read: 0x006A8C64 (pointer, 1 read).
// Verified in the function lab (tests/lab/ZBoid_vf085.cpp, FNLAB_PC 24/53/64). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; push a1 ; call fn  -- an original __thiscall method with ONE stack argument (RET 4) that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZBoid_vf085_CallThisEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        push dword ptr [esp + 16]       // a1
        mov  edx, [esp + 8]             // fn
        mov  ecx, [esp + 12]            // ecxv
        mov  eax, [esp + 16]            // eaxIn
        call edx
        ret  16
    }
}
inline uint32_t u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline uintptr_t vslot(const void* obj, unsigned slot) { return rd<uint32_t>(rdp(obj, 0), slot * 4u); }
// dst[i] = a[i] + b[i]   (FLD / FADD / FLD / FADD / FLD / FADD / FXCH ST2 / FSTP x3)
__declspec(noinline) void ZBoid_vf085_AddVec(float* dst, const float* a, const float* b) {
    __asm {
        mov  ecx, a
        mov  edx, b
        mov  eax, dst
        fld  dword ptr [ecx]
        fadd dword ptr [edx]
        fld  dword ptr [ecx + 4]
        fadd dword ptr [edx + 4]
        fld  dword ptr [ecx + 8]
        fadd dword ptr [edx + 8]
        fxch st(2)
        fstp dword ptr [eax]
        fstp dword ptr [eax + 4]
        fstp dword ptr [eax + 8]
    }
}
// 0x005C1F50 and friends: x87 callees with a custom register convention (ECX, EDX): the original code runs for real.
__declspec(noinline) void ZBoid_vf085_CallEcxEdx(uintptr_t fn, void* ecxv, void* edxv) {
    __asm {
        mov  ecx, ecxv
        mov  edx, edxv
        mov  eax, fn
        call eax
    }
}
} // namespace

uint32_t __fastcall ZBoid_vf085(void* self, void* /*edx*/) {
    uint8_t* const t = (uint8_t*)self;
    h2::callThis<uint32_t>(0x0047F300, self);
    if (rd<uint32_t>(self, 0x1C9) == 0 && rd<uint8_t>(self, 0x1BF) == 0) return 0u;
    uint8_t* const ebp = t + 0x14F;
    h2::callThis<uint32_t>(0x005BCC90, rdp(rdp(self, 0x12B), 0x8), ebp);
    uint8_t* const ebx = t + 0x137;
    h2::callThis<uint32_t>(0x005BCC70, rdp(rdp(self, 0x12B), 0x8), ebx);
    uint8_t* const edi = t + 0x18F;
    wr<uint32_t>(edi, 0, rd<uint32_t>(self, 0x1B3));
    wr<uint32_t>(edi, 4, rd<uint32_t>(self, 0x1B7));
    wr<uint32_t>(edi, 8, rd<uint32_t>(self, 0x1BB));
    if (rd<uint32_t>(self, 0x221) != 0) {
        ZBoid_vf085_AddVec((float*)edi, (const float*)edi, (const float*)(t + 0x235));
        h2::callThis<uint32_t>(0x004F86A0, self, edi);
    }
    if (rd<uint32_t>(self, 0x1DD) != 0) h2::callThis<uint32_t>(0x004F8390, self, edi);
    if (rd<uint32_t>(self, 0x1E9) != 0) h2::callThis<uint32_t>(0x004F8200, self, edi);
    if (rd<uint32_t>(self, 0x201) != 0) h2::callThis<uint32_t>(0x004F7C40, self, edi);
    if (rd<uint32_t>(self, 0x209) != 0) h2::callThis<uint32_t>(0x004F8050, self, edi);
    if (rd<uint32_t>(self, 0x20D) != 0) h2::callThis<uint32_t>(0x004F7E50, self, edi);
    if (rd<uint32_t>(self, 0x211) != 0) h2::callThis<uint32_t>(0x004F84E0, self, edi);
    if (rd<uint32_t>(self, 0x241) != 0) h2::callThis<uint32_t>(0x004F8BC0, self, edi);
    ZBoid_vf085_CallEcxEdx(h2::resolveCall(0x005C1F50), edi, t + 0x1A7);
    if (rd<uint8_t>(self, 0x126) == 0) {
        const uint32_t a115 = rd<uint32_t>(self, 0x115);
        const uint32_t a111 = rd<uint32_t>(self, 0x111);
        h2::callThis<uint32_t>(0x004F7210, self, edi, a111, a115);
    }
    const uint32_t sysv = rd<uint32_t>(h2::gp(0x006A8C64), 0x40);
    wr<uint32_t>(self, 0x143, rd<uint32_t>(ebx, 0));
    wr<uint32_t>(self, 0x147, rd<uint32_t>(ebx, 4));
    wr<uint32_t>(self, 0x14B, rd<uint32_t>(ebx, 8));
    h2::callThis<uint32_t>(0x004F7310, self, ebx, t + 0x177, edi, sysv);
    uint32_t eax;
    {
        const void* owner = rdp(self, 0x12B);
        const uint32_t vt = rd<uint32_t>(owner, 0);
        const uint32_t r74 = ZBoid_vf085_CallThisEax1(vslot(owner, 29), u32(owner), vt, u32(ebx));
        const uint32_t b125 = rd<uint8_t>(self, 0x125);
        eax = (r74 & 0xFFFFFF00u) | b125;
        if (b125 != 0) {
            const uint32_t e1c9 = rd<uint32_t>(self, 0x1C9);
            bool go = true;
            if (e1c9 != 0) {
                eax = e1c9;
            } else {
                const uint32_t al = rd<uint8_t>(self, 0x1BF);
                eax = al;                                  // EAX was 0 (the failed test), AL replaced
                if (al == 0) go = false;
            }
            if (go) {
                uint8_t* const G = t + 0x183;
                ZBoid_vf085_CallEcxEdx(h2::resolveCall(0x005C1F10), G, nullptr);
                const uint32_t r7500 = h2::callThis<uint32_t>(0x004F7500, self, ebp, G, edi);
                ZBoid_vf085_CallEcxEdx(h2::resolveCall(0x005C1F10), G, nullptr);
                const void* o2 = rdp(self, 0x12B);
                eax = ZBoid_vf085_CallThisEax1(vslot(o2, 28), u32(o2), r7500, u32(ebp));
            }
        }
    }
    uint8_t* const esi = t + 0x19B;
    h2::callThis<uint32_t>(0x005C1EF0, esi, 0x3F000000u);
    h2::callThis<uint32_t>(0x005C1EF0, edi, 0x3F000000u);
    ZBoid_vf085_AddVec((float*)esi, (const float*)esi, (const float*)edi);
    return eax;
}

} // namespace h2::impl
