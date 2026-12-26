// ZAllocMany vtable slot 190 -- 0x0042C430 -- apply a "mode" (1 / 2 / 4 / 0x20 / 0x38 bits...) to this: print a name through the helper strings in the filtered cases, otherwise save fields, set them from
// the arguments, (re)build the allocation-statistics record at this+0x30 and either keep the new state or restore the saved fields.
//
//   uint32_t __thiscall ZAllocMany_vf190(ZAllocMany* this, uint32_t mode, uint32_t a2, uint32_t a3);        // RET 0xC; EAX = 1 (most paths) or 0 (see below), always a full write
//
// MSVC 6 C++ exception frame (push -1 / handler 0x0062C006 / fs:[0]) NOT reproduced (not observable except while unwinding an exception); its state dword (frame+0x12C) is dead.
// Frame: `sub esp,0x114` = 0x114 bytes of locals, ONE byte array F[0x114] with the listing's layout (offset X <-> F[X-0x10]): +0x10 saved [this+0x3C], +0x14 saved word [this+0x4C] (zero-extended), +0x18 saved
// [this+0x40], +0x1C saved [this+0x44], +0x20 the object ctx = 0x00424330(...) result, +0x24 and +0xA4 two 0x80-byte string temporaries (the value-returning virtual call gets the address of the temporary itself
// as hidden pointer; it is destroyed with 0x005B28D0 afterwards). R2: the temporaries are the only frame pointers handed to callees; the original reserves 0x80 bytes for each, as here.
//
// if (mode == 1) { if (byte(this+8) & 4) return 1; }  else if (mode == 2) { if (byte(this+8) & 8) return 1; }
// ctx = 0x00424330(g_pSysInterface->0x98, this->0x48);                         // __thiscall, 1 arg (RET 4)
// d = this->8 & 4;
// if (d == 0 && (byte(this+0x20) & 1) && !(mode & 1)) {                          // (1) mode 0 / 2 / 4 / 6 / ... with the "named" bit
//     if (mode == 4) return 1;
//     s = ctx->vf113(&tmp@0x24, 1);  0x005B3060(s);  0x005B28D0(&tmp@0x24);  return 1;     // slot 113 (0x1C4), RET 8; both helpers __thiscall, no args
// }
// if (mode == 4) { if ((byte(this+0x20) & 5) == 0) return 0;  if (d == 0) return 0; }
// else if (d == 0 && (byte(this+0x20) & 1) && mode != 1) {                       // (2) like (1) for odd modes != 1
//     s = ctx->vf113(&tmp@0xA4, 1);  0x005B3060(s);  0x005B28D0(&tmp@0xA4);  return 1;
// }
// apply: save [this+0x40], word [this+0x4C], [this+0x44], [this+0x3C];  [this+0x40] = a2;  [this+0x44] = a3;  [this+0x3C] = mode;  0x005C09F0(this+0x34, [this+0x38]) (`mov [ecx],arg`);  word [this+0x4C] = (uint16)a3;
// if (g5c->0xC == 0 && this->0x30 != 0) this->0x30 = 0;                          // g5c = [0x006A8C5C]
// ebp = mode & 0x38;
// ebx = (ebp != 0 && g5c->0xC != 0) ? g_pSysInterface->vf75("...", 0x85) : saved [this+0x3C];       // slot 75 (0x12C): (const char* 0x00684AFC, 0x85), result kept as a 32-bit int
// this->vf14(this+0x2C);                                                          // slot 14 (0x38), result ignored
// if (0x00424330(g_pSysInterface->0x98, this->0x48) == 0) return 0;               // `test eax,eax ; jz` -> EAX = 0 (the callee's full EAX tested)
// if (ebp != 0 && g5c->0xC != 0) {
//     ebp = g_pSysInterface->vf75("...", 0x95) - ebx;
//     if (this->0x30 == 0) {                                                       // build the record: allocator = g5c->0xC, slot 1 (RET 4, 1 arg 0)
//         rec = (g5c->0xC)->vf1(0) - 4;  this->0x30 = rec;  zero 6 dwords at rec (rep stosd, DF clear);  rec->8 = this->0x48;
//         r = g58->vf7(this);   // slot 7 (0x1C), RET 4, EAX tested zero only; EAX at the call = the rec pointer (see below)
//         if (r != 0) e = 0;
//         else if (g58->8 != 0 && g58->0xC <= this && this < g58->0x10) e = fn(this) (`call eax`, ECX = this, EAX = fn at the call; the full EAX result is stored);
//         else { if (this[-1] == 0) g58->vf41(this);  e = this[-1]; }               // slot 41 (0xA4), RET 4, result ignored; this[-1] = the dword before the object
//         rec = this->0x30; rec->0xC = e; this->0x30->4 = mode(arg 1, from the stack); this->0x30->0x10 = this->4;
//     }
//     this->0x30->0 += ebp;
// }
// al = byte(this+0x3C);  if (al & 1) this->8 |= 4;  if (al & 2) this->8 |= 8;
// if (byte(this+8) & 1) { this->3C = 4;  this->vf14(this+0x2C);  this->8 |= 0x100;  this->vf16(ctx); }       // slot 16 (0x40), RET 4, result ignored (leaky targets, never read here)
// else { restore [this+0x40], [this+0x44], word [this+0x4C], [this+0x3C] from the saved slots }
// return 1;
//
// EAX AT THE RET: 1 or 0 (`mov eax,1` / `xor eax,eax` / the tested-zero EAX), a full write: no callee EAX reaches the result. Callee-EAX audit for the values that ARE used: slot 7 of g58 (an object of unknown
// class, 14 distinct targets, THREE are leaky per tools/audit_callee_eax.py: 0x43BC70, 0x561DB0, 0x5953F0) is called through a naked thunk with EAX = [this+0x30] like the original (a callee that returns without
// writing EAX makes the original take the `eax != 0` branch); the `call eax` of the function pointer [g58+8] likewise (EAX = the pointer; its result is stored into the record, so a callee that leaves EAX
// untouched stores the pointer itself); slot 75 / slot 1 / slot 14 / slot 41 / slot 113 and 0x00424330 write all of EAX (audit), slot 16's result is ignored.
// Globals: 0x006A8C58 (pointer, read only on the record-building path), 0x006A8C5C (pointer, re-read before every use as in the original; [g5c+0xC] is the allocator object), 0x006A8C64 (g_pSysInterface, ->0x98).
// Unchecked by the lab: the real callees (all mocked; the string helpers are SEH-framed), what the real callees write into the frame beyond the string temporaries (the mocks write the whole 0x80 bytes), the EH
// unwinding, the direction flag (assumed clear for the rep stosd). The original saves/restores EBX/EBP/ESI/EDI; ours leaves them to the ABI.
// Verified in the function lab (tests/lab/ZAllocMany_vf190.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline void* PW(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
// g58->vf7(this): `mov ecx,[g58] ; mov edx,[ecx] ; push esi ; call [edx+0x1c]` with EAX = [this+0x30] at the call
__declspec(naked) uint32_t __stdcall ZAllocMany_vf190_CallSlot7Eax(void* obj, uint32_t eaxIn, uint32_t arg) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push dword ptr [esp + 12]
        call dword ptr [edx + 0x1C]
        ret  12
    }
}
// fn(this): `mov ecx,esi ; call eax` with EAX = fn
__declspec(naked) uint32_t __stdcall ZAllocMany_vf190_CallFnEax(uint32_t fn, void* ecx) {
    __asm {
        mov  eax, [esp + 4]
        mov  ecx, [esp + 8]
        call eax
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZAllocMany_vf190(void* self, void* /*edx*/, uint32_t mode, uint32_t a2, uint32_t a3) {
    uint8_t F[0x114];                                              // the original's local area: listing offset X <-> F[X - 0x10]
    auto at = [&](uint32_t x) -> uint8_t* { return F + (x - 0x10); };

    if (mode == 1u) {
        if ((rd<uint8_t>(self, 0x8) & 4u) != 0u) return 1u;
    } else if (mode == 2u) {
        if ((rd<uint8_t>(self, 0x8) & 8u) != 0u) return 1u;
    }
    const uint32_t id48 = rd<uint32_t>(self, 0x48);
    void* const ctx = PW(h2::callThis<uint32_t>(0x00424330, rdp(h2::gp(0x006A8C64), 0x98), id48));
    const uint32_t d = rd<uint32_t>(self, 0x8) & 4u;
    wr<uint32_t>(at(0x20), 0, A(ctx));
    if (d == 0u && (rd<uint8_t>(self, 0x20) & 1u) != 0u && (mode & 1u) == 0u) {
        if (mode == 4u) return 1u;
        const uint32_t s = h2::vcall<uint32_t>(ctx, 113, at(0x24), 1u);
        h2::callThis<uint32_t>(0x005B3060, PW(s));
        h2::callThis<uint32_t>(0x005B28D0, at(0x24));
        return 1u;
    }
    if (mode == 4u) {
        if ((rd<uint8_t>(self, 0x20) & 5u) == 0u) return 0u;
        if (d == 0u) return 0u;
    } else if (d == 0u && (rd<uint8_t>(self, 0x20) & 1u) != 0u && mode != 1u) {
        const uint32_t s = h2::vcall<uint32_t>(ctx, 113, at(0xA4), 1u);
        h2::callThis<uint32_t>(0x005B3060, PW(s));
        h2::callThis<uint32_t>(0x005B28D0, at(0xA4));
        return 1u;
    }

    // apply
    const uint32_t sv40 = rd<uint32_t>(self, 0x40);
    const uint32_t sv4c = rd<uint16_t>(self, 0x4C);
    const uint32_t sv44 = rd<uint32_t>(self, 0x44);
    wr<uint32_t>(at(0x18), 0, sv40);
    const uint32_t sv3c = rd<uint32_t>(self, 0x3C);
    wr<uint32_t>(at(0x14), 0, sv4c);
    const uint32_t v38 = rd<uint32_t>(self, 0x38);
    wr<uint32_t>(at(0x1C), 0, sv44);
    wr<uint32_t>(at(0x10), 0, sv3c);
    wr<uint32_t>(self, 0x40, a2);
    wr<uint32_t>(self, 0x44, a3);
    wr<uint32_t>(self, 0x3C, mode);
    h2::callThis<uint32_t>(0x005C09F0, static_cast<uint8_t*>(self) + 0x34, v38);
    wr<uint16_t>(self, 0x4C, static_cast<uint16_t>(a3));

    if (rd<uint32_t>(h2::gp(0x006A8C5C), 0xC) == 0u) {
        if (rd<uint32_t>(self, 0x30) != 0u) wr<uint32_t>(self, 0x30, 0u);
    }
    uint32_t ebp = mode & 0x38u;
    uint32_t ebx;
    if (ebp != 0u && rd<uint32_t>(h2::gp(0x006A8C5C), 0xC) != 0u) {
        ebx = h2::vcall<uint32_t>(h2::gp(0x006A8C64), 75, A(h2::gaddr(0x00684AFC)), 0x85u);
    } else {
        ebx = rd<uint32_t>(at(0x10), 0);
    }
    const uint32_t id48b = rd<uint32_t>(self, 0x48);
    h2::vcall<uint32_t>(self, 14, static_cast<uint8_t*>(self) + 0x2C);
    if (h2::callThis<uint32_t>(0x00424330, rdp(h2::gp(0x006A8C64), 0x98), id48b) == 0u) return 0u;

    if (ebp != 0u && rd<uint32_t>(h2::gp(0x006A8C5C), 0xC) != 0u) {
        ebp = h2::vcall<uint32_t>(h2::gp(0x006A8C64), 75, A(h2::gaddr(0x00684AFC)), 0x95u) - ebx;
        if (rd<uint32_t>(self, 0x30) == 0u) {
            const uint32_t got = h2::vcall<uint32_t>(rdp(h2::gp(0x006A8C5C), 0xC), 1, 0u);
            const uint32_t rec = got - 4u;
            wr<uint32_t>(self, 0x30, rec);
            for (uint32_t k = 0; k < 6; ++k) *reinterpret_cast<volatile uint32_t*>(static_cast<uint8_t*>(PW(rec)) + 4 * k) = 0u;     // rep stosd x 6
            wr<uint32_t>(rdp(self, 0x30), 0x8, rd<uint32_t>(self, 0x48));
            const uint32_t recNow = rd<uint32_t>(self, 0x30);
            void* const g58 = h2::gp(0x006A8C58);
            uint32_t e;
            if (ZAllocMany_vf190_CallSlot7Eax(g58, recNow, A(self)) != 0u) {
                e = 0u;
            } else {
                void* const g = h2::gp(0x006A8C58);
                const uint32_t fn = rd<uint32_t>(g, 0x8);
                if (fn != 0u && rd<uint32_t>(g, 0xC) <= A(self) && A(self) < rd<uint32_t>(g, 0x10)) {
                    e = ZAllocMany_vf190_CallFnEax(fn, self);
                } else {
                    if (rd<uint32_t>(static_cast<uint8_t*>(self) - 4, 0) == 0u) h2::vcall<uint32_t>(g, 41, A(self));
                    e = rd<uint32_t>(static_cast<uint8_t*>(self) - 4, 0);
                }
            }
            wr<uint32_t>(rdp(self, 0x30), 0xC, e);
            wr<uint32_t>(rdp(self, 0x30), 0x4, mode);
            wr<uint32_t>(rdp(self, 0x30), 0x10, rd<uint32_t>(self, 0x4));
        }
        wr<uint32_t>(rdp(self, 0x30), 0, rd<uint32_t>(rdp(self, 0x30), 0) + ebp);
    }

    const uint32_t m = rd<uint32_t>(self, 0x3C);
    if ((m & 1u) != 0u) wr<uint32_t>(self, 0x8, rd<uint32_t>(self, 0x8) | 4u);
    if ((m & 2u) != 0u) wr<uint32_t>(self, 0x8, rd<uint32_t>(self, 0x8) | 8u);
    if ((rd<uint8_t>(self, 0x8) & 1u) != 0u) {
        wr<uint32_t>(self, 0x3C, 4u);
        h2::vcall<uint32_t>(self, 14, static_cast<uint8_t*>(self) + 0x2C);
        const uint32_t fl = rd<uint32_t>(self, 0x8) | 0x100u;
        const uint32_t ctxSaved = rd<uint32_t>(at(0x20), 0);
        wr<uint32_t>(self, 0x8, fl);
        h2::vcall<uint32_t>(self, 16, ctxSaved);
        return 1u;
    }
    const uint32_t r40 = rd<uint32_t>(at(0x18), 0);
    const uint32_t r44 = rd<uint32_t>(at(0x1C), 0);
    const uint16_t r4c = static_cast<uint16_t>(rd<uint32_t>(at(0x14), 0));
    const uint32_t r3c = rd<uint32_t>(at(0x10), 0);
    wr<uint32_t>(self, 0x40, r40);
    wr<uint32_t>(self, 0x44, r44);
    wr<uint16_t>(self, 0x4C, r4c);
    wr<uint32_t>(self, 0x3C, r3c);
    return 1u;
}

} // namespace h2::impl
