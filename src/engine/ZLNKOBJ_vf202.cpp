// ZLNKOBJ vtable slot 202 -- 0x0047D3D0 -- attach template `tmpl` (and caller value `a2`) to entry `idx` of the 24-byte entry table at this->0x1C. Refuses (returns the
// entry's current template pointer with AL = 0) when the entry's flag byte has bit 0/1 set and bit 0x400 of tmpl->0x14 and bit 0x800 of the current template's +0x14 are both set.
//
//   uint32_t __thiscall ZLNKOBJ_vf202(ZLNKOBJ* this, uint32_t unused, uint32_t a2, int idx, ZTmpl* tmpl);   // RET 0x10 (four stack arguments; the first is never read)
//
// this.vf170();                                                              // result ignored
// e = this->0x1C + idx * 24;
// if ((e->4 & 3) && (tmpl->0x14 & 0x400) && (e->0x14->0x14 & 0x800)) return e->0x14 & 0xFFFFFF00;       // `xor al,al`: EAX = the entry's old template pointer, AL cleared
// this.vf198(idx, 0);
// e->0xC = tmpl->0x10 ? idx * 0x1C + tmpl->0x10 : 0;   (tmpl->0x10 is read once, after vf198)
// e->4 |= 1;  e->0x14 = tmpl;  e->0x10 = a2;
// if (idx != 0) return (tmpl->0x10 & 0xFFFFFF00) | 1;                          // EAX still holds tmpl->0x10, `mov al,1`
// if (tmpl->0x4 == 0.0f) { callThis(0x005C2BE0, this + 0x81) /* identity matrix */;  this->0xA5 = this->0xA9 = this->0xAD = 0;  return 1; }   // xor eax,eax before the stores, then mov al,1
// local[4];  r = this->0x5C.vf3(a2, 1, this + 0xA5, local, tmpl->0x4 /* raw bits */);          // writes a 12-byte vector at +0xA5 and a 16-byte quaternion into `local`
// callFastcall(0x005C3B90, this + 0x81, local);                                   // quaternion -> 3x3 matrix; the callee never writes EAX
// return (r & 0xFFFFFF00) | 1;                                                   // so EAX is still the vf3 result, `mov al,1`
//
// x87: `fld [tmpl+4] ; fcomp 0.0f ; fnstsw ax ; test ah,0x44 ; jnp` = "equal" (also -0.0); NaN and the other orderings take the vf3 path. EAX never comes from the status word
// (it is overwritten by `xor eax,eax` / the vtable load on every path that reaches a ret). `local` is the original's 16-byte frame slot. Verified in tests/lab/ZLNKOBJ_vf202.cpp.
//
// EAX AT THE vf3 CALL (review fix, eax audit; HOOKED in the played set): the original calls `[EAX+0xC]` with EAX = the vtable pointer of the object at this->0x5C (`mov eax,[ecx]`; the
// pushes and LEAs in between do not write EAX), and the result r reaches the RET (through `mov al,1`). Some classes' slot 3 return without writing EAX (0x005ADF70 on one path, ...), which
// hands that vtable pointer back, so the ORIGINAL returns (vtable pointer & 0xFFFFFF00) | 1 there; a plain C++ call returns whatever EAX the compiler held. The call therefore goes
// through a naked thunk (ZLNKOBJ_vf202_CallEax5) that loads ECX = the object, EAX = its vtable pointer and pushes the five arguments like the original. The direct call 0x005C3B90 after it
// is NOT a problem: its code (read in the disassembly) never writes EAX, so the original's EAX there is still r and `(r & 0xFFFFFF00) | 1` is exact (audit false positive). The calls to
// vf170 / vf198 / 0x005C2BE0 have their results overwritten (`mov eax,[ebp+0x10]` / `xor eax,eax`) before they are used.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; push a5..a1 ; call fn   -- an original __thiscall method with FIVE stack arguments (RET 0x14) that may return without writing EAX.
// a1 is the first C argument (pushed last, at the lowest address); this thunk pops its own 8 dwords.
__declspec(naked) uint32_t __stdcall ZLNKOBJ_vf202_CallEax5(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5) {
    __asm {
        push dword ptr [esp + 32]       // a5   (each push moves ESP by 4, so the next lower argument sits at the same displacement)
        push dword ptr [esp + 32]       // a4
        push dword ptr [esp + 32]       // a3
        push dword ptr [esp + 32]       // a2
        push dword ptr [esp + 32]       // a1
        mov  edx, [esp + 24]            // fn
        mov  ecx, [esp + 28]            // ecxv
        mov  eax, [esp + 32]            // eaxIn
        call edx
        ret  32
    }
}
inline uint32_t u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZLNKOBJ_vf202(void* self, void* /*edx*/, uint32_t /*unused*/, uint32_t a2, int32_t idx, void* tmpl) {
    uint8_t* const base = static_cast<uint8_t*>(self);
    h2::vcall<uint32_t>(self, 170);
    uint8_t* const e = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(rd<uint32_t>(self, 0x1C) + static_cast<uint32_t>(idx) * 24u));
    if ((rd<uint8_t>(e, 4) & 3u) != 0 && (rd<uint32_t>(tmpl, 0x14) & 0x400u) != 0) {
        const uint32_t cur = rd<uint32_t>(e, 0x14);
        if ((rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(cur)), 0x14) & 0x800u) != 0) return cur & 0xFFFFFF00u;
    }
    h2::vcall<uint32_t>(self, 198, static_cast<uint32_t>(idx), 0u);
    const uint32_t t10 = rd<uint32_t>(tmpl, 0x10);
    wr<uint32_t>(e, 0xC, t10 != 0 ? static_cast<uint32_t>(idx) * 0x1Cu + t10 : 0u);
    const uint32_t flags = rd<uint32_t>(e, 4) | 1u;
    wr<uint32_t>(e, 0x14, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(tmpl)));
    wr<uint32_t>(e, 0x10, a2);
    wr<uint32_t>(e, 4, flags);
    if (idx != 0) return (t10 & 0xFFFFFF00u) | 1u;
    if (rd<float>(tmpl, 4) == 0.0f) {
        h2::callThis<uint32_t>(0x005C2BE0, base + 0x81);
        wr<uint32_t>(self, 0xA5, 0u);
        wr<uint32_t>(self, 0xA9, 0u);
        wr<uint32_t>(self, 0xAD, 0u);
        return 1u;
    }
    uint32_t local[4];                                                       // the original's 16-byte frame slot (sub esp,0x10): vf3 fills all of it
    const uint32_t obj5c = rd<uint32_t>(self, 0x5C);                         // MOV ECX,[ESI+0x5C]
    const uint32_t vto = rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(obj5c)), 0);   // MOV EAX,[ECX]: also the EAX at the call
    const uint32_t r = ZLNKOBJ_vf202_CallEax5(rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vto)), 3u * 4u), obj5c, vto,
                                               a2, 1u, u32(base + 0xA5), u32(local), rd<uint32_t>(tmpl, 4));
    reinterpret_cast<void(__fastcall*)(void*, void*)>(h2::resolveCall(0x005C3B90))(base + 0x81, local);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
