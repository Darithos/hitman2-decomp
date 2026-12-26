// ZBoneModifyBase_GetAttachedBaseGeomBoneId -- 0x006144F0 -- zbonemodifybase.cpp: look a bone key up in the table of 0x38-byte bone records at this+0x61 and return the dword at +0x65 of the match.
//
//   uint32_t __thiscall ZBoneModifyBase_GetAttachedBaseGeomBoneId(void* this, uint32_t id);   // RET 4
//
//   engine = [[[0x006643D8]] + 0x98];                          // 0x006643D8 (.rdata) holds the ADDRESS of g_pSysInterface (0x006A8C64)
//   key = FN(engine, id);                                      // `call [0x00664418]` : a function pointer in .rdata (0x00424300), __thiscall, ONE stack argument (RET 4), ECX = engine
//   n = [this+0x221] (UNALIGNED dword);
//   for (i = 0; i != n; ++i) if ([this + 0x61 + 0x38*i] == key) return [this + 0x65 + 0x38*i];     // loop ends on i == n (unsigned compare of equality)
//   return 0;                                                 // `xor eax,eax` (also for n == 0)
// pad 0061451C (4 bytes `lea esp,[esp]`, loop alignment) is not reproduced.
// The lab patches the .rdata function-pointer dword with a logging mock of the same convention. Verified in tests/lab/ZBoneModifyBase_GetAttachedBaseGeomBoneId.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall ZBoneModifyBase_GetAttachedBaseGeomBoneId(void* self, void* /*edx*/, uint32_t id) {
    typedef uint32_t(__thiscall * KeyFn)(void*, uint32_t);
    void* const sys = h2::gp(h2::g<uint32_t>(0x006643D8));
    void* const engine = h2::rdp(sys, 0x98);
    const uint32_t key = reinterpret_cast<KeyFn>(static_cast<uintptr_t>(h2::g<uint32_t>(0x00664418)))(engine, id);
    const uint32_t n = h2::rd<uint32_t>(self, 0x221);
    for (uint32_t i = 0; i != n; ++i) {
        if (h2::rd<uint32_t>(self, 0x61 + 0x38u * i) == key) return h2::rd<uint32_t>(self, 0x65 + 0x38u * i);
    }
    return 0;
}

} // namespace h2::impl
