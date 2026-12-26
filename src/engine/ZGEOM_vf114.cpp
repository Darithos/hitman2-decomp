// ZGEOM vtable slot 114 -- 0x0043C5F0 -- "get the base name of a path": ask the object for a path string (vtable slot 112 writes it into a local ZString), look for the last '/' (and,
// when there is one, for the last '\\' too) and copy the part behind the separator -- or the whole string when there is no '/' -- into the caller's ZString.
//
//   uint32_t __thiscall ZGEOM_vf114(ZGEOM* this, ZString* out, uint32_t a1);        // RET 8; EAX = out (ESI on every path)
//
//   ZString sa, sb, sc;                      // three 0x80-byte locals: the original's `sub esp,0x184` = 4 (try level) + 0x180 (sa at +0x08, sb at +0x88, sc at +0x108 of that frame)
//   0x005B2900(sa);                          // ZString ctor, __thiscall, no args
//   this.vf112(&sa, a1);                     // vtable +0x1C0, __thiscall, TWO stack args (RET 8), result ignored
//   e = strrchr(c_str(sa), '/');             // c_str = 0x005B3060 (`mov eax,[ecx]; ret`), strrchr = 0x005A0E90 (cdecl; two stack args)
//   if (e) {
//       *e = 0;
//       e2 = strrchr(c_str(sa), '\\');       // the NUL written above ends the searched string
//       *e = '/';
//       0x005B2900(sc);
//       0x005B2980(sb, (e2 ? e2 : e) + 1);   // ZString(const char*) (RET 4)
//       0x005B2B60(sc, &sb);                 // ZString::operator= (RET 4)
//       0x005B28D0(sb);                      // ZString dtor
//       0x005B2A60(out, &sc);                // ZString::operator= on the caller's string (RET 4)
//       0x005B28D0(sc);   0x005B28D0(sa);
//   } else {
//       0x005B2A60(out, &sa);   0x005B28D0(sa);
//   }
//   return out;
//
// Callee EAX: no callee result reaches EAX at the RET (it is `mov eax,esi` with ESI = out); strrchr/c_str/ctor write all of EAX anyway. Every other result is ignored.
// R2: the three strings are 0x80 bytes each (the callees write the whole object). The MSVC 6 C++ exception frame (push -1 / handler / fs:[0]) is NOT reproduced (not observable).
// Verified in the function lab (tests/lab/ZGEOM_vf114.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline void* P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
}

uint32_t __fastcall ZGEOM_vf114(void* self, void* /*edx*/, uint32_t out, uint32_t a1) {
    uint8_t frame[0x180];                                   // sa = frame[0..0x80), sb = frame[0x80..0x100), sc = frame[0x100..0x180)
    uint8_t* const sa = frame;
    uint8_t* const sb = frame + 0x80;
    uint8_t* const sc = frame + 0x100;

    h2::callThis<uint32_t>(0x005B2900, sa);
    h2::vcall<uint32_t>(self, 112, A(sa), a1);
    const uint32_t s = h2::callThis<uint32_t>(0x005B3060, sa);
    uint32_t e = h2::callCdecl<uint32_t>(0x005A0E90, s, 0x2Fu);
    if (e == 0u) {
        h2::callThis<uint32_t>(0x005B2A60, P(out), A(sa));
        h2::callThis<uint32_t>(0x005B28D0, sa);
        return out;
    }
    h2::wr<uint8_t>(P(e), 0, 0u);
    const uint32_t s2 = h2::callThis<uint32_t>(0x005B3060, sa);
    const uint32_t e2 = h2::callCdecl<uint32_t>(0x005A0E90, s2, 0x5Cu);
    h2::wr<uint8_t>(P(e), 0, 0x2Fu);
    h2::callThis<uint32_t>(0x005B2900, sc);
    if (e2 != 0u) {
        h2::callThis<uint32_t>(0x005B2980, sb, e2 + 1u);
    } else {
        h2::callThis<uint32_t>(0x005B2980, sb, e + 1u);
    }
    h2::callThis<uint32_t>(0x005B2B60, sc, A(sb));
    h2::callThis<uint32_t>(0x005B28D0, sb);
    h2::callThis<uint32_t>(0x005B2A60, P(out), A(sc));
    h2::callThis<uint32_t>(0x005B28D0, sc);
    h2::callThis<uint32_t>(0x005B28D0, sa);
    return out;
}

} // namespace h2::impl
