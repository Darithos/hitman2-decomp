// CMapObject_Init -- 0x00542C60 (ingamemap.cpp; vtable-only, no direct caller found) -- read two values out of a packed script stream, store them in the map object and register the "ZMsg" 0x76.
//
//   uint32_t __thiscall CMapObject_Init(void* this, uint32_t a1 /* unused */, void* stream);   // RET 8; EAX = the result of 0x004206E0 (all of EAX)
//
//   *(uint32_t*)(this + 0x72) = 0x005C1630(stream);                 // __thiscall (ECX = stream), no stack argument, writes all of EAX on every path (mov eax,ebx); unaligned dword store
//   *(uint8_t*)(this + 0x76) = (0x005C1430(stream) != 0);           // __thiscall, no stack argument, writes all of EAX (mov eax,edx); `test eax,eax ; setnz al ; mov [esi+0x76],al`
//   eng = [g_pSysInterface]->0x98;                                  // read once, unchecked
//   r = 0x004206E0(eng, 0x00691D04, 0, 0x00691CD4, 0x76);           // RegisterZMsg: __thiscall, RET 0x10 (four stack arguments, pushed 0x76, 0x691CD4, 0, 0x691D04)
//   g_word_006B01EC = (uint16_t)r;                                  // `mov [0x006B01EC],ax`: 2 bytes
//   return r;                                                       // EAX is the callee's result untouched
//
// Callee-EAX: 0x004206E0 is an SEH function whose first instruction is `mov eax,fs:[0]`, so the caller's EAX never reaches its ret (it ends `mov ax,bx` / results of its own calls):
// a plain call is exact. 0x005C1630 and 0x005C1430 end `mov eax,ebx` / `mov eax,edx` on every path.
// Globals: g_pSysInterface 0x006A8C64 (pointer, read once), 0x006B01EC (word, written). Address-of: 0x00691D04, 0x00691CD4 (immediates into .data, passed to the callee).
// Verified in the function lab (tests/lab/CMapObject_Init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CMapObject_Init(void* self, void* /*edx*/, uint32_t /*a1*/, void* stream) {
    h2::wr<uint32_t>(self, 0x72, h2::callThis<uint32_t>(0x005C1630, stream));
    const uint32_t v = h2::callThis<uint32_t>(0x005C1430, stream);
    h2::wr<uint8_t>(self, 0x76, static_cast<uint8_t>(v != 0u));
    void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r = h2::callThis<uint32_t>(0x004206E0, eng, reinterpret_cast<uint32_t>(h2::gaddr(0x00691D04)), 0u, reinterpret_cast<uint32_t>(h2::gaddr(0x00691CD4)), 0x76u);
    h2::gset<uint16_t>(0x006B01EC, static_cast<uint16_t>(r));
    return r;
}

} // namespace h2::impl
