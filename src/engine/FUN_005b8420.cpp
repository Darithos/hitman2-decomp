// FUN_005b8420 -- 0x005B8420 -- iozip.cpp: destructor body of the list container whose vtable is 0x0065F570 (the destructor stores that vtable into [this] first, as a base-class destructor does): frees its
// buffers, destroys the child objects and the entry nodes it still holds, and unlinks itself from its owner's sibling list.
//
//   uint32_t __fastcall FUN_005b8420(void* this);   // thiscall, no stack argument, plain RET; EAX at the RET: see below
//
//   [this] = 0x0065F570 (vtable stored: slots as in the vtable at 0x0065F570; slot 11 (0x005B91C0) counts the entries, slot 26 (0x005B8F00) sets an entry's data);
//   if ([+0x14]) { free([+0x14]);  [+0x14] = 0 }   [+0x10] = 0;   if ([+0xC]) free([+0xC]);                       // [+0xC] is NOT cleared
//   while ([+0x24]) child->vf5(1)   (slot 5 = +0x14, 1 stack argument; the child unlinks itself from [this+0x24] (rule (z): the lab mock does))
//   while (n = [+0x18]) {                                                                // entry list: node = {owner, prev, next, data}
//       if (n.prev) n.prev.next = n.next;  else n.owner.[+0x18] = n.next;
//       if (n.next) n.next.prev = n.prev;  else n.owner.[+0x1C] = n.prev;
//       d = n.data;  n.next = 0;  n.prev = 0;  0x005B5E30(d);  0x005B5E30(n);                   // thiscall, ECX = the pointer to delete (plain RET, no argument)
//   }
//   if ([+0x14]) { free([+0x14]);  [+0x14] = 0 }                                          // free(p) = g ? g->vf3(p) : CRT free 0x005A0D12(p)   (g = [0x006A8C58] via the .rdata dword 0x006643CC, re-read per free)
//   [+0x10] = 0;
//   if (o = [+0x2C]) {                                                                    // unlink this from the owner's sibling list ([+0x30] prev, [+0x34] next)
//       if ([+0x34]) [[+0x34] + 0x30] = [+0x30];  else o.[+0x24] = [+0x30];
//       if (p = [+0x30]) { p.[+0x34] = [+0x34];  [+0x30] = 0;  [+0x34] = 0;  return p; }
//       o.[+0x28] = [+0x34];  [+0x30] = 0;  [+0x34] = 0;  return [+0x34] (as read before the clear);
//   }
// EAX AT THE RET, per path (full dword): o == 0: the last free's result (g slot 3 entered with EAX = the pointer: preloaded thunk, the lab mock is a naked pass-through; the CRT free's result) or 0 when [+0x14] was 0 at the
// final check; o != 0 and [+0x30] != 0: that pointer; o != 0 and [+0x30] == 0: the value of [+0x34].
// Convention: ECX = this (moved to EDI first), no stack argument, plain RET (the callers are not read: the only reference is a call from FUN_00416540 / FUN_005b8390 / an unwind funclet 0x0062AEDF).
// Slots: child slot 5 (+0x14) with 1 argument (pops 4 inferred from the call site: receiver class unknown; destructors of the list's child objects). pad: none. Globals: 0x006A8C58 (pointer, read through 0x006643CC).
// Verified in the function lab (tests/lab/FUN_005b8420.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// g->vf3(p) entered with EAX = p (the original has just loaded the pointer into EAX: mov eax,[edi+N] ; push eax ; call [edx+0xC]); the result may be the function's EAX.
__declspec(naked) uint32_t __stdcall F8420_FreeEax(void* /*g*/, uint32_t /*p*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        mov  edx, dword ptr [ecx]
        push eax
        call dword ptr [edx + 0xc]
        ret  8
    }
}
inline uint32_t F8420_Free(uint32_t p) {
    void* const g = h2::gp(0x006A8C58);
    if (g != nullptr) return F8420_FreeEax(g, p);
    return callCdecl<uint32_t>(0x005A0D12, p);
}
inline void* F8420_P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
} // namespace

uint32_t __fastcall FUN_005b8420(void* self, void* /*edx*/) {
    uint8_t* const s = static_cast<uint8_t*>(self);
    wr<uint32_t>(s, 0, 0x0065F570u);
    uint32_t p = rd<uint32_t>(s, 0x14);
    if (p != 0u) {
        F8420_Free(p);
        wr<uint32_t>(s, 0x14, 0u);
    }
    p = rd<uint32_t>(s, 0xC);
    wr<uint32_t>(s, 0x10, 0u);
    if (p != 0u) F8420_Free(p);
    for (void* child = rdp(s, 0x24); child != nullptr; child = rdp(s, 0x24)) vcall<uint32_t>(child, 5, 1u);
    for (uint8_t* n = static_cast<uint8_t*>(rdp(s, 0x18)); n != nullptr; n = static_cast<uint8_t*>(rdp(s, 0x18))) {
        uint8_t* const prev = static_cast<uint8_t*>(rdp(n, 4));
        if (prev != nullptr) wr<uint32_t>(prev, 8, rd<uint32_t>(n, 8));
        else wr<uint32_t>(rdp(n, 0), 0x18, rd<uint32_t>(n, 8));
        uint8_t* const next = static_cast<uint8_t*>(rdp(n, 8));
        if (next != nullptr) wr<uint32_t>(next, 4, rd<uint32_t>(n, 4));
        else wr<uint32_t>(rdp(n, 0), 0x1C, rd<uint32_t>(n, 4));
        const uint32_t data = rd<uint32_t>(n, 0xC);
        wr<uint32_t>(n, 8, 0u);
        wr<uint32_t>(n, 4, 0u);
        callThis<uint32_t>(0x005B5E30, F8420_P(data));
        callThis<uint32_t>(0x005B5E30, n);
    }
    uint32_t ret = rd<uint32_t>(s, 0x14);
    if (ret != 0u) {
        ret = F8420_Free(ret);
        wr<uint32_t>(s, 0x14, 0u);
    }
    uint8_t* const owner = static_cast<uint8_t*>(rdp(s, 0x2C));
    wr<uint32_t>(s, 0x10, 0u);
    if (owner == nullptr) return ret;
    uint8_t* const next = static_cast<uint8_t*>(rdp(s, 0x34));
    if (next != nullptr) wr<uint32_t>(next, 0x30, rd<uint32_t>(s, 0x30));
    else wr<uint32_t>(owner, 0x24, rd<uint32_t>(s, 0x30));
    uint8_t* const prev = static_cast<uint8_t*>(rdp(s, 0x30));
    if (prev != nullptr) {
        wr<uint32_t>(prev, 0x34, rd<uint32_t>(s, 0x34));
        wr<uint32_t>(s, 0x30, 0u);
        wr<uint32_t>(s, 0x34, 0u);
        return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(prev));
    }
    const uint32_t nx = rd<uint32_t>(s, 0x34);
    wr<uint32_t>(owner, 0x28, nx);
    wr<uint32_t>(s, 0x30, 0u);
    wr<uint32_t>(s, 0x34, 0u);
    return nx;
}

} // namespace h2::impl
