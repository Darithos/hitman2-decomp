// FUN_004d7310 -- 0x004D7310 (penetrate.cpp) -- reader ("Load") of a penetrate object from a packed script stream: reads five values, derives a flag and registers a ZMsg.
//
//   uint32_t __thiscall FUN_004d7310(void* this, uint32_t a1 /* unused */, void* stream);   // RET 8; EAX = the result of 0x004206E0 (all of EAX)
//
//   this[0x73] = 0x005C1430(stream);                    // dword (unaligned) ; all stream readers are __thiscall on the stream, no stack argument, plain RET
//   this[0x7D] = (uint16_t)0x005C1530(stream);          // word (`mov ax,..` result)
//   this[0x77] = 0x005C1430(stream);                    // dword (unaligned)
//   this[0x80] = (0x005C1330(stream) != 0);             // `test eax,eax ; setnz al ; mov [esi+0x80],al`
//   this[0x72] = (this[0x77] != 0);                     // this[0x77] is RE-READ from memory (original: mov eax,[esi+0x77])
//   eng = [g_pSysInterface]->0x98;                      // read once, unchecked
//   r = 0x004206E0(eng, 0x00686740, 0, 0x0068BA6C, 0x2D);   // RegisterZMsg: __thiscall, RET 0x10 (pushed 0x2D, 0x68BA6C, 0, 0x686740); SEH function (`mov eax,fs:[0]` first): a plain call is exact
//   this[0x7B] = (uint16_t)r;  return r;
//   The first stack argument is never read; the second is the stream (ECX for the five reads). The readers write all of EAX (5C1430/5C1330: `mov eax,edx`) or AX (5C1530: stored as a word only).
// Globals: g_pSysInterface 0x006A8C64 (pointer, read once). Address-of: 0x00686740, 0x0068BA6C.
// Verified in tests/lab/FUN_004d7310.cpp.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004d7310(void* self, void* /*edx*/, uint32_t /*a1*/, void* stream) {
    h2::wr<uint32_t>(self, 0x73, h2::callThis<uint32_t>(0x005C1430, stream));
    h2::wr<uint16_t>(self, 0x7D, static_cast<uint16_t>(h2::callThis<uint32_t>(0x005C1530, stream)));
    h2::wr<uint32_t>(self, 0x77, h2::callThis<uint32_t>(0x005C1430, stream));
    const uint32_t z = h2::callThis<uint32_t>(0x005C1330, stream);
    h2::wr<uint8_t>(self, 0x80, static_cast<uint8_t>(z != 0u));
    h2::wr<uint8_t>(self, 0x72, h2::rd<uint32_t>(self, 0x77) != 0u ? 1u : 0u);
    void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r = h2::callThis<uint32_t>(0x004206E0, eng, reinterpret_cast<uint32_t>(h2::gaddr(0x00686740)), 0u, reinterpret_cast<uint32_t>(h2::gaddr(0x0068BA6C)), 0x2Du);
    h2::wr<uint16_t>(self, 0x7B, static_cast<uint16_t>(r));
    return r;
}

} // namespace h2::impl
