// FUN_00426300 -- 0x00426300 -- geombuffer.cpp (unnamed; called from 0x00425D60): saves the geom buffer's records to a save context. Records whose bit is set in the context's
// bitmap are either written as an index (records flagged 0x4000000: chunk 5) or handed with their root to 0x004264C0; then the closing chunks 5 / 6 / 0xA / 0xB are written.
//
//   uint32_t __thiscall FUN_00426300(void* this, void* ctx);   // RET 4
//
//   ctx: [+0] the stream object, [+8] the bitmap (one bit per 0x70-byte record, 8 records = 0x380 bytes per bitmap byte), [+0xC] the number of bitmap bytes
//   0x004264C0(this, ctx, [[[S+0x98]+0xAD8]+8])  (thiscall RET 8; S = g_pSysInterface 0x006A8C64);  base = 0x00472240([this+0x14])  (thiscall getter)
//   for (i = 0; i < [ctx+0xC]; ++i)  (the byte offset i * 0x380 is kept in the original's own argument slot: writes own arg slot, thiscall RET 4)
//     if ((b = bitmap[i]) != 0) { rec = 0x00472240([this+0x14]) + i * 0x380;  for (mask = 1; mask <= 0x80; mask <<= 1, rec += 0x70) if (b & mask) {
//       if ([rec+0x3C] & 0x4000000) { bitmap[i >> 3] &= ~mask;  St->vf2(5) (+0x08: begin chunk);  k = (int)(rec - base) / 0x70;  St->vf4(&k, 4) (+0x10: write) }   (St = [ctx] re-read)
//       else { root = rec; while ([root+0x50]) root = [root+0x50];  0x004264C0(this, ctx, root);  b = bitmap[i] (re-read) } } }
//   St->vf2(5); m = -1; St->vf4(&m, 4); St->vf2(6); St->vf4(&m, 4); St->vf2(0xA); w = 0xFFFF; St->vf4(&w, 2); St->vf2(0xB); return St->vf4(&m, 4)
// EAX AT THE RET: the result of the last vf4 call, entered with EAX = St's vtable pointer (`mov eax,[esi]`): naked preload thunk WriteEax (callee-EAX rule; the lab mock passes its
// entry EAX through a third of the time).
// Receivers: St is the context's stream (receiver unknown slots 2 / 4); every call pops its own pushes (the prep's SPLIT-FAR chain is across the generic roots, judged not real).
// pad 0042634B (1 byte `nop`) / 0042634C (4 bytes `lea esp,[esp]`) / 0042638A (6 bytes `lea ebx,[ebx]`), all executed (they fall through into the loops), not reproduced.
// Verified in tests/lab/FUN_00426300.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// st->vf4(p, n) (+0x10, 2 arguments) entered with EAX = st's vtable pointer, as the original's last call; returns the callee's EAX.
__declspec(naked) uint32_t __fastcall FUN_00426300_WriteEax(void* /*st*/, const void* /*p*/, uint32_t /*n*/) {
    __asm {
        mov  eax, dword ptr [ecx]
        push dword ptr [esp + 4]
        push edx
        call dword ptr [eax + 0x10]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_00426300(void* self, void* /*edx*/, uint32_t a1) {
    void* const ctx = reinterpret_cast<void*>(static_cast<uintptr_t>(a1));
    void* const q = h2::rdp(h2::rdp(h2::gp(0x006A8C64), 0x98), 0xAD8);
    h2::callThis<uint32_t>(0x004264C0, self, ctx, h2::rd<uint32_t>(q, 8));
    const uint32_t base = h2::callThis<uint32_t>(0x00472240, h2::rdp(self, 0x14));

    if (h2::rd<uint32_t>(ctx, 0xC) != 0) {
        a1 = 0;                                         // the original's byte offset i * 0x380 lives in its own argument slot
        uint32_t i = 0;
        do {
            uint32_t bits = h2::rd<uint8_t>(h2::rdp(ctx, 8), i);
            if (bits != 0) {
                uint8_t* rec = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x00472240, h2::rdp(self, 0x14)) + a1));
                for (uint32_t mask = 1; mask <= 0x80; mask <<= 1, rec += 0x70) {
                    if (!(bits & mask)) continue;
                    if (h2::rd<uint32_t>(rec, 0x3C) & 0x4000000u) {
                        uint8_t* const cell = static_cast<uint8_t*>(h2::rdp(ctx, 8)) + (i >> 3);
                        *cell &= static_cast<uint8_t>(~mask);
                        h2::vcall<uint32_t>(h2::rdp(ctx, 0), 2, 5u);
                        uint32_t k = static_cast<uint32_t>(static_cast<int32_t>(static_cast<uint32_t>(reinterpret_cast<uintptr_t>(rec)) - base) / 0x70);
                        h2::vcall<uint32_t>(h2::rdp(ctx, 0), 4, &k, 4u);
                    } else {
                        void* root = rec;
                        while (h2::rdp(root, 0x50)) root = h2::rdp(root, 0x50);
                        h2::callThis<uint32_t>(0x004264C0, self, ctx, root);
                        bits = h2::rd<uint8_t>(h2::rdp(ctx, 8), i);
                    }
                }
            }
            a1 += 0x380;
            ++i;
        } while (i != h2::rd<uint32_t>(ctx, 0xC));
    }

    h2::vcall<uint32_t>(h2::rdp(ctx, 0), 2, 5u);
    uint32_t m = 0xFFFFFFFFu;
    uint32_t w = 0xFFFFu;
    h2::vcall<uint32_t>(h2::rdp(ctx, 0), 4, &m, 4u);
    h2::vcall<uint32_t>(h2::rdp(ctx, 0), 2, 6u);
    h2::vcall<uint32_t>(h2::rdp(ctx, 0), 4, &m, 4u);
    h2::vcall<uint32_t>(h2::rdp(ctx, 0), 2, 0xAu);
    h2::vcall<uint32_t>(h2::rdp(ctx, 0), 4, &w, 2u);
    h2::vcall<uint32_t>(h2::rdp(ctx, 0), 2, 0xBu);
    return FUN_00426300_WriteEax(h2::rdp(ctx, 0), &m, 4u);
}

} // namespace h2::impl
