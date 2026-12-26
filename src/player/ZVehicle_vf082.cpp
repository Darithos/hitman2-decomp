// ZVehicle vtable slot 82 -- 0x00595440 -- vehicle initialisation: base init, copy two vec3 values from the object at this->0x8 into this+0x1A8 / +0x1B4, nudge the second one by two .rdata offsets, then (if the system interface's object at +0x189C exists) look up two ids through its vf24 and store the results at this+0x25E / +0x262.
//
//   uint32_t __thiscall ZVehicle_vf082(ZVehicle* this);          // plain RET; EAX = the vf24 result (stored at +0x262), or the second 0x005BCC30 result when [g+0x189C] == 0
//
// 0x00592600(this);                                              // base init, __thiscall, no stack args, plain RET, result ignored
// 0x005BCC30(this->0x8 /*ECX*/, this + 0x1A8);                   // copies the vec3 at [ECX+0x40..0x48] to the destination; RET 4, returns the destination (full EAX)
// r = 0x005BCC30(this->0x8 /*re-read*/, this + 0x1B4);           // the result r stays in EAX
// this->0x1B4 += [0x00641A60]; this->0x1B8 += [0x00641A60]; this->0x1BC += [0x00640848];      // fld m32 ; fadd m32 ; fstp m32 (x87, an __asm helper: precision control / NaNs)
// o = [0x006A8C64]->0x189C;                                      // g_pSysInterface (POINTER, read unchecked); o is tested
// if (o == 0) return r;                                          // EAX at the `jz`: still r
// this->0x25E = o.vf24(this->0xEA /*unaligned dword*/, 0x00696564);                // call [vt+0x60], 2 stack args; the vtable of o is read at the call
// o = [0x006A8C64]->0x189C /*re-read, NOT tested again*/;
// this->0x262 = o.vf24(this->0xEA /*re-read*/, 0x0069655C);   return that result;
//
// EAX AT THE RET: the second vf24 result. Callee-EAX: vf24 has two targets over all classes (0x0043BF30, 0x005AE4A0), neither leaves EAX untouched (audit_callee_eax logic: not leaky); 0x005BCC30 is
// `mov eax,[esp+4] ... ret 4` (the destination pointer, full EAX); 0x00592600's result is ignored. The string ids 0x00696564 / 0x0069655C are addresses into .data (address-of immediates, passed as values).
// Global read: 0x006A8C64 (pointer, three times: the first one's object is null-tested, the later ones are not). Verified in the function lab (tests/lab/ZVehicle_vf082.cpp), also at FNLAB_PC=24/53/64. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// fld dword [a] ; fadd dword [k] ; fstp dword [dst]
__declspec(noinline) void Veh082_AddStore(const void* a, const void* k, void* dst) {
    __asm {
        mov  eax, a
        mov  ecx, k
        mov  edx, dst
        fld  dword ptr [eax]
        fadd dword ptr [ecx]
        fstp dword ptr [edx]
    }
}
inline uint32_t Veh082_Bits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZVehicle_vf082(void* self, void* /*edx*/) {
    uint8_t* const p = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x00592600, self);
    h2::callThis<uint32_t>(0x005BCC30, h2::rdp(self, 8), Veh082_Bits(p + 0x1A8));
    const uint32_t r = h2::callThis<uint32_t>(0x005BCC30, h2::rdp(self, 8), Veh082_Bits(p + 0x1B4));
    Veh082_AddStore(p + 0x1B4, h2::gaddr(0x00641A60), p + 0x1B4);
    Veh082_AddStore(p + 0x1B8, h2::gaddr(0x00641A60), p + 0x1B8);
    Veh082_AddStore(p + 0x1BC, h2::gaddr(0x00640848), p + 0x1BC);
    void* o = h2::rdp(h2::gp(0x006A8C64), 0x189C);
    if (o == nullptr) return r;
    uint32_t e = h2::vcall<uint32_t>(o, 24, h2::rd<uint32_t>(self, 0xEA), Veh082_Bits(h2::gaddr(0x00696564)));
    h2::wr<uint32_t>(self, 0x25E, e);
    o = h2::rdp(h2::gp(0x006A8C64), 0x189C);
    e = h2::vcall<uint32_t>(o, 24, h2::rd<uint32_t>(self, 0xEA), Veh082_Bits(h2::gaddr(0x0069655C)));
    h2::wr<uint32_t>(self, 0x262, e);
    return e;
}

} // namespace h2::impl
