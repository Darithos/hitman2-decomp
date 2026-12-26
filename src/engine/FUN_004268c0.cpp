// FUN_004268c0 -- 0x004268C0 -- recursive saver of one geometry node and its children (geombuffer.cpp; called by 0x004264C0 and by itself). `ctx` is the save context
// ([ctx] = the stream, [ctx+8] = a bit set of unsaved geometries), `geom` the node (records of 0x70 bytes: index = (geom - base) / 112, base = 0x00472240 on [this+0x14]).
//   1. base0 = 0x00472240(this+0x14 object); base1 = the same call again; clears bit ((geom - base1) / 112, unsigned) of the byte set at [ctx+8].
//   2. When e = [geom+0x54], [e+0x10], [[e+0x10]+8] (the event list) are all non-null and list->vf5() != 0: the list is walked (vf18(&cur), vf20(&cur), loop while cur): for every element
//      obj = 0x0040D7D0(the EAX of the last vf20) (__thiscall, plain RET); stream->vf2(0x11); stream->vf10('TNVE'); obj->vf4(stream); then a flag dword is written: 0 when
//      !(obj+8 & 4) && (obj+0x20 & 1), else 1 followed by obj+8 |= 0x40, obj->vf2(stream) and, if obj+8 & 0x40 is still set, the null-handler hook [0x006A8C88] (INT3 when null);
//      stream->vf2(0x10); if obj+8 & 0x10: write 0x80000000, then either (obj+0x28 != 0) 1, obj+0x20 (4 bytes), obj+0x4E (4 bytes), or 0, the dword obj+8, obj+0x4E (4 bytes) and
//      0x0042BF00(stream, [[obj+0x6A]]) (__thiscall, RET 4); else write the dword obj+0x4E. After the walk: stream->vf2(0x10), write -1, and if the list had an element:
//      stream->vf2(0x0D) and write the signed index (geom - base0) / 112 (into the stack slot where `this` was saved: the original reuses it).
//      Every "write" is stream->vf4(&local, 4) (slot 4, 2 args); vf2 / vf10 take 1 arg.
//   3. e = [geom+0x54] re-read; flags = e ? [[e+0xC]+0x23] : 0x200002; if flags & 0x100000: for each child in the list [e+0x50] -> [child+0x60]: FUN_004268c0(this, ctx, child)
//      (a direct recursive call: a call to the ORIGINAL 0x004268C0, mocked in the lab).
//
//   uint32_t __thiscall FUN_004268c0(void* this, void* ctx, void* geom);   // RET 8
//   EAX = the last recursive call's EAX when the child loop ran (0x004268C0 always writes all of EAX: `mov eax,[ecx+0x54]` precedes every exit), else [geom+0x54] (the re-read in 3).
//   pad 0x0042698D (3 bytes, `lea ecx,[ecx]` filler before the loop head, executed once on loop entry by the original): not reproduced (the C++ loop has no filler).
//   INT3: the original executes `int3` at 0x00426A0C when the hook [0x006A8C88] is null; reproduced with __debugbreak().
// Receivers: the stream [ctx], the list [[geom+0x54]+0x10]+8 and obj (0x0040D7D0's result) are pointers of unknown class (receiver unknown slots 2, 4, 10 / 5, 18, 20 / 2, 4); their pop
// counts are read from the original's frame: every local is addressed at the same base offset before and after each call (e.g. [esp+18h] / [esp+20h] / [esp+24h] with one push pending
// all name the locals at base +14h / +1Ch / +20h), the pushes before the two-way branches at 0x00426A1E / 0x00426A3A are consumed by the slot-4 call on both sides (2 args each), and
// the epilogue reads `ctx` at [esp+3Ch] at 0x00426B37: each call pops exactly the dwords pushed for it.
// Global: [0x006A8C88] (the null-handler hook) read once on that path. Verified in the function lab (tests/lab/FUN_004268c0.cpp). Not hooked into the game.
#include <cstdint>
#include <intrin.h>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
inline void FUN_004268c0_Write(void* stream, uint32_t* p) { h2::vcall<uint32_t>(stream, 4, p, 4u); }
} // namespace

uint32_t __fastcall FUN_004268c0(void* self, void* /*edx*/, void* ctx, void* geom) {
    const uint32_t base0 = h2::callThis<uint32_t>(0x00472240, h2::rdp(self, 0x14));
    const uint32_t base1 = h2::callThis<uint32_t>(0x00472240, h2::rdp(self, 0x14));
    const uint32_t bit = (static_cast<uint32_t>(reinterpret_cast<uintptr_t>(geom)) - base1) / 112u;
    uint8_t* const bp = static_cast<uint8_t*>(h2::rdp(ctx, 8)) + (bit >> 3);
    *bp = static_cast<uint8_t>(*bp & static_cast<uint8_t>(~(1u << (bit & 7))));
    void* const e = h2::rdp(geom, 0x54);
    void* const stream = h2::rdp(ctx, 0);
    if (e && h2::rdp(e, 0x10) && h2::rdp(h2::rdp(e, 0x10), 8) && h2::vcall<uint32_t>(h2::rdp(h2::rdp(e, 0x10), 8), 5) != 0) {
        uint8_t any = 0;
        void* list = h2::rdp(h2::rdp(e, 0x10), 8);
        if (list) {
            // RefRun: the REFTAB iterator is 12 bytes (slot 18 0x005AE270 writes [it]=head [it+4]=0 [it+8]=1; docs/ENGINE_NOTES.md); the original reserves 12
            uint32_t cur[3];
            h2::vcall<uint32_t>(list, 18, cur);
            list = h2::rdp(h2::rdp(e, 0x10), 8);
            uint32_t r = h2::vcall<uint32_t>(list, 20, cur);
            if (cur[0]) {
                any = 1;
                do {
                    uint8_t* const obj = h2::callThis<uint8_t*>(0x0040D7D0, reinterpret_cast<void*>(static_cast<uintptr_t>(r)));
                    h2::vcall<uint32_t>(stream, 2, 0x11u);
                    h2::vcall<uint32_t>(stream, 10, 0x45564E54u);
                    h2::vcall<uint32_t>(obj, 4, stream);
                    uint32_t t14;
                    if (!(h2::rd<uint8_t>(obj, 8) & 4) && (h2::rd<uint8_t>(obj, 0x20) & 1)) {
                        t14 = 0;
                        FUN_004268c0_Write(stream, &t14);
                    } else {
                        t14 = 1;
                        FUN_004268c0_Write(stream, &t14);
                        h2::wr<uint32_t>(obj, 8, h2::rd<uint32_t>(obj, 8) | 0x40u);
                        h2::vcall<uint32_t>(obj, 2, stream);
                        if (h2::rd<uint8_t>(obj, 8) & 0x40) {
                            const uint32_t h = h2::g<uint32_t>(0x006A8C88);
                            if (h) reinterpret_cast<void(__cdecl*)()>(static_cast<uintptr_t>(h))();
                            else __debugbreak();
                        }
                    }
                    h2::vcall<uint32_t>(stream, 2, 0x10u);
                    uint32_t t1c;
                    if (h2::rd<uint8_t>(obj, 8) & 0x10) {
                        t14 = 0x80000000u;
                        FUN_004268c0_Write(stream, &t14);
                        if (h2::rd<uint32_t>(obj, 0x28)) {
                            t1c = 1;
                            FUN_004268c0_Write(stream, &t1c);
                            FUN_004268c0_Write(stream, reinterpret_cast<uint32_t*>(obj + 0x20));
                            FUN_004268c0_Write(stream, reinterpret_cast<uint32_t*>(obj + 0x4E));
                        } else {
                            t1c = 0;
                            FUN_004268c0_Write(stream, &t1c);
                            uint32_t t20 = h2::rd<uint32_t>(obj, 8);
                            FUN_004268c0_Write(stream, &t20);
                            FUN_004268c0_Write(stream, reinterpret_cast<uint32_t*>(obj + 0x4E));
                            h2::callThis<uint32_t>(0x0042BF00, stream, h2::rd<uint32_t>(h2::rdp(obj, 0x6A), 0));
                        }
                    } else {
                        t1c = h2::rd<uint32_t>(obj, 0x4E);
                        FUN_004268c0_Write(stream, &t1c);
                    }
                    list = h2::rdp(h2::rdp(e, 0x10), 8);
                    r = h2::vcall<uint32_t>(list, 20, cur);
                } while (cur[0]);
            }
        }
        h2::vcall<uint32_t>(stream, 2, 0x10u);
        uint32_t t18 = 0xFFFFFFFFu;
        FUN_004268c0_Write(stream, &t18);
        if (any) {
            h2::vcall<uint32_t>(stream, 2, 0x0Du);
            uint32_t t24 = static_cast<uint32_t>(static_cast<int32_t>(static_cast<uint32_t>(reinterpret_cast<uintptr_t>(geom)) - base0) / 112);
            FUN_004268c0_Write(stream, &t24);
        }
    }
    void* const e2 = h2::rdp(geom, 0x54);
    uint32_t result = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(e2));
    const uint32_t flags = e2 ? h2::rd<uint32_t>(h2::rdp(e2, 0x0C), 0x23) : 0x200002u;
    if (flags & 0x100000u) {
        for (uint8_t* child = static_cast<uint8_t*>(h2::rdp(e2, 0x50)); child; child = static_cast<uint8_t*>(h2::rdp(child, 0x60)))
            result = h2::callThis<uint32_t>(0x004268C0, self, ctx, child);
    }
    return result;
}

} // namespace h2::impl
