// ZAllocMany::vf083 -- 0x00460020 -- for every entry of the object list at this+0x64 (count at this+0x5C) whose flag object lacks bit 0x800000, walk its chain of geometry
// references through a small iterator and clear/refresh the linked geometry objects.
//
//   uint32_t __thiscall ZAllocMany_vf083(void* this);   // plain RET; EAX is read by callers (see below). MSVC SEH frame of the original is not reproduced.
//
// 0x43E670(this) (result kept only in bits 8..31 of EAX); if (byte[+0x72]) return;  count = [+0x5C]; if (count <= 0) return;
// for (i = 0; i < [+0x5C] (re-read each time); ++i) { e = list[i]; if ([e[+8]+0x3C] & 0x800000) continue;
//     iter ctor 0x5AE590(&iter);  X = e[+8]; if (X) do { iter.add(0x424300(eng, X)) (0x5ADEC0, RET 4); e.vf21(&X) (vtable +0x54, RET 4) } while (X);
//     0x424310(eng, e); iter.begin(&Y) (0x5AE270); id = iter.next(&Y) (0x5AE2D0, returns EAX); while (Y) { o = 0x424320(eng, id); X = o;
//         if (o && !([o+0x3C] & 0x800000)) { if (p = [o+0x54]) p.vf82(); if (0x424320(eng,id)) { 0x5BDB80(X, 1,0,0,0); if (0x424320(eng,id)) { 0x5BDB80(X, 2,0,0,0);
//             if (0x424320(eng,id)) { 0x5BBFA0(X, 0x800000, 0); if (q = [X+0x54]) q.vf83(); 0x5BB160(X); } } } }
//         id = iter.next(&Y); }
//     iter dtor 0x5AE5C0 }
// eng = [[0x006A8C64]+0x98] is re-read before every engine call (6 static reads of the global).
// Frame (R2): the original's locals are X at +0xC, Y at +0x10 and the iterator at +0x1C up to the SEH record at +0xC8 from its stack pointer: 0xAC bytes for the iterator; mirrored in `Frame`.
//
// EAX at the ret (void function that callers may read): byte[+0x72] != 0: (0x43E670's EAX & ~0xFF) | byte; otherwise the last dword read from [+0x5C] (the count): returned as is.
// Verified in the function lab (tests/lab/ZAllocMany_vf083.cpp), the iterator buffer is overwritten completely by the mocked constructor. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
struct Frame {                                   // the original's local area from [esp+0xC] (X) to the SEH record
    uint32_t x, y, pad0, pad1;
    uint8_t iter[0xAC];
};
void* ptr(uint32_t v) { return reinterpret_cast<void*>(static_cast<uintptr_t>(v)); }
uint32_t bits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
void* eng() { return h2::rdp(h2::gp(0x006A8C64), 0x98); }
} // namespace

uint32_t __fastcall ZAllocMany_vf083(void* self, void* /*edx*/) {
    const uint32_t r0 = h2::callThis<uint32_t>(0x0043E670, self);
    const uint32_t b72 = h2::rd<uint8_t>(self, 0x72);
    if (b72 != 0) return (r0 & 0xFFFFFF00u) | b72;
    int32_t count = h2::rd<int32_t>(self, 0x5C);
    if (count <= 0) return static_cast<uint32_t>(count);
    Frame fr;
    fr.x = fr.y = fr.pad0 = fr.pad1 = 0;
    uint32_t ebp = 0;
    do {
        const uint32_t list = h2::rd<uint32_t>(self, 0x64);
        const uint32_t esi = h2::rd<uint32_t>(ptr(list), ebp * 4u);
        const uint32_t flagObj = h2::rd<uint32_t>(ptr(esi), 8);
        if ((h2::rd<uint32_t>(ptr(flagObj), 0x3C) & 0x800000u) == 0) {
            h2::callThis<uint32_t>(0x005AE590, fr.iter);
            const uint32_t e = h2::rd<uint32_t>(ptr(esi), 8);
            fr.x = e;                                                             // ([esp+0xd0] = 0 is the SEH state, not reproduced)
            if (e != 0) {
                do {
                    const uint32_t a = h2::callThis<uint32_t>(0x00424300, eng(), fr.x);
                    h2::callThis<uint32_t>(0x005ADEC0, fr.iter, a);
                    h2::vcall<uint32_t>(ptr(esi), 21, &fr.x);
                } while (fr.x != 0);
            }
            h2::callThis<uint32_t>(0x00424310, eng(), esi);
            h2::callThis<uint32_t>(0x005AE270, fr.iter, &fr.y);
            uint32_t id = h2::callThis<uint32_t>(0x005AE2D0, fr.iter, &fr.y);
            if (fr.y != 0) {
                do {
                    const uint32_t o = h2::callThis<uint32_t>(0x00424320, eng(), id);
                    fr.x = o;
                    if (o != 0 && (h2::rd<uint32_t>(ptr(o), 0x3C) & 0x800000u) == 0) {
                        const uint32_t p = h2::rd<uint32_t>(ptr(o), 0x54);
                        if (p != 0) h2::vcall<uint32_t>(ptr(p), 82);
                        if (h2::callThis<uint32_t>(0x00424320, eng(), id) != 0) {
                            h2::callThis<uint32_t>(0x005BDB80, ptr(fr.x), 1u, 0u, 0u, 0u);
                            if (h2::callThis<uint32_t>(0x00424320, eng(), id) != 0) {
                                h2::callThis<uint32_t>(0x005BDB80, ptr(fr.x), 2u, 0u, 0u, 0u);
                                if (h2::callThis<uint32_t>(0x00424320, eng(), id) != 0) {
                                    h2::callThis<uint32_t>(0x005BBFA0, ptr(fr.x), 0x800000u, 0u);
                                    const uint32_t q = h2::rd<uint32_t>(ptr(fr.x), 0x54);
                                    if (q != 0) h2::vcall<uint32_t>(ptr(q), 83);
                                    h2::callThis<uint32_t>(0x005BB160, ptr(fr.x));
                                }
                            }
                        }
                    }
                    id = h2::callThis<uint32_t>(0x005AE2D0, fr.iter, &fr.y);
                } while (fr.y != 0);
            }
            h2::callThis<uint32_t>(0x005AE5C0, fr.iter);
        }
        count = h2::rd<int32_t>(self, 0x5C);
        ++ebp;
    } while (static_cast<int32_t>(ebp) < count);
    return static_cast<uint32_t>(count);
}

} // namespace h2::impl
