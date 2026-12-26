// FUN_005b88c0 -- 0x005B88C0 -- iozip.cpp: serialise an object into the output cursor `*outp` (the writer of the object chain whose list-node builder is FUN_005b8a70 / FUN_005b8e40): copy the
// header block, let every child write itself, append the payload chunks and pad the stream to a multiple of 4 with zero bytes.
//
//   uint32_t __thiscall FUN_005b88c0(void* this, uint32_t* outp);        // RET 4; EAX = 0 on every path (the last list link / `xor eax,eax` is always 0)
//
//   memcpy-forward([*outp], this[0xC], this[8]);  *outp += this[8];                        // `rep movsd` (n/4 dwords) then `rep movsb` (n%4 bytes)
//   for (child = this[0x24]; child; child = child[0x30]) child->vf3(outp);                 // `call [vtable+0xC]`, one stack argument popped by the callee (the loop keeps ESP: every receiver pops 4)
//   total = 0;
//   for (e = this[0x18]; e; e = e[8]) { copy e[0x10] bytes from e[0xC] to [*outp]; *outp += e[0x10]; total += e[0x10]; }
//   pad = ((total + 3) & ~3) - total;  if (pad) { zero-fill pad bytes at [*outp]; *outp += pad; }
//
// Convention from the asm: ECX read first, one stack argument, `ret 4`. The copies are forward dword-then-byte copies exactly like `rep movsd / rep movsb` (they matter only if source and
// destination overlap); the zero fill is `rep stosd / rep stosb`. The 4-byte alignment filler `lea esp,[esp]` at 0x005B88EC (inside the size) is not reproduced: pad 005B88EC(4 bytes, skipped).
// Receiver class of the vf3 call (slot 3 = +0xC): unknown (a list of child nodes; `receiver unknown slot 3`); it must pop exactly its one argument or the original's loop would drift the stack,
// so rule (m) is not applied. Verified in the function lab (tests/lab/FUN_005b88c0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline void* FUN_005b88c0_P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
// rep movsd (n >> 2 dwords) then rep movsb (n & 3 bytes), both forward
void FUN_005b88c0_Copy(uint32_t dst, uint32_t src, uint32_t n) {
    for (uint32_t k = n >> 2; k != 0; --k) {
        h2::wr<uint32_t>(FUN_005b88c0_P(dst), 0, h2::rd<uint32_t>(FUN_005b88c0_P(src), 0));
        dst += 4u;
        src += 4u;
    }
    for (uint32_t k = n & 3u; k != 0; --k) {
        h2::wr<uint8_t>(FUN_005b88c0_P(dst), 0, h2::rd<uint8_t>(FUN_005b88c0_P(src), 0));
        ++dst;
        ++src;
    }
}
} // namespace

uint32_t __fastcall FUN_005b88c0(void* self, void* /*edx*/, void* outp) {
    const uint32_t n = h2::rd<uint32_t>(self, 8);
    const uint32_t src = h2::rd<uint32_t>(self, 0xC);
    FUN_005b88c0_Copy(h2::rd<uint32_t>(outp, 0), src, n);
    h2::wr<uint32_t>(outp, 0, h2::rd<uint32_t>(outp, 0) + h2::rd<uint32_t>(self, 8));
    for (uint32_t child = h2::rd<uint32_t>(self, 0x24); child != 0u; child = h2::rd<uint32_t>(FUN_005b88c0_P(child), 0x30))
        h2::vcall<uint32_t>(FUN_005b88c0_P(child), 3, outp);          // vtable stored by the child's constructor: unknown; slot = (+0xC) / 4
    uint32_t total = 0;
    for (uint32_t e = h2::rd<uint32_t>(self, 0x18); e != 0u;) {
        const uint32_t len = h2::rd<uint32_t>(FUN_005b88c0_P(e), 0x10);
        const uint32_t s = h2::rd<uint32_t>(FUN_005b88c0_P(e), 0xC);
        FUN_005b88c0_Copy(h2::rd<uint32_t>(outp, 0), s, len);
        h2::wr<uint32_t>(outp, 0, h2::rd<uint32_t>(outp, 0) + h2::rd<uint32_t>(FUN_005b88c0_P(e), 0x10));
        total += h2::rd<uint32_t>(FUN_005b88c0_P(e), 0x10);
        e = h2::rd<uint32_t>(FUN_005b88c0_P(e), 8);
    }
    const uint32_t pad = ((total + 3u) & 0xFFFFFFFCu) - total;
    if (pad != 0u) {
        uint32_t d = h2::rd<uint32_t>(outp, 0);
        for (uint32_t k = pad >> 2; k != 0; --k) { h2::wr<uint32_t>(FUN_005b88c0_P(d), 0, 0u); d += 4u; }
        for (uint32_t k = pad & 3u; k != 0; --k) { h2::wr<uint8_t>(FUN_005b88c0_P(d), 0, 0); ++d; }
        h2::wr<uint32_t>(outp, 0, h2::rd<uint32_t>(outp, 0) + pad);
    }
    return 0u;
}

} // namespace h2::impl
