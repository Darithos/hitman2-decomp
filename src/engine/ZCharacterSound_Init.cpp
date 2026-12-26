// ZCharacterSound_Init -- 0x004A9620 -- ZCharacterSound::Init (soundcontrol.cpp): reads five values from the script/property reader given as the second stack argument (three ints, two floats)
// into this+0x72..0x86 and copies the system interface's time value into this+0x7E.
//
//   uint32_t __thiscall ZCharacterSound_Init(ZCharacterSound* this, uint32_t unused, ZPropReader* reader);        // RET 8: two stack arguments, the FIRST is never read
//
//   this[0x72] = 0x005C1330(reader);   // operator>>(int):   __thiscall, ECX = reader, no stack argument, plain RET, result in EAX
//   this[0x76] = 0x005C1330(reader);
//   this[0x7A] = (float)0x005C1240(reader);   // operator float: __thiscall, no stack argument, the value comes back in ST0; `fstp dword ptr [esi+0x7A]`
//   this[0x82] = (float)0x005C1240(reader);
//   this[0x86] = 0x005C1330(reader);
//   p = this + 0x7E;  q = [0x006A8C64] + 0x38;                    // g_pSysInterface read once, after the last call
//   if (p != q) *(uint32*)p = *(uint32*)q;                        // copy of [sys+0x38]
//   return q;                                                     // EAX = sys + 0x38, the ADDRESS (`add eax,0x38`), written by the last EAX-producing instruction on every path
// x87: the float results are left in ST0 by the callee (a lab mock returns a random float there) and stored with FSTP to a 32-bit float, which is exactly what `callThis<float>` + a float store compile
// to; a NaN / signalling pattern is stored bit-identically by both. The callees' own x87 code is not run (mocked). Alias p == q (this+0x7E == sys+0x38) skips the copy; driven in the lab.
// The first stack argument is unused (the caller passes it but the body never touches it).
// Callers: none direct (vtable slot only). Verified in the function lab (tests/lab/ZCharacterSound_Init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZCharacterSound_Init(void* self, void* /*edx*/, uint32_t /*unusedArg*/, void* reader) {
    h2::wr<uint32_t>(self, 0x72, h2::callThis<uint32_t>(0x005C1330, reader));
    h2::wr<uint32_t>(self, 0x76, h2::callThis<uint32_t>(0x005C1330, reader));
    const float f1 = h2::callThis<float>(0x005C1240, reader);
    h2::wr<float>(self, 0x7A, f1);
    const float f2 = h2::callThis<float>(0x005C1240, reader);
    h2::wr<float>(self, 0x82, f2);
    h2::wr<uint32_t>(self, 0x86, h2::callThis<uint32_t>(0x005C1330, reader));
    uint8_t* const p = static_cast<uint8_t*>(self) + 0x7E;
    const uint32_t q = h2::g<uint32_t>(0x006A8C64) + 0x38;
    if (reinterpret_cast<uintptr_t>(p) != static_cast<uintptr_t>(q))
        h2::wr<uint32_t>(p, 0, h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(q)), 0));
    return q;
}

} // namespace h2::impl
