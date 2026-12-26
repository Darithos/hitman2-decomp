// ZEngineDataBase_operator_assign -- 0x00401BC0 -- enginedatabase.cpp: ZEngineDataBase::operator=(const ZEngineDataBase&), the compiler-written member-wise copy
// of the big (0x5D87-byte) engine database object. Member by member, in the original's order (offsets are this / other):
//   dwords 0x00..0x14, 0x1C..0x40 (0x18 is not copied), 0x20 dwords 0x44..0xC0 (loop), dword 0xC4 (0xC8 is not copied);
//   0x80 records of 0x14 bytes at 0xCC (loop): dwords +0, +4, [+8 only when &other != this: the record member's own operator= self-test], +0xC, +0x10;
//   dwords 0xACC, 0xAD0, 0xAD4, 0xAD8..0xAE8, 0xAF0..0xB04 (0xAEC is not copied), 0x90 bytes 0xB08..0xB97 (byte loop), bytes 0xB98..0xB9C,
//   dword 0xB9D only when &other != this, dwords 0xBA1 / 0xBA5, bytes 0xBA9..0xBAE, dwords 0xBAF / 0xBB3;
//   0x005B2B60(this + 0xBB7, other + 0xBB7)   (__thiscall RET 4: the string member's operator=; its EAX is not used)
//   0x402 dwords 0xC37..0x1C3B (loop), dwords 0x1C3F / 0x1C43 / 0x1C47 (0x1C4B is not copied), 0x4000 bytes 0x1C4F..0x5C4E (byte loop), dword 0x5C4F,
//   dwords 0x5C57..0x5C6B (0x5C53 is not copied), 0x90 bytes 0x5C6F..0x5CFE (byte loop), dwords 0x5D03 / 0x5D07 / 0x5D0B, 30 dwords 0x5D0F..0x5D83.
// The original copies with plain loads and stores (each read before the store that follows it), so an overlapping `other` gives the same bytes here: the C++ below
// performs the same reads and writes in the same order.
//
//   ZEngineDataBase* __thiscall ZEngineDataBase::operator=(const ZEngineDataBase* other);   // RET 4
//   EAX at the RET: this.
//
// Alignment pads inside the size, not reproduced (all executed once, falling into the loop heads): 0x00401C3B (1) + 0x00401C3C (4), 0x00401C79 (7),
// 0x00401D5B (1) + 0x00401D5C (4), 0x00401E59 (7), 0x00401EAD (3).
// Size 1279. Verified in the function lab (tests/lab/ZEngineDataBase_operator_assign.cpp). Not hooked.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline void ZEngineDataBase_operator_assign_Cp32(uint8_t* d, const uint8_t* s, uintptr_t off) { h2::wr<uint32_t>(d, off, h2::rd<uint32_t>(s, off)); }
inline void ZEngineDataBase_operator_assign_Cp8(uint8_t* d, const uint8_t* s, uintptr_t off) { h2::wr<uint8_t>(d, off, h2::rd<uint8_t>(s, off)); }
} // namespace

void* __fastcall ZEngineDataBase_operator_assign(void* self, void* /*edx*/, const void* other) {
    uint8_t* const d = static_cast<uint8_t*>(self);
    const uint8_t* const s = static_cast<const uint8_t*>(other);
    const bool same = (d == s);

    for (uintptr_t o = 0x00; o <= 0x14; o += 4) ZEngineDataBase_operator_assign_Cp32(d, s, o);
    for (uintptr_t o = 0x1C; o <= 0x40; o += 4) ZEngineDataBase_operator_assign_Cp32(d, s, o);
    for (uintptr_t o = 0x44; o < 0xC4; o += 4) ZEngineDataBase_operator_assign_Cp32(d, s, o);
    ZEngineDataBase_operator_assign_Cp32(d, s, 0xC4);

    for (unsigned i = 0; i < 0x80; ++i) {                                   // 0x80 records of 0x14 bytes at 0xCC
        const uintptr_t r = 0xCC + 0x14 * i;
        ZEngineDataBase_operator_assign_Cp32(d, s, r + 0x0);
        ZEngineDataBase_operator_assign_Cp32(d, s, r + 0x4);
        if (!same) ZEngineDataBase_operator_assign_Cp32(d, s, r + 0x8);   // the member's operator=: `if (this != &other)`
        ZEngineDataBase_operator_assign_Cp32(d, s, r + 0xC);
        ZEngineDataBase_operator_assign_Cp32(d, s, r + 0x10);
    }
    ZEngineDataBase_operator_assign_Cp32(d, s, 0xACC);
    ZEngineDataBase_operator_assign_Cp32(d, s, 0xAD0);
    ZEngineDataBase_operator_assign_Cp32(d, s, 0xAD4);
    for (uintptr_t o = 0xAD8; o <= 0xAE8; o += 4) ZEngineDataBase_operator_assign_Cp32(d, s, o);
    for (uintptr_t o = 0xAF0; o <= 0xB04; o += 4) ZEngineDataBase_operator_assign_Cp32(d, s, o);
    for (uintptr_t o = 0xB08; o < 0xB08 + 0x90; ++o) ZEngineDataBase_operator_assign_Cp8(d, s, o);
    for (uintptr_t o = 0xB98; o <= 0xB9C; ++o) ZEngineDataBase_operator_assign_Cp8(d, s, o);
    if (!same) ZEngineDataBase_operator_assign_Cp32(d, s, 0xB9D);           // the address compare of the original (this+0xB9D vs other+0xB9D)
    ZEngineDataBase_operator_assign_Cp32(d, s, 0xBA1);
    ZEngineDataBase_operator_assign_Cp32(d, s, 0xBA5);
    for (uintptr_t o = 0xBA9; o <= 0xBAE; ++o) ZEngineDataBase_operator_assign_Cp8(d, s, o);
    ZEngineDataBase_operator_assign_Cp32(d, s, 0xBAF);
    ZEngineDataBase_operator_assign_Cp32(d, s, 0xBB3);

    h2::callThis<uint32_t>(0x005B2B60, d + 0xBB7, s + 0xBB7);

    for (uintptr_t o = 0xC37; o < 0xC37 + 4 * 0x402; o += 4) ZEngineDataBase_operator_assign_Cp32(d, s, o);
    ZEngineDataBase_operator_assign_Cp32(d, s, 0x1C3F);
    ZEngineDataBase_operator_assign_Cp32(d, s, 0x1C43);
    ZEngineDataBase_operator_assign_Cp32(d, s, 0x1C47);
    for (uintptr_t o = 0x1C4F; o < 0x1C4F + 0x4000; ++o) ZEngineDataBase_operator_assign_Cp8(d, s, o);
    ZEngineDataBase_operator_assign_Cp32(d, s, 0x5C4F);
    for (uintptr_t o = 0x5C57; o <= 0x5C6B; o += 4) ZEngineDataBase_operator_assign_Cp32(d, s, o);
    for (uintptr_t o = 0x5C6F; o < 0x5C6F + 0x90; ++o) ZEngineDataBase_operator_assign_Cp8(d, s, o);
    ZEngineDataBase_operator_assign_Cp32(d, s, 0x5D03);
    ZEngineDataBase_operator_assign_Cp32(d, s, 0x5D07);
    ZEngineDataBase_operator_assign_Cp32(d, s, 0x5D0B);
    for (uintptr_t o = 0x5D0F; o <= 0x5D83; o += 4) ZEngineDataBase_operator_assign_Cp32(d, s, o);
    return self;
}

} // namespace h2::impl
