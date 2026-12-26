// FUN_005b8760 -- 0x005B8760 -- iozip.cpp: compute the size of this node (its children's sizes through vf4, plus the sizes of the attached entry list), round it to 4,
// (re)allocate the node's header block and fill it: [0] = this[8], [1] = total size word, [2] = header size, then optional child count / entry count / entry sizes.
//
//   uint32_t __thiscall FUN_005b8760(void* this, uint8_t flat);   // RET 4 (only BL, the low byte of the argument, is used); EAX = this[1] & 0x3FFFFFFF at the end
//
//   this[1] = 0; nChild = 0;  for (c = this[9]; c; c = c[0xC]) { ++nChild; this[1] = (c->vf4(flat) + this[1]) | 0x80000000; }   // call [vt+0x10], 1 arg (the full argument dword)
//   base = this[1] & 0x3FFFFFFF;  nEnt = 0;  for (e = this[6]; e; e = e[2]) { this[1] += e[4]; ++nEnt; }
//   this[1] = (this[1] + 3) & ~3;  if (flat) { if (nEnt > 1) nEnt = 1; } else if (nEnt > 1) this[1] |= 0x40000000;
//   if (this[3]) A ? A->vf3(this[3]) (+0xC, 1 arg) : free 0x005A0D12(this[3]) (cdecl);         // A = *(void**)[0x006643CC] = the allocator object (global 0x006A8C58), re-read per use
//   h = A ? A->vf1(nEnt * 4 + 0x20) (+4, 1 arg) : malloc 0x005A0D7B((nEnt * 4 + 0x20) & 0x1FFFFFFF) (cdecl);
//   this[3] = h; h[0] = this[8]; w = h + 2;
//   if (this[1] & 0xC0000000) { ++w; if (this[1] < 0) *w++ = nChild; if (this[1] & 0x40000000) { *w++ = nEnt; for (e = this[6]; e; e = e[2]) *w++ = e[4]; }
//                               this[3][2] = base + (w - this[3]) * 4; }
//   this[2] = (w - this[3]) * 4;  this[1] += this[2];  this[3][1] = this[1];  return this[1] & 0x3FFFFFFF;
//
// Callee-EAX: the vf4 result and the allocator's vf1 result are used, so those calls go through a naked thunk that enters the callee with the original's EAX (the child's vtable
// pointer / the allocation size); the allocator's vf3 (free; result not used) goes through it too, with EAX = the freed block like the original. receiver unknown slot 4 (the child nodes' class), slots 3 / 1 (allocator).
// The prep's SPLIT-FAR chain over these sites was judged not real (rule (m)): every push here is popped by the next call (1 arg each), the stack is balanced at each call.
// pad 005B877B(1 byte nop) + 005B877C(4 bytes lea esp,[esp]): executed once before the child loop when this[9] != 0, not reproduced.
// The CRT callees ignore ECX (0x005A0D12 free: its `push ecx` is the out slot of 0x005A45AD; 0x005A0D7B: push/push/call/pop/pop/ret).
// Verified in the function lab (tests/lab/FUN_005b8760.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// ECX = obj ; EAX = eaxIn ; push a ; call [[obj]+off]
__declspec(naked) uint32_t __stdcall FB8760_Call1(void* /*obj*/, uint32_t /*off*/, uint32_t /*a*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        add  edx, [esp + 8]
        mov  eax, [esp + 16]
        push dword ptr [esp + 12]
        call dword ptr [edx]
        ret  16
    }
}
inline uint32_t U(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall FUN_005b8760(void* self, void* /*edx*/, uint32_t flat) {
    uint8_t* const s = static_cast<uint8_t*>(self);
    int32_t nEnt = 0;
    wr<uint32_t>(s, 4, 0);
    uint32_t nChild = 0;
    for (uint8_t* ch = static_cast<uint8_t*>(rdp(s, 0x24)); ch; ch = static_cast<uint8_t*>(rdp(ch, 0x30))) {
        ++nChild;
        const uint32_t r = FB8760_Call1(ch, 0x10, flat, rd<uint32_t>(ch, 0));
        wr<uint32_t>(s, 4, (r + rd<uint32_t>(s, 4)) | 0x80000000u);
    }
    const uint32_t base = rd<uint32_t>(s, 4) & 0x3fffffffu;
    for (uint8_t* e = static_cast<uint8_t*>(rdp(s, 0x18)); e; e = static_cast<uint8_t*>(rdp(e, 8))) {
        wr<uint32_t>(s, 4, rd<uint32_t>(s, 4) + rd<uint32_t>(e, 0x10));
        ++nEnt;
    }
    const uint32_t tot = (rd<uint32_t>(s, 4) + 3) & 0xfffffffcu;
    wr<uint32_t>(s, 4, tot);
    if (static_cast<uint8_t>(flat)) {
        if (nEnt > 1) nEnt = 1;
    } else if (nEnt > 1) {
        wr<uint32_t>(s, 4, tot | 0x40000000u);
    }
    void* const old = rdp(s, 0xc);
    if (old) {
        void* const a = h2::gp(h2::g<uint32_t>(0x006643CC));
        if (a) FB8760_Call1(a, 0xc, U(old), U(old));
        else h2::callCdecl<void>(0x005A0D12, old);
    }
    void* const a = h2::gp(h2::g<uint32_t>(0x006643CC));
    const uint32_t size = static_cast<uint32_t>(nEnt) * 4 + 0x20;
    uint8_t* h;
    if (a) h = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(FB8760_Call1(a, 4, size, size)));
    else h = h2::callCdecl<uint8_t*>(0x005A0D7B, size & 0x1fffffffu);
    const uint32_t first = rd<uint32_t>(s, 0x20);
    wr<void*>(s, 0xc, h);
    wr<uint32_t>(h, 0, first);
    uint8_t* w = h + 8;
    const uint32_t f = rd<uint32_t>(s, 4);
    if (f & 0xc0000000u) {
        w += 4;
        if (static_cast<int32_t>(f) < 0) {
            wr<uint32_t>(w, 0, nChild);
            w += 4;
        }
        if (rd<uint32_t>(s, 4) & 0x40000000u) {
            wr<uint32_t>(w, 0, static_cast<uint32_t>(nEnt));
            w += 4;
            for (uint8_t* e = static_cast<uint8_t*>(rdp(s, 0x18)); e; e = static_cast<uint8_t*>(rdp(e, 8))) {
                wr<uint32_t>(w, 0, rd<uint32_t>(e, 0x10));
                w += 4;
            }
        }
        uint8_t* const q = static_cast<uint8_t*>(rdp(s, 0xc));
        wr<uint32_t>(q, 8, base + static_cast<uint32_t>(((U(w) - U(q)) >> 2) << 2));
    }
    uint8_t* const q = static_cast<uint8_t*>(rdp(s, 0xc));
    const uint32_t tot2 = rd<uint32_t>(s, 4);
    const uint32_t len = static_cast<uint32_t>((static_cast<int32_t>(U(w) - U(q)) >> 2) << 2);
    wr<uint32_t>(s, 8, len);
    wr<uint32_t>(s, 4, tot2 + len);
    wr<uint32_t>(q, 4, tot2 + len);
    return rd<uint32_t>(s, 4) & 0x3fffffffu;
}

} // namespace h2::impl
