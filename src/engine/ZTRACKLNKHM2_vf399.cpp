// ZTRACKLNKHM2 vtable slot 399 ("SendHitAndReact") -- 0x0050BE80 -- logs/sends a hit record through vf70, and, unless vf337 reports it handled, scales a per-hit-type factor by this->0x7A5 and
// hands it to vf204.
//
//   uint32_t __thiscall ZTRACKLNKHM2_vf399(ZTRACKLNKHM2* this, Hit* a1);    // RET 4; EAX = vf337's non-zero result, or vf204's result
//
//   vt0 = this->vtable;                                       // `mov ebx,[esi]`: read BEFORE the call below and used for vf70 (stale if the call changes the vtable pointer)
//   r = 0x004206E0([[0x006A8C64]+0x98], 0x0068C620, 0, 0x0068E0BC, 0x000005AC);   // thiscall RET 16: FOUR stack arguments (two are ADDRESSES of globals); EAX at the call = [0x006A8C64]
//   vt0.vf70(r, a1, 0);                                       // `[ebx+0x118]`: THREE stack args (the call above pops four of the six pushed values, the remaining two (a1, 0) are the last two of this call), RET 12
//   z = this.vf337();                                         // [vtable+0x544] re-read, no arguments, EAX at the call = vf70's result; the FULL EAX is tested
//   if (z != 0) return z;                                     // `jnz` straight to the epilogue: EAX = z
//   this.vf203(1, 1, 0);                                      // [vtable+0x32C], three stack args (pushed 0, 1, 1), RET 12, result dead
//   k = a1->0x24 (dword): c = table[k]  for k <= 12, else default       // jump table at 0x0050BF6C; constants (float, .rdata): 0 -> 0x63B7F0, 1 -> 0x63B7E8, 2/3/default -> 0x63FEE4, 4 -> 0x645E3C,
//                                                             //   5/6 -> 0x63B85C, 7 -> 0x63B868, 8/10 -> 0x63B87C, 9 -> 0x63FED4, 11 -> 0x63B7E8, 12 -> 0x63B7F0
//   if (a1->0x2C == 2) c = 0x640844;                          // dword compare
//   if (byte [0x006AFB6D] != 0) c = 0x63FC90;                 // global byte, read after the compare
//   f = (c * this->0x7A5(float, unaligned)) * *(float*)0x63F4BC;   // fld c; fmul [esi+0x7A5]; fmul [0x63F4BC]; fstp float: x87 chain in an __asm helper (live precision control, signalling NaNs)
//   return this.vf204(a1, a1 + 0xC, f);                       // [vtable+0x330] re-read; THREE stack args (a1, a1+0xC, float bits), RET 12; EAX at the call = a1 + 0xC
//
// EAX AT THE RET: vf337's result when non-zero (full EAX, tested), else vf204's result. Targets (ZTRACKLNKHM2 is the only holder; data/vtables_raw.json + exe bytes): slot 70 = 0x0043E4A0 (RET 12), slot 337 =
// 0x00465500 (RET 0), slot 203 = 0x0046A610 (RET 12), slot 204 = 0x00470780 (`mov eax,[esp+0xC]; mov ecx,[ecx+0x6C]; mov [esp+0xC],eax; jmp 0x00613860`, RET 12; its first instruction writes EAX), 0x004206E0
// RET 16; none leaky per tools/audit_callee_eax.py. Even so vf337 and vf204 are called through naked thunks that load ECX and EAX like the original (EAX = vf70's result / a1 + 0xC), the lab mocks
// are naked pass-throughs returning their entry EAX half of the time.
// Globals: 0x006A8C64 (pointer, read once), 0x006AFB6D (byte, read once); address-of 0x0068C620 / 0x0068E0BC are passed to 0x004206E0 (h2::gaddr).
// Unchecked by the lab: the real callees (mocked) and the stack depth seen by them; the .rdata constants are read for real in both versions.
// Verified in the function lab (tests/lab/ZTRACKLNKHM2_vf399.cpp) at several FNLAB_PC settings. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,ecxv ; mov eax,eaxIn ; call fn  -- no stack arguments
__declspec(naked) uint32_t __stdcall ZTRACKLNKHM2_vf399_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
// THREE stack arguments (RET 12 callee), first argument a0 on top
__declspec(naked) uint32_t __stdcall ZTRACKLNKHM2_vf399_CallEax3(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a0, uint32_t a1, uint32_t a2) {
    __asm {
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        mov  edx, [esp + 16]
        mov  ecx, [esp + 20]
        mov  eax, [esp + 24]
        call edx
        ret  24
    }
}
// float bits of (c * [self+0x7A5]) * [0x63F4BC] computed with the original's x87 instructions
__declspec(noinline) uint32_t ZTRACKLNKHM2_vf399_Scale(uint32_t constAddr, const void* self) {
    uint32_t bits;
    __asm {
        mov   eax, constAddr
        mov   ecx, self
        fld   dword ptr [eax]
        fmul  dword ptr [ecx + 0x7A5]
        fmul  dword ptr ds:[0x0063F4BC]
        fstp  dword ptr [bits]
    }
    return bits;
}
uint32_t ConstFor(uint32_t k) {
    switch (k) {
        case 0: case 12: return 0x0063B7F0u;
        case 1: case 11: return 0x0063B7E8u;
        case 4: return 0x00645E3Cu;
        case 5: case 6: return 0x0063B85Cu;
        case 7: return 0x0063B868u;
        case 8: case 10: return 0x0063B87Cu;
        case 9: return 0x0063FED4u;
        default: return 0x0063FEE4u;                    // 2, 3 and everything above 12
    }
}
} // namespace

uint32_t __fastcall ZTRACKLNKHM2_vf399(void* self, void* /*edx*/, uint32_t a1) {
    void* const sys = h2::gp(0x006A8C64);
    const uint32_t vt0 = h2::rd<uint32_t>(self, 0);
    const uint32_t r = h2::callThis<uint32_t>(0x004206E0, h2::rdp(sys, 0x98), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x0068C620))), 0u,
                                              static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x0068E0BC))), 0x5ACu);
    const uint32_t fn70 = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt0)), 0x118);
    const uint32_t r70 = reinterpret_cast<uint32_t(__thiscall*)(void*, uint32_t, uint32_t, uint32_t)>(static_cast<uintptr_t>(fn70))(self, r, a1, 0u);
    const uint32_t fn337 = h2::rd<uint32_t>(h2::rdp(self, 0), 0x544);
    const uint32_t z = ZTRACKLNKHM2_vf399_CallEax0(fn337, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), r70);
    if (z != 0u) return z;
    h2::vcall<uint32_t>(self, 203, 1u, 1u, 0u);
    void* const rec = reinterpret_cast<void*>(static_cast<uintptr_t>(a1));
    uint32_t ca = ConstFor(h2::rd<uint32_t>(rec, 0x24));
    if (h2::rd<uint32_t>(rec, 0x2C) == 2u) ca = 0x00640844u;
    if (h2::g<uint8_t>(0x006AFB6D) != 0) ca = 0x0063FC90u;
    const uint32_t fbits = ZTRACKLNKHM2_vf399_Scale(ca, self);
    const uint32_t fn204 = h2::rd<uint32_t>(h2::rdp(self, 0), 0x330);
    return ZTRACKLNKHM2_vf399_CallEax3(fn204, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), a1 + 0xCu, a1, a1 + 0xCu, fbits);
}

} // namespace h2::impl
