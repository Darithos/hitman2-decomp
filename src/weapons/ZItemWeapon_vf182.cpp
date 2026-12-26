// ZItemWeapon vtable slot 182 -- 0x00476DA0 -- (x87) after the helper 0x00476CF0 found something for `arg`, advance the timing record of the object it names by the time elapsed since the last tick.
//
//   uint32_t __thiscall ZItemWeapon_vf182(ZItemWeapon* this, uint32_t arg);          // RET 4; EAX = r (the result of 0x00476CF0, kept in EBP)
//
// r = 0x00476CF0(this /*ECX*/, arg);                                           // __thiscall, 1 stack arg (RET 4); it starts with `xor eax,eax` and ends with the result of its last call
// if (r == 0) return 0;
// s = 0x004242C0([g_pSysInterface]->0x98 /*ECX, unused by the callee*/, r);    // RET 4; reads g_pSysInterface itself, returns 0 or ([sys+0x189C]->vf64(r)); EAX at the call = r
// if (s == 0) return r;
// w = this->vf203();                                                           // vtable +0x32C, no stack arg; EAX at the call = s
// t = [g_pSysInterface]->vf73(0x0068727C /*address of a global*/, 0x9AA);      // vtable +0x124, 2 stack args (RET 8): a DOUBLE in ST0; the global is RE-READ (second read); EAX at the call = sys' vtable ptr
// d = t - double[0x0063FCA8];  /* FSUB m64, FSTP m64 into the frame (x87: the live precision control rounds the difference) */
// n = w->vf199();                                                              // vtable +0x31C, no stack arg; EAX at the call = the EAX the vf73 call returned
// e = __ftol((double)(int)n * d);                                              // FILD m32 ; FMUL m64 [d] ; call 0x005A145C (__ftol: ST0 -> EAX)
// s->0x58 = e - s->0x5C;  s->0x5C = e;                                         // old +0x5C read first
// if (this->0xA6 != 0) s->0x78 = 0x3F000000;                                   // 0.5f
// return r;                                                                    // `mov eax,ebp`
//
// Callee-EAX: vf203 (result w is dereferenced) and vf199 (result n is converted by FILD) are virtual methods that may return without writing EAX: naked thunks preload ECX/EAX like the original
// (EAX = s, resp. EAX = whatever the vf73 call returned: that call's EAX is captured too, because the original feeds it through). 0x00476CF0's EAX is determined inside the callee
// (`xor eax,eax` at its start, the result of its last call after that), 0x004242C0 starts with `mov eax,[0x6A8C64]` before its tail jump, so neither depends on the caller's EAX.
// x87: the FSUB/FSTP, FILD/FMUL and the call to 0x005A145C are executed in __asm thunks exactly like the original, so every rounding / NaN behaviour comes from the same instructions.
// Global read: 0x006A8C64 (pointer, twice). Address-of: 0x0068727C. Verified in the function lab (tests/lab/ZItemWeapon_vf182.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,ecxv ; mov eax,eaxIn ; call fn   -- __thiscall virtual method WITHOUT stack arguments that may return without writing EAX
__declspec(naked) uint32_t __stdcall ItemWeaponVf182_Call0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
// push a2 ; push a1 ; mov ecx,ecxv ; mov eax,eaxIn ; call fn ; fsub qword ptr ds:[0063FCA8h] ; fstp qword ptr [*out]   -- the vf73 call: __thiscall, two stack args (RET 8), result in ST0;
// returns the EAX the callee left
__declspec(naked) uint32_t __stdcall ItemWeaponVf182_Time(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2, double* out) {
    __asm {
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        mov  edx, [esp + 12]
        mov  ecx, [esp + 16]
        mov  eax, [esp + 20]
        call edx
        fsub qword ptr ds:[0063FCA8h]
        mov  edx, [esp + 24]
        fstp qword ptr [edx]
        ret  24
    }
}
// fild dword [v] ; fmul qword [*d] ; call fn   -- fn = __ftol (ST0 -> EAX, plain RET)
__declspec(naked) uint32_t __stdcall ItemWeaponVf182_FtolMul(uintptr_t fn, int32_t v, const double* d) {
    __asm {
        mov  ecx, [esp + 12]
        fild dword ptr [esp + 8]
        fmul qword ptr [ecx]
        call dword ptr [esp + 4]
        ret  12
    }
}
uint32_t slotFn(const void* obj, unsigned slot) {
    return h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::rd<uint32_t>(obj, 0))), slot * 4);
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
void* bitsPtr(uint32_t v) { return reinterpret_cast<void*>(static_cast<uintptr_t>(v)); }
} // namespace

uint32_t __fastcall ZItemWeapon_vf182(void* self, void* /*edx*/, uint32_t arg) {
    const uint32_t me = ptrBits(self);
    const uint32_t r = h2::callThis<uint32_t>(0x00476CF0, self, arg);
    if (r == 0) return 0u;
    const uint32_t s = h2::callThis<uint32_t>(0x004242C0, h2::rdp(h2::gp(0x006A8C64), 0x98), r);
    if (s == 0) return r;
    const uint32_t w = ItemWeaponVf182_Call0(slotFn(self, 203), me, s);
    void* const sys = h2::gp(0x006A8C64);
    volatile double d;
    const uint32_t e73 = ItemWeaponVf182_Time(slotFn(sys, 73), ptrBits(sys), h2::rd<uint32_t>(sys, 0), ptrBits(h2::gaddr(0x0068727C)), 0x9AAu,
                                              const_cast<double*>(&d));
    const uint32_t n = ItemWeaponVf182_Call0(slotFn(bitsPtr(w), 199), w, e73);
    const uint32_t e = ItemWeaponVf182_FtolMul(h2::resolveCall(0x005A145C), static_cast<int32_t>(n), const_cast<const double*>(&d));
    void* const sp = bitsPtr(s);
    const uint32_t old = h2::rd<uint32_t>(sp, 0x5C);
    h2::wr<uint32_t>(sp, 0x5C, e);
    h2::wr<uint32_t>(sp, 0x58, e - old);
    if (h2::rd<uint8_t>(self, 0xA6) != 0) h2::wr<uint32_t>(sp, 0x78, 0x3F000000u);
    return r;
}

} // namespace h2::impl
