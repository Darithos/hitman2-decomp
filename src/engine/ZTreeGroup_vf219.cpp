// ZTreeGroup::vf219 -- 0x005C9000 -- walk the packed tree data of this->0x14: replace the first-level dwords with fn(dword), then visit the child nodes with 0x005C8540.
//
//   uint32_t __thiscall ZTreeGroup_vf219(ZTreeGroup* this, uint32_t (__thiscall* fn)(void*));   // RET 4; returns EAX (callers may read it): see below
//
// tree = this->0x14;  hdr = tree + 0x14;  data = *(uint32_t*)tree + tree;                                   // hdr = the tree header, data = the element base
// ctx  = { hdr, data, fn }                                                                                   // the original's 12-byte frame area, passed BY ADDRESS below
// count = (*(uint16_t*)hdr >> 3) & 0xFFF;                                                                    // bit 15 and bits 0..2 are ignored
// if (count) { e = data + (*(uint16_t*)(hdr+4) << 4);  do { *(uint32_t*)e = fn(*(uint32_t*)e);  e += 0x10; } while (--count); }     // fn is __thiscall, no stack args
// n = *(uint16_t*)(hdr+2);                                                                                   // re-read AFTER the loop (fn may have changed the header)
// if (n) { node = hdr + 6*n;  if (node) do { callThis(0x005C8540, node, &ctx);  f = *(uint16_t*)node;  node += 6; } while ((f & 0x8000) == 0); }
//
// R2: the original passes the address of its three frame slots {hdr, data, fn} (12 bytes, `sub esp,0xC`) and the callee 0x005C8540 reads all three
//     (hdr at +0, data at +4, fn at +8), so `ctx` is a 12-byte struct of exactly that layout.
//
// EAX AT THE RET (all paths write EAX completely, so no entryEax is needed):
//   n == 0 (or the node pointer wraps to 0): count == 0 -> 0;  count != 0 -> the result of the LAST fn call (the callee 0x005C8540's EAX is overwritten);
//   n != 0 and the node loop ran: 0x8000 (the `and eax,0x8000` that ended the loop);  node pointer 0 (unreachable with real memory): n.
//
// EAX AT THE fn CALL (callee-leak fix; `call [esp+0x14]` = the function pointer argument, a call the static audit tool cannot follow): the result of fn reaches memory
// (`mov [esi],eax`, the element is overwritten) and, for the last element, EAX at the RET. An fn that returns WITHOUT writing EAX (a bare `ret`, or `mov al,..` only) hands back the
// EAX it was entered with, and in the original that is `count` (the `and eax,0xfff` result) on the first call and the PREVIOUS fn result on every later one (`mov [esi],eax ;
// add esi,16 ; dec ebx ; jnz` does not touch EAX; ECX is reloaded from the element). A plain C++ call of fn returns whatever EAX the compiler held, so the call goes through a naked
// thunk (ZTreeGroup_vf219_CallEax0) that loads ECX and EAX = `eax` (count, then the previous result) like the original. The only direct caller found in the executable
// (0x00456579, fn = 0x00413E20 = `mov eax,ecx ; ret`) never leaks; the thunk makes the function right for any fn.
// Verified in the function lab (tests/lab/ZTreeGroup_vf219.cpp); the fn mock is a naked EAX pass-through. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall function without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZTreeGroup_vf219_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]             // fn
        mov  ecx, [esp + 8]             // ecxv
        mov  eax, [esp + 12]            // eaxIn
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZTreeGroup_vf219(void* self, void* /*edx*/, uint32_t fn) {
    struct Ctx { uint32_t hdr, data, fn; } ctx;                   // 12 bytes = the original's three frame slots at [esp+8], [esp+0xC], [esp+0x10]
    const uint32_t tree = rd<uint32_t>(self, 0x14);
    const void* const treep = reinterpret_cast<const void*>(static_cast<uintptr_t>(tree));
    const uint32_t hdr = tree + 0x14u;
    const void* const hdrp = reinterpret_cast<const void*>(static_cast<uintptr_t>(hdr));
    const uint32_t data = rd<uint32_t>(treep, 0) + tree;
    ctx.hdr = hdr;
    ctx.data = data;
    ctx.fn = fn;
    const uint32_t count = (static_cast<uint32_t>(rd<uint16_t>(hdrp, 0)) >> 3) & 0xFFFu;
    uint32_t eax = count;                                          // EAX after the `and`: 0 when the element loop is skipped
    if (count != 0) {
        uint32_t e = (static_cast<uint32_t>(rd<uint16_t>(hdrp, 4)) << 4) + data;
        for (uint32_t k = count; k != 0; --k) {
            void* const ep = reinterpret_cast<void*>(static_cast<uintptr_t>(e));
            eax = ZTreeGroup_vf219_CallEax0(static_cast<uintptr_t>(fn), rd<uint32_t>(ep, 0), eax);   // EAX at the call: count, then the previous fn result
            wr<uint32_t>(ep, 0, eax);
            e += 0x10u;
        }
    }
    const uint32_t n = rd<uint16_t>(hdrp, 2);                      // `mov di,[edi+2]`: read after the loop
    if (n == 0) return eax;
    uint32_t node = hdr + 6u * n;
    if (node == 0) return n;                                       // EAX = the zero-extended count
    do {
        h2::callThis<uint32_t>(0x005C8540, reinterpret_cast<const void*>(static_cast<uintptr_t>(node)), &ctx);
        eax = static_cast<uint32_t>(rd<uint16_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(node)), 0)) & 0x8000u;
        node += 6u;
    } while (eax == 0);
    return eax;
}

} // namespace h2::impl
