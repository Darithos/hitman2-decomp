// FUN_00426040 -- 0x00426040 -- eventlist.cpp (unnamed; called from 0x00425D60): writes an event list to a save stream. The record pointers of the table at this+0xC are turned into
// indices (relative to the record array of [this+0x14]) for the write and back into pointers afterwards.
//
//   uint32_t __thiscall FUN_00426040(void* this, void* stream);   // RET 4
//
//   S = stream, O = [this+8] (re-read at every use), L = O->vf7() (+0x1C), P = O->vf8() (+0x20)
//   S->vf2(9) (+0x08);  S->vf4(O+0xC, 4); S->vf4(O+0x10, 4); S->vf4(O+0x14, 4)   (vf4 = +0x10: write(ptr, n))
//   n = L->vf5() (+0x14);  S->vf4(&n, 4);  L->vf18(cur) (+0x48);  v = L->vf20(cur) (+0x50)   (cur: a 12-byte cursor in the 0x18-byte frame)
//   while (cur[0]) { S->vf4(&v, 4); v = L->vf20(cur); }       (v lives in the original's own argument slot: writes own arg slot, thiscall RET 4)
//   k = 0x1000;  S->vf4(&k, 4);  S->vf4(P, k * 4)  (k re-read after the call);  S->vf10('LOR3' = 0x4C4F5233) (+0x28)
//   base = 0x00472240([this+0x14])  (thiscall getter: [ecx+4])
//   for i in 0 .. [O+0x10]:  T = [this+0xC];  T[i] = T[i] ? (int)(T[i] - base) / 0x70 : -1        ([O+0x10] = the last index, -1 = empty; re-read every iteration)
//   S->vf4([this+0xC], ([O+0x10] + 1) * 4)
//   for i in 0 .. [O+0x10]:  T[i] = (T[i] == -1) ? 0 : T[i] * 0x70 + base
// EAX AT THE RET: the loop counter at the exit of the second loop ([O+0x10] + 1, as re-read in its last iteration), or O itself when [O+0x10] == -1 (`mov eax,[edi+8]` before the test).
// Receivers: S is the caller's stream (receiver unknown slots 2 / 4 / 10), L / O loaded pointers (receiver unknown slots 5 / 18 / 20 / 7 / 8); every call pops its own pushes
// (the prep's SPLIT-FAR chain is across the generic roots and judged not real). Plain C++: no x87, no EDX, no partial EAX.
// Verified in tests/lab/FUN_00426040.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

// __declspec(safebuffers) (r1225 repair, audit 2): without it /GS gives the address-taken parameter a1 a local shadow copy and `&a1` is that local, not the
// caller's argument slot as in the original (checked in the compiled object: the LEA now addresses the slot). The original has no cookie either.
__declspec(safebuffers)
uint32_t __fastcall FUN_00426040(void* self, void* /*edx*/, uint32_t a1) {
    void* const stream = reinterpret_cast<void*>(static_cast<uintptr_t>(a1));
    h2::vcall<uint32_t>(stream, 2, 9u);
    h2::vcall<uint32_t>(stream, 4, h2::rd<uint32_t>(self, 8) + 0xC, 4u);
    h2::vcall<uint32_t>(stream, 4, h2::rd<uint32_t>(self, 8) + 0x10, 4u);
    h2::vcall<uint32_t>(stream, 4, h2::rd<uint32_t>(self, 8) + 0x14, 4u);
    void* const list = h2::vcall<void*>(h2::rdp(self, 8), 7);
    const uint32_t payload = h2::vcall<uint32_t>(h2::rdp(self, 8), 8);
    uint32_t n = h2::vcall<uint32_t>(list, 5);
    h2::vcall<uint32_t>(stream, 4, &n, 4u);
    uint32_t cur[3];                                    // the original's cursor cell (12 bytes of its frame)
    h2::vcall<uint32_t>(list, 18, cur);
    a1 = h2::vcall<uint32_t>(list, 20, cur);            // the original keeps v in its own argument slot
    while (cur[0] != 0) {
        h2::vcall<uint32_t>(stream, 4, &a1, 4u);
        a1 = h2::vcall<uint32_t>(list, 20, cur);
    }
    uint32_t k = 0x1000;
    h2::vcall<uint32_t>(stream, 4, &k, 4u);
    h2::vcall<uint32_t>(stream, 4, payload, k * 4);
    h2::vcall<uint32_t>(stream, 10, 0x4C4F5233u);
    const uint32_t base = h2::callThis<uint32_t>(0x00472240, h2::rdp(self, 0x14));

    if (h2::rd<uint32_t>(h2::rdp(self, 8), 0x10) + 1 != 0) {
        uint32_t i = 0;
        do {
            uint8_t* const cell = static_cast<uint8_t*>(h2::rdp(self, 0xC)) + i * 4;
            const uint32_t v = h2::rd<uint32_t>(cell, 0);
            h2::wr<uint32_t>(cell, 0, v ? static_cast<uint32_t>(static_cast<int32_t>(v - base) / 0x70) : 0xFFFFFFFFu);
            ++i;
        } while (i != h2::rd<uint32_t>(h2::rdp(self, 8), 0x10) + 1);
    }
    h2::vcall<uint32_t>(stream, 4, h2::rdp(self, 0xC), h2::rd<uint32_t>(h2::rdp(self, 8), 0x10) * 4 + 4);

    void* const o = h2::rdp(self, 8);
    if (h2::rd<uint32_t>(o, 0x10) + 1 == 0) return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(o));
    uint32_t i = 0, end;
    do {
        uint8_t* const cell = static_cast<uint8_t*>(h2::rdp(self, 0xC)) + i * 4;
        const uint32_t v = h2::rd<uint32_t>(cell, 0);
        h2::wr<uint32_t>(cell, 0, v == 0xFFFFFFFFu ? 0u : v * 0x70 + base);
        ++i;
        end = h2::rd<uint32_t>(h2::rdp(self, 8), 0x10) + 1;
    } while (i != end);
    return end;
}

} // namespace h2::impl
