// ZItemWeapon vtable slot 6 -- 0x00475F50 -- load a weapon from a save stream (ZLoadGame): the base ZItem loader first, then the weapon's own fields, each read with the stream's
// operator>> (0x0042BDE0 int / 0x0042BE20 bool / 0x0042BEA0 float[3] / 0x0042C010 REFTAB*).
//
//   uint32_t __thiscall ZItemWeapon_vf006(ZItemWeapon* this, ZLoadGame* stream);     // RET 4; EAX = (result of the LAST operator>> call & 0xFFFFFF00) | 1
//
// 0x00473660(this, stream)                              ZItem_vf006 (base loader), result ignored
// then, with S = stream (chained calls are `mov ecx,eax; call` = the NEXT call's receiver is the previous call's EAX; every operator>> returns its own `this`, so in the game EAX == S throughout):
//   float3 this+0x86;  int +0x92; int +0x96; int +0x9A -> int +0x9E;
//   int +0xA2 -> int [slot] -> bool +0xA6      where `slot` is THIS FUNCTION'S OWN STACK ARGUMENT SLOT (`lea eax,[esp+0x10]` = the address of arg `stream`, initial value S);
//   [this+0xA7] = *slot;                       // the original reads its argument slot (`mov edx,[esp+0xC]`) AFTER the calls, stores it BEFORE the next calls
//   int +0xAB -> int +0xAF -> int +0xB3;  (S) int +0xB7;  (S) int +0x82;
//   int +0xBF -> +0xC3 -> +0xC7 -> +0xCB;  (S) float3 +0xCF;  int +0xDB -> int +0xDF;
//   bool +0xED -> bool +0xEE;  bool +0xEF -> +0xF0 -> +0xF1 -> +0xF2 -> +0xF3;
//   (S) 0x0042C010(S, [this+0xBB])             // REFTAB* operand = the dword at this+0xBB read at that moment;  result ignored
//   (S) int +0x5C;   r = (S) bool +0xF4;       // `add esi,0xF4`
//   return (r & 0xFFFFFF00) | 1;               // `mov al,1`: only AL is written; EAX keeps the last call's result in bits 8..31
//
// EAX AT THE RET: `mov al,1` after the last operator>> call (0x0042BE20): bits 8..31 are that callee's EAX. Callee-EAX audit: every operator>> (0x0042BDE0, 0x0042BE20, 0x0042BEA0, 0x0042C010)
// ends in `mov eax,esi; pop esi; ret 4` = a full write of `this`, never the entry EAX, so a plain callThis result is the original's EAX (no naked preload thunk needed). The result of the
// chained calls is the next receiver (fully written by the same callees); the lab mocks return either their receiver or a random value to prove the chain is followed.
// R2: the destination slot of the local int is the original's 4-byte argument slot; the stream's operator>>(int*) writes exactly 4 bytes (`push 4`), so a 4-byte local is enough.
// Unchecked by the lab: the real stream operators (mocked; they write only through their destination pointer, never touch this function's other stack slots), the base loader 0x00473660 (mocked).
// Verified in the function lab (tests/lab/ZItemWeapon_vf006.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
inline const void* ZItemWeapon_vf006_P(uint32_t v) { return reinterpret_cast<const void*>(static_cast<uintptr_t>(v)); }
inline uint32_t ZItemWeapon_vf006_I(uint32_t s, const void* dst) { return h2::callThis<uint32_t>(0x0042BDE0, ZItemWeapon_vf006_P(s), dst); }
inline uint32_t ZItemWeapon_vf006_B(uint32_t s, const void* dst) { return h2::callThis<uint32_t>(0x0042BE20, ZItemWeapon_vf006_P(s), dst); }
inline uint32_t ZItemWeapon_vf006_F(uint32_t s, const void* dst) { return h2::callThis<uint32_t>(0x0042BEA0, ZItemWeapon_vf006_P(s), dst); }
} // namespace

uint32_t __fastcall ZItemWeapon_vf006(void* self, void* /*edx*/, void* stream) {
    uint8_t* const t = static_cast<uint8_t*>(self);
    const uint32_t S = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream));
    uint32_t r;
    h2::callThis<uint32_t>(0x00473660, self, stream);
    ZItemWeapon_vf006_F(S, t + 0x86);
    ZItemWeapon_vf006_I(S, t + 0x92);
    ZItemWeapon_vf006_I(S, t + 0x96);
    r = ZItemWeapon_vf006_I(S, t + 0x9A);
    ZItemWeapon_vf006_I(r, t + 0x9E);
    uint32_t slot = S;                                                 // the original's argument slot, passed by address
    r = ZItemWeapon_vf006_I(S, t + 0xA2);
    r = ZItemWeapon_vf006_I(r, &slot);
    ZItemWeapon_vf006_B(r, t + 0xA6);
    h2::wr<uint32_t>(self, 0xA7, *reinterpret_cast<volatile uint32_t*>(&slot));
    r = ZItemWeapon_vf006_I(S, t + 0xAB);
    r = ZItemWeapon_vf006_I(r, t + 0xAF);
    ZItemWeapon_vf006_I(r, t + 0xB3);
    ZItemWeapon_vf006_I(S, t + 0xB7);
    ZItemWeapon_vf006_I(S, t + 0x82);
    r = ZItemWeapon_vf006_I(S, t + 0xBF);
    r = ZItemWeapon_vf006_I(r, t + 0xC3);
    r = ZItemWeapon_vf006_I(r, t + 0xC7);
    ZItemWeapon_vf006_I(r, t + 0xCB);
    ZItemWeapon_vf006_F(S, t + 0xCF);
    r = ZItemWeapon_vf006_I(S, t + 0xDB);
    ZItemWeapon_vf006_I(r, t + 0xDF);
    r = ZItemWeapon_vf006_B(S, t + 0xED);
    ZItemWeapon_vf006_B(r, t + 0xEE);
    r = ZItemWeapon_vf006_B(S, t + 0xEF);
    r = ZItemWeapon_vf006_B(r, t + 0xF0);
    r = ZItemWeapon_vf006_B(r, t + 0xF1);
    r = ZItemWeapon_vf006_B(r, t + 0xF2);
    ZItemWeapon_vf006_B(r, t + 0xF3);
    h2::callThis<uint32_t>(0x0042C010, ZItemWeapon_vf006_P(S), h2::rd<uint32_t>(self, 0xBB));
    ZItemWeapon_vf006_I(S, t + 0x5C);
    r = ZItemWeapon_vf006_B(S, t + 0xF4);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
