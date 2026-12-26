// ZGEOM vtable slot 67 -- 0x0043DF20 -- (re)register the child geometry objects of this object: collect the live entries of this->0x10->0x8 into a local ZWINOBJSPRITEHOLDER-style list, then walk
// that list and for every entry that passes the `mode` filter re-link it (or log why it was skipped through the name-printing helpers).
//
//   uint32_t __thiscall ZGEOM_vf067(ZGEOM* this, uint32_t mode, uint32_t a2, uint32_t a3, void* named);        // RET 0x10; EAX = 1 on every path except one (0, see below)
//
// MSVC 6 C++ exception frame (push -1 / handler 0x0062C5DE / fs:[0]) NOT reproduced (not observable except while unwinding an exception); the EH state dword at frame+0x26C is dead.
// Frame: `sub esp,0x254` = 0x254 bytes of locals at (entry-0x1C..) i.e. offsets 0x10..0x263 from the register-save area; here ONE byte array F[0x254] with the same layout (offset X of the
// listing = F[X-0x10]); R2: every callee that is handed a pointer into the frame may write up to the frame end (the lab mocks do), so nothing smaller is allowed:
//   +0x10 flags (bit 0: "tmp 0xE4 is constructed")    +0x14 saved this    +0x18 `it` (12 bytes, passed to the list/holder calls)    +0x24 saved word [obj+0x4C] (zero-extended)
//   +0x28 mode&2   +0x2C saved [obj+0x3C]   +0x30 saved [obj+0x44]   +0x34 mode&1   +0x38 the local holder object (ZWINOBJSPRITEHOLDER, up to +0xE4)
//   +0xE4 / +0x164 / +0x1E4 three string temporaries (0x80 bytes each; the value-returning calls get the address of the temporary itself as hidden pointer and return a pointer to the string)
//
// if (AL(0x005BDBA0(this->0x8)) == 0) return 1;                                         // __thiscall, writes all of EAX
// holder.ctor = thiscall 0x005AE590(&F+0x38);
// Z = this->0x10->0x8;
// if (Z != 0) {                                                                         // first pass: collect the live children into the local holder
//     Z->vf18(&it);  h = this->0x10->0x8->vf20(&it);                                     // slots 18 (0x48), 20 (0x50); `this->0x10->0x8` re-read before every call; h = the full EAX result
//     while (it[0] != 0) {
//         if (0x0040D7D0(h) == 0) this->0x10->0x8->vf17(&it);                            // slot 17 (0x44), dead handle
//         else thiscall 0x005ADEC0(&holder, h);                                          // RET 4: append the handle to the holder
//         h = this->0x10->0x8->vf20(&it);
//     }
// }
// thiscall 0x005AE270(&holder, &it);  e = thiscall 0x005AE2D0(&holder, &it);             // RET 4 each: start iterating the holder; e = first handle
// while (it[0] != 0) {                                                                   // (tested once before the loop and after every 0x005AE2D0 call)
//     obj = 0x0040D7D0(e);
//     if (obj != 0) {
//         F[0x34] = mode & 1; if (mode&1 && obj->0x8 & 4) goto next;
//         F[0x28] = mode & 2; if (mode&2 && obj->0x8 & 8) goto next;
//         if (mode == 4 && !(byte(obj->0x8) & 4)) goto next;
//         d = obj->0x8 & 4;
//         if (d == 0 && (byte(obj->0x20) & 1) && mode != 1) { 3 helper calls (see code); goto next; }          // this->vf113(&tmp1E4, 1) ; 0x005B3060 ; if (named) { named->vf113(&tmp0E4, 1); flags |= 1 } ; 0x005B28D0(&tmp0E4) (when flags & 1) ; 0x005B28D0(&tmp1E4)
//         if (obj->0x28 != 0) goto next;
//         f = obj->0x20;  if (!((mode & f) || mode == 4 || mode == 0x20)) goto next;
//         if (d == 0 && (f & 1) && mode != 1) { this->vf113(&tmp164, 1); 0x005B3060 ; 0x005B28D0(&tmp164); goto next; }
//         // apply: save obj fields, set them from mode / a2 / a3, resolve the geometry through g_pSysInterface->0x98 and call obj's virtuals
//         ... (see the code: it mirrors 0x0043E179..0x0043E252 instruction for instruction in memory-access order)
//     }
//   next: e = thiscall 0x005AE2D0(&holder, &it);
// }
// if (mode == 1) thiscall 0x005BBFA0(this->0x8, 0x800000, 0);                            // RET 8
// holder.dtor = thiscall 0x005AE5C0(&holder);  return 1;
// (0x005AE5C0 and the failure return `return 0` happen when 0x00424320(g_pSysInterface->0x98, ref) returns 0 in the apply step: holder dtor, EAX = 0.)
//
// EAX AT THE RET: exactly 1 or 0 (`mov eax,1` / `xor eax,eax`), always a full write: no callee EAX reaches the result; `h` / `e` (callee EAX values: slot 20 / 0x005AE2D0) are used as handles only.
// Callee-EAX audit: slots 17/18/20/14/113 and 0x005AE2D0 / 0x0040D7D0 / 0x00424310 / 0x00424320 write all of EAX (audit_callee_eax `leaky`); slot 16 (0x0043BA90, 0x005AE210) is leaky but its result
// is ignored here (the original does `jmp` to the common exit after it).
// Globals: g_pSysInterface (0x006A8C64) read twice in the apply step (re-read, `->0x98` each time).
// Unchecked by the lab: the real callees (all mocked: the holder / string helpers are SEH-framed or allocate); what the real callees write into the frame beyond their objects (the mocks write the whole room);
// the EH unwinding; the direction flag is not used. The original saves/restores EBX/EBP/ESI/EDI; ours leaves them to the ABI.
// Verified in the function lab (tests/lab/ZGEOM_vf067.cpp). Not hooked into the game.
#include <cstdint>
#include <cstring>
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
} // namespace

uint32_t __fastcall ZGEOM_vf067(void* self, void* /*edx*/, uint32_t mode, uint32_t a2, uint32_t a3, void* named) {
    uint8_t F[0x254];                                              // the original's local area: listing offset X <-> F[X - 0x10]
    auto at = [&](uint32_t x) -> uint8_t* { return F + (x - 0x10); };
    uint8_t* const it = at(0x18);
    uint8_t* const holder = at(0x38);
    wr<uint32_t>(F, 0x10 - 0x10, 0u);                              // flags = 0
    wr<uint32_t>(at(0x14), 0, A(self));                            // saved this

    const uint32_t r = h2::callThis<uint32_t>(0x005BDBA0, rdp(self, 0x8));
    if (static_cast<uint8_t>(r) == 0u) return 1u;

    h2::callThis<uint32_t>(0x005AE590, holder);
    void* const z0 = rdp(rdp(self, 0x10), 0x8);
    if (z0 != nullptr) {
        h2::vcall<uint32_t>(z0, 18, it);
        uint32_t h = h2::vcall<uint32_t>(rdp(rdp(self, 0x10), 0x8), 20, it);
        if (rd<uint32_t>(it, 0) != 0u) {
            do {
                if (h2::callThis<uint32_t>(0x0040D7D0, PW(h)) == 0u) h2::vcall<uint32_t>(rdp(rdp(self, 0x10), 0x8), 17, it);
                else h2::callThis<uint32_t>(0x005ADEC0, holder, h);
                h = h2::vcall<uint32_t>(rdp(rdp(self, 0x10), 0x8), 20, it);
            } while (rd<uint32_t>(it, 0) != 0u);
        }
    }

    h2::callThis<uint32_t>(0x005AE270, holder, it);
    uint32_t e = h2::callThis<uint32_t>(0x005AE2D0, holder, it);
    if (rd<uint32_t>(it, 0) != 0u) {
        for (;;) {
            void* const obj = PW(h2::callThis<uint32_t>(0x0040D7D0, PW(e)));
            if (obj != nullptr) {
                uint32_t eax = mode;
                wr<uint32_t>(at(0x34), 0, mode & 1u);
                if ((mode & 1u) != 0u && (rd<uint8_t>(obj, 0x8) & 4u) != 0u) goto next;
                wr<uint32_t>(at(0x28), 0, mode & 2u);
                if ((mode & 2u) != 0u && (rd<uint8_t>(obj, 0x8) & 8u) != 0u) goto next;
                if (mode == 4u && (rd<uint8_t>(obj, 0x8) & static_cast<uint8_t>(eax)) == 0u) goto next;
                {
                    const uint32_t d = rd<uint32_t>(obj, 0x8) & 4u;
                    if (d == 0u && (rd<uint8_t>(obj, 0x20) & 1u) != 0u && mode != 1u) {
                        const uint32_t s1 = h2::vcall<uint32_t>(self, 113, at(0x1E4), 1u);
                        h2::callThis<uint32_t>(0x005B3060, PW(s1));
                        if (named != nullptr) {
                            const uint32_t s2 = h2::vcall<uint32_t>(named, 113, at(0xE4), 1u);
                            wr<uint32_t>(at(0x10), 0, rd<uint32_t>(at(0x10), 0) | 1u);
                            h2::callThis<uint32_t>(0x005B3060, PW(s2));
                        }
                        if ((rd<uint32_t>(at(0x10), 0) & 1u) != 0u) {
                            wr<uint32_t>(at(0x10), 0, rd<uint32_t>(at(0x10), 0) & 0xFFFFFFFEu);
                            h2::callThis<uint32_t>(0x005B28D0, at(0xE4));
                        }
                        h2::callThis<uint32_t>(0x005B28D0, at(0x1E4));
                        goto next;
                    }
                    if (rd<uint32_t>(obj, 0x28) != 0u) goto next;
                    const uint32_t f = rd<uint32_t>(obj, 0x20);
                    if ((mode & f) == 0u && mode != 4u && mode != 0x20u) goto next;
                    if (d == 0u && (f & 1u) != 0u && mode != 1u) {
                        const uint32_t s3 = h2::vcall<uint32_t>(self, 113, at(0x164), 1u);
                        h2::callThis<uint32_t>(0x005B3060, PW(s3));
                        h2::callThis<uint32_t>(0x005B28D0, at(0x164));
                        goto next;
                    }
                }
                {
                    // 0x0043E179: apply
                    uint32_t sv44 = rd<uint32_t>(obj, 0x44);
                    const uint32_t sv4c = rd<uint16_t>(obj, 0x4C);
                    const uint32_t ebx = rd<uint32_t>(obj, 0x40);
                    wr<uint32_t>(at(0x30), 0, sv44);
                    const uint32_t sv3c = rd<uint32_t>(obj, 0x3C);
                    wr<uint32_t>(at(0x2C), 0, sv3c);
                    wr<uint32_t>(obj, 0x3C, eax);
                    const uint32_t v38 = rd<uint32_t>(obj, 0x38);
                    wr<uint32_t>(at(0x24), 0, sv4c);
                    wr<uint32_t>(obj, 0x44, a3);
                    wr<uint16_t>(obj, 0x4C, static_cast<uint16_t>(a3));
                    wr<uint32_t>(obj, 0x40, a2);
                    h2::callThis<uint32_t>(0x005C09F0, static_cast<uint8_t*>(obj) + 0x34, v38);
                    const uint32_t ref = h2::callThis<uint32_t>(0x00424310, rdp(h2::gp(0x006A8C64), 0x98), self);
                    uint8_t* const ebp = static_cast<uint8_t*>(obj) + 0x2C;
                    h2::vcall<uint32_t>(obj, 14, ebp);
                    const uint32_t base = h2::callThis<uint32_t>(0x00424320, rdp(h2::gp(0x006A8C64), 0x98), ref);
                    if (base == 0u) {
                        h2::callThis<uint32_t>(0x005AE5C0, holder);
                        return 0u;
                    }
                    if (rd<uint32_t>(at(0x34), 0) != 0u) wr<uint32_t>(obj, 0x8, rd<uint32_t>(obj, 0x8) | 4u);
                    if (rd<uint32_t>(at(0x28), 0) != 0u) wr<uint32_t>(obj, 0x8, rd<uint32_t>(obj, 0x8) | 8u);
                    if ((rd<uint8_t>(obj, 0x8) & 1u) != 0u) {
                        wr<uint32_t>(obj, 0x3C, 4u);
                        h2::vcall<uint32_t>(obj, 14, ebp);
                        const uint32_t fl = rd<uint32_t>(obj, 0x8) | 0x100u;
                        const uint32_t thisSaved = rd<uint32_t>(at(0x14), 0);
                        wr<uint32_t>(obj, 0x8, fl);
                        h2::vcall<uint32_t>(obj, 16, thisSaved);
                    } else {
                        const uint32_t s30 = rd<uint32_t>(at(0x30), 0);
                        const uint16_t s24 = static_cast<uint16_t>(rd<uint32_t>(at(0x24), 0));
                        const uint32_t s2c = rd<uint32_t>(at(0x2C), 0);
                        wr<uint32_t>(obj, 0x40, ebx);
                        wr<uint32_t>(obj, 0x44, s30);
                        wr<uint16_t>(obj, 0x4C, s24);
                        wr<uint32_t>(obj, 0x3C, s2c);
                    }
                }
            }
        next:
            e = h2::callThis<uint32_t>(0x005AE2D0, holder, it);
            if (rd<uint32_t>(it, 0) == 0u) break;
        }
    }
    if (mode == 1u) h2::callThis<uint32_t>(0x005BBFA0, rdp(self, 0x8), 0x800000u, 0u);
    h2::callThis<uint32_t>(0x005AE5C0, holder);
    return 1u;
}

} // namespace h2::impl
