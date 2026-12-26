// FUN_00593be0 -- 0x00593BE0 -- undercarriagecar.cpp: initialise the front/rear of an undercarriage (this+0x88 front and this+0x8c rear wheel records): store three float constants and
// run the two per-wheel loops.
//
//   uint32_t __thiscall FUN_00593be0(void* this, uint32_t a1);   // RET 4; EAX = the last value read from [this+0x8c] (the loop condition's `mov eax,[esi+0x8c]`)
//
//   [this+0x90] = 0x43C80000 (400.0f); [this+0x94] = 0x3F860A92; [this+0x98] = 0x3B03126F;      // written after [this+0x88] was read (it is read once, before the stores)
//   n1 = [this+0x88];
//   if (n1 > 0) { i = 0; do { 0x00597E30(this+0xAC+i*0x133, a1) ; 0x00596C90(this+0xA44+i*0x5D) ; ++i } while (i < [this+0x88]); }   // signed `jl`, [this+0x88] re-read after the calls
//   n2 = [this+0x8C];
//   if (n2 > 0) { i = 0; do { 0x00597E30(this+0x578+i*0x133, a1) ; 0x00596A00(this+0xBB8+i*0x35) ; ++i } while (i < [this+0x8C]); }
//   return [this+0x8C] as last read;
//
// Callees (all __thiscall, ECX = the element address): 0x00597E30 takes ONE stack argument (RET 4; its real code is the per-element update), 0x00596C90 / 0x00596A00 take none (0x00596C90 is a
// `jmp 0x00596A00`-style stub, plain RET). Their results are ignored (EAX is overwritten by the loop's reads). Mock arity from the callees' own RET n.
// pad 0x00593C1C(4 bytes `lea esp,[esp]` executed in the original) and 0x00593C5F(1 byte `nop`): alignment filler inside the size, not reproduced here (skipped).
// Convention from the asm: `mov esi,ecx` (ECX = this), one stack argument ([esp+0x14] after four pushes), `ret 4`. Verified in the function lab (tests/lab/FUN_00593be0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00593be0(void* self, void* /*edx*/, uint32_t a1) {
    uint8_t* const p = static_cast<uint8_t*>(self);
    const int32_t n1 = h2::rd<int32_t>(self, 0x88);
    h2::wr<uint32_t>(self, 0x90, 0x43C80000u);
    h2::wr<uint32_t>(self, 0x94, 0x3F860A92u);
    h2::wr<uint32_t>(self, 0x98, 0x3B03126Fu);
    if (n1 > 0) {
        int32_t i = 0;
        do {
            h2::callThis<uint32_t>(0x00597E30, p + 0xAC + i * 0x133, a1);
            h2::callThis<uint32_t>(0x00596C90, p + 0xA44 + i * 0x5D);
            ++i;
        } while (i < h2::rd<int32_t>(self, 0x88));
    }
    int32_t n2 = h2::rd<int32_t>(self, 0x8C);
    if (n2 > 0) {
        int32_t i = 0;
        do {
            h2::callThis<uint32_t>(0x00597E30, p + 0x578 + i * 0x133, a1);
            h2::callThis<uint32_t>(0x00596A00, p + 0xBB8 + i * 0x35);
            ++i;
            n2 = h2::rd<int32_t>(self, 0x8C);
        } while (i < n2);
    }
    return static_cast<uint32_t>(n2);
}

} // namespace h2::impl
