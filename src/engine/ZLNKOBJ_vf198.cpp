// ZLNKOBJ vtable slot 198 -- 0x0047D1C0 -- release one reference of an object linked in this->0x1C[idx]: clear the entry's "in use" bit, walk the link chain of the table
// returned by vf170 to give the reference to the next suitable entry, and when the object's count drops to zero format its description into a big stack string stream,
// hand it to vf72 / vf199, and mark the first pending element of the list at this->0x18 through vf201.
//
//   uint32_t __thiscall ZLNKOBJ_vf198(ZLNKOBJ* this, uint32_t idx, uint8_t flag);      // RET 8; EAX = see below (the original is `void`, but every path leaves a defined EAX)
//
//   P = this[0x1C] + idx * 0x18;  eax = P[4];  if (!(eax & 1)) return eax;                    // `test al,1; jz END`: EAX = P[4], the full dword loaded (nothing overwrites it)
//   obj = P[0x14];  saved = obj[0x14];  P[4] = eax & ~3;                                       // saved = the value `[ebp+0x14]` read BEFORE the store
//   Q = this->vf170();                                                                         // slot 170 (+0x2A8), no args: table of 0x30-byte records (link int at +0x0C, kind byte at +0x2F)
//   if (Q[idx*0x30 + 0x2F] != 3 && (uint8)flag != 0 && this[0x70] == 0) {                      // each failed test jumps to L2C8 with EAX as left by the test (see EAX)
//       for (i = idx;;) {                                                                      // label 0x47D251
//           Q = this->vf170();  i = (int32)Q[i*0x30 + 0x0C];  if (i < 0) break;                // `test edi,edi; jl L2C8`
//           P2 = this[0x1C] + i*0x18;  o2 = P2[0x14];
//           if (!(P2[4] & 1) || o2 == obj) continue;                                           // `jz 0x47D24D` (EBP := saved obj) -- a byte test of P2[4], then the compare with obj
//           r3 = this->vf166(idx);                                                             // slot 166 (+0x298), 1 arg
//           r4 = this[0x5C]->vf12(o2[0x70], r3);                                               // slot 12 (+0x30), 2 args (pushed r3 then [ebp+0x70]); [ebp+0x70] read before the call
//           if (r4 != 0) { r5 = this->vf202(o2[0x70], r4, idx, o2);                            // slot 202 (+0x328), 4 args; [ebp+0x70] RE-READ; only AL of r5 is tested
//                          if (r5 & 0xFF) P2[0x14][0x44]++; }                                  // `mov ecx,[esp+0x18]` = P2: its object's counter
//           break; }                                                                           // L2C4 -> L2C8
//   }
//   L2C8: if (--obj[0x44] != 0) return EAX;                                                    // `dec dword [ebp+0x44]; jnz END` (EBP = obj on every path here)
//   obj[0x44] = -1;  STR str;  0x005B1260(&str);                                               // `str` is a 0x4000+ byte stream object on the stack (room 0x40C4 bytes: see R2)
//   0x005B0B20(&str /*ECX*/, 0x006875CC, obj+0x4C);  0x005B0A10(&str, 0x0068781C, obj[0x48]);  // __thiscall-style, RET 8, ECX = &str (the callees ignore ECX themselves; the original passes it through)
//   if (this[8][0x3C] & 0x800000) this->vf72(this, (uint16)this[0xF7], &str);                  // slot 72 (+0x120), 3 args
//   this->vf199(obj + 0x4C, saved);                                                            // slot 199 (+0x31C), 2 args
//   if (L = this[0x18]) { L->vf18(&iter); for (e = L'->vf21(&iter); e; e = L''->vf21(&iter))  // `iter`: the original's 0xC-byte local (room); L re-read from this[0x18] before every call
//       if (!done && e[0x48] == 0xFFFFFFFE) { e[0x48] = 0; done = 1; this->vf201(e + 4, e[0]); } }     // slot 201 (+0x324), 2 args
//   return 0x005B12D0(&str);                                                                   // stream destructor: __thiscall, no args; EAX = its result
//
// EAX AT THE RET: the original is `void` in source but every path ends in a defined EAX, reproduced here (checked with tools/audit_callee_eax.py: every callee used below writes EAX in
// full on every path, except slot 199 (0x0047E180 / 0x00521090: partial) whose result is dead -- the next calls overwrite it):
//   Slot 202 is the exception that needs care (audit_callee_eax 2026-10-29): only AL of its result is tested and the whole EAX is what this function returns when AL == 0. A slot
//   target that writes only AL (or returns early) hands back the EAX it was ENTERED with, which in the original is o2[0x70] (`mov eax,[ebp+0x70]; push eax; mov ecx,esi; call`).
//   The call therefore goes through the naked thunk ZLNKOBJ_vf198_Call202, which loads ECX and EAX like the original (2026-11-18). The two slot-170 calls need none: their
//   result is dereferenced as the table pointer straight away, so every target writes EAX in full.
//   * flag bit clear                         -> P[4] (the loaded dword)
//   * Q[..] == 3                             -> r1 (the vf170 result: `cmp` does not touch EAX)
//   * (uint8)flag == 0                       -> (r1 & 0xFFFFFF00) | 0         (`mov al,[flag]` replaces only AL)
//   * this[0x70] != 0                        -> (r1 & 0xFFFFFF00) | this[0x70]
//   * link < 0                               -> the vf170 result of that iteration
//   * vf12 result 0                          -> 0;   vf202 result with AL == 0 -> r5;   AL != 0 -> `mov eax,[ecx+0x14]` = P2[0x14] (an object pointer)
//   * count still != 0                       -> EAX as above;  count reached 0 -> the destructor 0x005B12D0's result (a call; its EAX is a full write per the audit).
// R2 (locals the game gets pointers to): the original's frame is `mov eax,0x40DC; call __chkstk` = 0x40DC bytes below the 12-byte SEH record: `iter` has 0xC bytes of room
// (esp+0x1C .. esp+0x28), the stream object `str` has 0x40C4 bytes (esp+0x28 .. the SEH record). Both buffers here have exactly that size; the lab mocks fill the whole room.
// The EH frame itself (`push -1; push 0x62E33B; fs:[0]`, trylevel 0 around the stream calls) is not observable and not emulated; __chkstk is only the stack probe for the 16 KB frame.
// Unchecked by the lab: the real stream class (vtable 0x63B2C0) behaviour, the real slot targets (all mocked), a1 outside the table (the original indexes unchecked too).
// Verified in the function lab (tests/lab/ZLNKOBJ_vf198.cpp); the slot-202 mock is a naked pass-through that leaves EAX bits 8..31 as entered on a part of the calls.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
inline uint32_t bits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline void* ptr(uint32_t v) { return reinterpret_cast<void*>(static_cast<uintptr_t>(v)); }
// push a3 ; push a2 ; push a1 ; push a0 ; mov ecx, self ; mov eax, a0 ; call fn (RET 16)   -- the original's sequence at 0x0047D2A7..0x0047D2B0: EAX = o2[0x70] at the call
__declspec(naked) uint32_t __stdcall ZLNKOBJ_vf198_Call202(uintptr_t fn, uint32_t self, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3) {
    __asm {
        push dword ptr [esp + 24]       // a3
        push dword ptr [esp + 24]       // a2
        push dword ptr [esp + 24]       // a1
        push dword ptr [esp + 24]       // a0
        mov  edx, [esp + 20]            // fn
        mov  ecx, [esp + 24]            // self
        mov  eax, [esp]                 // a0: what the original has in EAX
        call edx
        ret  24
    }
}
} // namespace

uint32_t __fastcall ZLNKOBJ_vf198(void* self, void* /*edx*/, uint32_t idx, uint32_t flag) {
    const uint32_t base0 = rd<uint32_t>(self, 0x1C);
    uint8_t* const P = static_cast<uint8_t*>(ptr(base0 + idx * 3u * 8u));
    uint32_t eax = rd<uint32_t>(P, 4);
    if ((eax & 1u) == 0) return eax;
    void* const obj = rdp(P, 0x14);
    const uint32_t saved = rd<uint32_t>(obj, 0x14);
    eax &= 0xFFFFFFFCu;
    wr<uint32_t>(P, 4, eax);
    const uint32_t r1 = h2::vcall<uint32_t>(self, 170);
    eax = r1;
    bool run = true;
    if (rd<uint8_t>(ptr(r1), idx * 0x30u + 0x2Fu) == 3) {
        run = false;
    } else {
        eax = (eax & 0xFFFFFF00u) | (flag & 0xFFu);
        if ((flag & 0xFFu) == 0) {
            run = false;
        } else {
            const uint8_t b70 = rd<uint8_t>(self, 0x70);
            eax = (eax & 0xFFFFFF00u) | b70;
            if (b70 != 0) run = false;
        }
    }
    if (run) {
        uint32_t i = idx;
        for (;;) {
            const uint32_t q = h2::vcall<uint32_t>(self, 170);
            eax = q;
            i = rd<uint32_t>(ptr(q), i * 0x30u + 0x0Cu);
            if (static_cast<int32_t>(i) < 0) break;
            uint8_t* const P2 = static_cast<uint8_t*>(ptr(rd<uint32_t>(self, 0x1C) + i * 3u * 8u));
            const uint8_t cl = rd<uint8_t>(P2, 4);
            void* const o2 = rdp(P2, 0x14);
            eax = bits(P2);
            if ((cl & 1u) == 0) continue;
            if (o2 == obj) continue;
            const uint32_t r3 = h2::vcall<uint32_t>(self, 166, idx);
            void* const o5c = rdp(self, 0x5C);
            const uint32_t v70a = rd<uint32_t>(o2, 0x70);
            const uint32_t r4 = h2::vcall<uint32_t>(o5c, 12, v70a, r3);
            eax = r4;
            if (r4 != 0) {
                const uint32_t v70b = rd<uint32_t>(o2, 0x70);
                const uintptr_t fn202 = rd<uint32_t>(rdp(self, 0), 0x328);                 // `mov edx,[esi]` sits before the pushes: no call in between
                const uint32_t r5 = ZLNKOBJ_vf198_Call202(fn202, bits(self), v70b, r4, idx, bits(o2));
                eax = r5;
                if ((r5 & 0xFFu) != 0) {
                    void* const t = rdp(P2, 0x14);
                    eax = bits(t);
                    wr<uint32_t>(t, 0x44, rd<uint32_t>(t, 0x44) + 1u);
                }
            }
            break;
        }
    }
    {
        const uint32_t cnt = rd<uint32_t>(obj, 0x44) - 1u;
        wr<uint32_t>(obj, 0x44, cnt);
        if (cnt != 0) return eax;
    }
    wr<uint32_t>(obj, 0x44, 0xFFFFFFFFu);
    uint8_t str[0x40C4];
    uint8_t iter[0xC];
    h2::callThis<uint32_t>(0x005B1260, str);
    const uint32_t objp = bits(obj) + 0x4Cu;
    h2::callThis<uint32_t>(0x005B0B20, str, 0x006875CCu, objp);
    h2::callThis<uint32_t>(0x005B0A10, str, 0x0068781Cu, rd<uint32_t>(obj, 0x48));
    if (rd<uint32_t>(rdp(self, 8), 0x3C) & 0x800000u) {
        h2::vcall<uint32_t>(self, 72, bits(self), static_cast<uint32_t>(rd<uint16_t>(self, 0xF7)), bits(str));
    }
    h2::vcall<uint32_t>(self, 199, objp, saved);
    void* L = rdp(self, 0x18);
    if (L != nullptr) {
        bool done = false;
        h2::vcall<uint32_t>(L, 18, bits(iter));
        L = rdp(self, 0x18);
        uint32_t e = h2::vcall<uint32_t>(L, 21, bits(iter));
        while (e != 0) {
            void* const ecx = ptr(e + 4u);
            if (!done && rd<uint32_t>(ecx, 0x44) == 0xFFFFFFFEu) {
                wr<uint32_t>(ecx, 0x44, 0u);
                const uint32_t first = rd<uint32_t>(ptr(e), 0);
                done = true;
                h2::vcall<uint32_t>(self, 201, bits(ecx), first);
            }
            L = rdp(self, 0x18);
            e = h2::vcall<uint32_t>(L, 21, bits(iter));
        }
    }
    return h2::callThis<uint32_t>(0x005B12D0, str);
}

} // namespace h2::impl
