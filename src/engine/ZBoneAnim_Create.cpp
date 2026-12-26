// ZBoneAnim_Create -- 0x0047B5F0 -- zlnkobj.cpp: initialise a ZBoneAnim record: clear the fields, ask the engine object of the system interface (0x00424350, __thiscall on [g_pSysInterface+0x98],
// no stack argument, plain RET) for a value stored at this+0x48, store the argument a1 at this+0x74, store -1.0f at this+0x24 and copy the NUL-terminated string a2 to this+0x4C (do-while, the
// terminator included, byte by byte).
//
//   uint32_t __thiscall ZBoneAnim_Create(void* this, uint32_t a1, const char* a2);    // RET 8; EAX = a2 + strlen(a2) + 1 (the string pointer after the loop, all of EAX)
//
//   [this+0x14] = [this] = [this+4] = [this+8] = [this+0x18] = [this+0xC] = [this+0x20] = 0 ;
//   if (&[this+0x1C] != &local) [this+0x1C] = 0 ;      // `lea ecx,[esp+8] ; cmp eax,ecx ; jz`: the local is the saved-ECX slot of this very frame, so the test is always true
//   [this+0x48] = 0x00424350(ECX = [[0x006A8C64]+0x98]) ;  [this+0x74] = a1 ;  [this+0x24] = 0xBF800000 ;  [this+0x6C] = [this+0x44] = [this+0x70] = 0 ;
//   p = a2 ; do { b = *p ; this[0x4C + (p - a2)] = b ; ++p ; } while (b != 0) ;          // `mov cl,[eax] ; mov [edx+eax],cl ; inc eax ; cmp cl,bl ; jnz`
//   [this+0x38] = [this+0x3C] = [this+0x40] = 0 ;  return p ;
//
// pad 0x0047B64C(4 bytes `lea esp,[esp]`, skipped: loop alignment filler, not reproduced). Global: g_pSysInterface 0x006A8C64 is read once (a pointer, unchecked as in the original).
// The callee's result is stored in full; it is not the final EAX (the loop overwrites EAX). Verified in the function lab (tests/lab/ZBoneAnim_Create.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"
#include "h2/mem.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall ZBoneAnim_Create(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    volatile uint32_t slot = 0;                                    // stands for the pushed-ECX slot the original compares against
    h2::wr<uint32_t>(self, 0x14, 0u);
    h2::wr<uint32_t>(self, 0, 0u);
    h2::wr<uint32_t>(self, 4, 0u);
    h2::wr<uint32_t>(self, 8, 0u);
    h2::wr<uint32_t>(self, 0x18, 0u);
    h2::wr<uint32_t>(self, 0xC, 0u);
    h2::wr<uint32_t>(self, 0x20, 0u);
    if ((uintptr_t)self + 0x1C != (uintptr_t)&slot) h2::wr<uint32_t>(self, 0x1C, 0u);
    void* sys = h2::gp(0x006A8C64);
    void* eng = h2::rdp(sys, 0x98);
    const uint32_t v = h2::callThis<uint32_t>(0x00424350, eng);
    h2::wr<uint32_t>(self, 0x48, v);
    h2::wr<uint32_t>(self, 0x74, a1);
    h2::wr<uint32_t>(self, 0x24, 0xBF800000u);
    h2::wr<uint32_t>(self, 0x6C, 0u);
    h2::wr<uint32_t>(self, 0x44, 0u);
    h2::wr<uint32_t>(self, 0x70, 0u);
    uint32_t p = a2;
    uint8_t b;
    do {
        b = h2::rd<uint8_t>((void*)(uintptr_t)p, 0);
        h2::wr<uint8_t>(self, 0x4C + (p - a2), b);
        ++p;
    } while (b != 0);
    h2::wr<uint32_t>(self, 0x38, 0u);
    h2::wr<uint32_t>(self, 0x3C, 0u);
    h2::wr<uint32_t>(self, 0x40, 0u);
    return p;
}

} // namespace h2::impl
