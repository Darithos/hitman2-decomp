// ZSHOTOBJ_ctor -- 0x004862D0 -- constructor of ZSHOTOBJ: run the ZSTDOBJ base constructor, install the vtable, register the four ZMsg names with the engine database,
// allocate and construct the shot's helper object and count the instance.
//
//   uint32_t __thiscall ZSHOTOBJ_ctor(ZSHOTOBJ* this, uint32_t a1, uint32_t a2, uint32_t a3);        // RET 12; EAX = this (the original ends in MOV EAX,ESI)
//
// 0x00455100(this, a1, a2, a3)                    (__thiscall, RET 12: ZSTDOBJ base constructor; result ignored)
// dword[+0] = 0x0064B488 (ZSHOTOBJ vtable)
// for k in 0..3:  word[this + 0x55 + 2k] = AX of 0x004206E0(ecx = dword[dword[g_pSysInterface 0x6A8C64] + 0x98], name_k, 0, "Z:\\code\\engine\\geomsextend\\zshot...", 0x27 + k)
//                 (the engine object [[g]+0x98] and g itself are RE-READ for every call; __thiscall RET 16; only AX is stored, one WORD)
//                 names: 0x0068559C ("Activate"), 0x0068671C ("CanPenetrate"), 0x00686740 ("ProjectileHit"), 0x00687EAC ("HitObject"); file string 0x00687EB8
// p = cdecl 0x004DFA10(0x6D);  obj = p ? __thiscall 0x005C5CC0(p) : 0;     // 0x005C5CC0 ends in MOV EAX,ECX; RET (full EAX)
// dword[this + 0x41] = obj;  byte[obj + 0x6C] = 1;                          // NO null check: an allocation failure (obj == 0) writes to address 0x6C and crashes, in the original too
// dword[0x006ABD1C] += 1;                                                   // global instance counter
// return this;
// Globals: 0x006A8C64 (g_pSysInterface, pointer, read 4x), 0x006ABD1C (counter, read-modify-write).
// The MSVC 6 C++ exception frame of the original (push -1 / handler / fs:[0], the try-level stores) is NOT reproduced: it is not observable unless an exception propagates.
// Verified in the function lab (tests/lab/ZSHOTOBJ_ctor.cpp); the allocation-failure path (store through a null pointer) cannot be mapped on Windows 10+, so it was traced on the
// ORIGINAL alone with a vectored handler that skips the faulting store; the reimplementation performs the same store through the null pointer (same access violation) and is not run there.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZSHOTOBJ_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x00455100, self, a1, a2, a3);
    h2::wr<uint32_t>(self, 0, 0x0064B488u);

    void* eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    uint32_t r = h2::callThis<uint32_t>(0x004206E0, eng, h2::gaddr(0x0068559C), 0u, h2::gaddr(0x00687EB8), 0x27u);
    h2::wr<uint16_t>(self, 0x55, static_cast<uint16_t>(r));

    eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    r = h2::callThis<uint32_t>(0x004206E0, eng, h2::gaddr(0x0068671C), 0u, h2::gaddr(0x00687EB8), 0x28u);
    h2::wr<uint16_t>(self, 0x57, static_cast<uint16_t>(r));

    eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    r = h2::callThis<uint32_t>(0x004206E0, eng, h2::gaddr(0x00686740), 0u, h2::gaddr(0x00687EB8), 0x29u);
    h2::wr<uint16_t>(self, 0x59, static_cast<uint16_t>(r));

    eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    r = h2::callThis<uint32_t>(0x004206E0, eng, h2::gaddr(0x00687EAC), 0u, h2::gaddr(0x00687EB8), 0x2Au);
    h2::wr<uint16_t>(self, 0x5B, static_cast<uint16_t>(r));

    const uint32_t p = h2::callCdecl<uint32_t>(0x004DFA10, 0x6Du);
    uint32_t obj = 0u;
    if (p != 0u) obj = h2::callThis<uint32_t>(0x005C5CC0, reinterpret_cast<const void*>(static_cast<uintptr_t>(p)));
    h2::wr<uint32_t>(self, 0x41, obj);
    *reinterpret_cast<volatile uint8_t*>(static_cast<uintptr_t>(obj) + 0x6C) = 1u;      // unchecked, as in the original
    h2::gset<uint32_t>(0x006ABD1C, h2::g<uint32_t>(0x006ABD1C) + 1u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
