// ZEngineDataBase::CalcCacheFileName -- 0x0041D0F0 -- build the name of a cache file from the path stored at this+0xBB7 and return it in the caller-supplied MYSTR *out* object.
//
//   MYSTR* __thiscall ZEngineDataBase_CalcCacheFileName(ZEngineDataBase* this, MYSTR* out /*a1*/, const char* ext /*a2, may be null*/);     // RET 8; EAX = a1 on EVERY path
//
//   S1 = MYSTR(this+0xBB7);                                         // 0x005B2A60 (thiscall, 1 arg)
//   p = 0x005A0E90(S1.c_str(), '\\');  if (!p) p = S1.c_str();      // 0x005B3060 = c_str (thiscall, no args); 0x005A0E90 (cdecl, 2 args)
//   if (strlen(S1.c_str()) != 0 && 0x005A0ED0(p, '.') == 0) {       // inline `repne scasb` strlen; 0x005A0ED0 (cdecl, 2 args)
//       T1 = MYSTR(".../" at 0x0068453C);  S1 += T1;  ~T1           // 0x005B2980 (thiscall, 1 arg), 0x005B2C70 (thiscall, 1 arg: &T1), 0x005B28D0 (thiscall dtor)
//   }
//   if (0x005B2150(ECX = S1.c_str(), EDX = 0x0068453C) != 0) {      // __fastcall-like, RET 0
//       if (0x005B2150(S1.c_str(), 0x00684534) != 0) { out = MYSTR(0x006A537C); done }
//       q = 0x005A0E90(S1.c_str(), '\\');
//       if (!q) { out = MYSTR(0x006A537C); done }
//       T2 = MYSTR(q + 1);  *q = 0;  T1 = MYSTR(0x0068452C);  S1 += T1; ~T1;  S1 += T2; ~T2;
//   }
//   if (ext) { e = 0x005A0E90(S1.c_str(), '.'); *(uint16*)(e+1) = *(uint16*)ext; *(uint8*)(e+3) = ext[2]; }       // e must be non-null (the original writes through it)
//   out = MYSTR(S1);  (0x005B2A60 copy)  ; ~S1 (0x005B28D0)
//   return out;
//
// FRAME (R2): the original reserves 0x184 bytes of locals, the three MYSTR objects live at frame offsets S1 = 0, T1 = 0x80, T2 = 0x100 (E-0x18C / E-0x10C / E-0x8C); `frame[0x180]` has
// the same layout. The SEH frame / state variable and the dead store [E-0x190] are not reproduced (unobservable).
// UNCHECKED by the lab: the calling conventions of the MYSTR methods are taken from .calls.txt (RET 4 for 0x5B2A60/0x5B2980/0x5B2C70), 0x005A0E90 / 0x005A0ED0 are cdecl (the caller does
// `add esp,8`), 0x005B2150 takes ECX/EDX and has no stack args. Verified in the function lab (tests/lab/ZEngineDataBase_CalcCacheFileName.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline void* P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline uint32_t CStr(void* s) { return h2::callThis<uint32_t>(0x005B3060, s); }
inline uint32_t Cmp(uint32_t str, uint32_t lit) { return reinterpret_cast<uint32_t(__fastcall*)(uint32_t, uint32_t)>(h2::resolveCall(0x005B2150))(str, lit); }
} // namespace

uint32_t __fastcall ZEngineDataBase_CalcCacheFileName(void* self, void* /*edx*/, void* out, const void* ext) {
    uint8_t frame[0x180];
    void* const S1 = frame;
    void* const T1 = frame + 0x80;
    void* const T2 = frame + 0x100;
    h2::callThis<uint32_t>(0x005B2A60, S1, A(self) + 0xBB7u);
    uint32_t esi = h2::callCdecl<uint32_t>(0x005A0E90, CStr(S1), 0x5Cu);
    if (esi == 0) esi = CStr(S1);
    {
        const uint8_t* e = static_cast<const uint8_t*>(P(CStr(S1)));
        uint32_t len = 0;
        while (e[len] != 0) ++len;
        if (len != 0) {
            if (h2::callCdecl<uint32_t>(0x005A0ED0, esi, 0x2Eu) == 0) {
                h2::callThis<uint32_t>(0x005B2980, T1, 0x0068453Cu);
                h2::callThis<uint32_t>(0x005B2C70, S1, A(T1));
                h2::callThis<uint32_t>(0x005B28D0, T1);
            }
        }
    }
    if (Cmp(CStr(S1), 0x0068453Cu) != 0) {
        if (Cmp(CStr(S1), 0x00684534u) != 0) {
            h2::callThis<uint32_t>(0x005B2980, out, A(h2::gaddr(0x006A537C)));
            h2::callThis<uint32_t>(0x005B28D0, S1);
            return A(out);
        }
        const uint32_t q = h2::callCdecl<uint32_t>(0x005A0E90, CStr(S1), 0x5Cu);
        if (q == 0) {
            h2::callThis<uint32_t>(0x005B2980, out, A(h2::gaddr(0x006A537C)));
            h2::callThis<uint32_t>(0x005B28D0, S1);
            return A(out);
        }
        h2::callThis<uint32_t>(0x005B2980, T2, q + 1u);
        h2::wr<uint8_t>(P(q), 0, 0);
        h2::callThis<uint32_t>(0x005B2980, T1, 0x0068452Cu);
        h2::callThis<uint32_t>(0x005B2C70, S1, A(T1));
        h2::callThis<uint32_t>(0x005B28D0, T1);
        h2::callThis<uint32_t>(0x005B2C70, S1, A(T2));
        h2::callThis<uint32_t>(0x005B28D0, T2);
    }
    if (ext != nullptr) {
        uint32_t e = h2::callCdecl<uint32_t>(0x005A0E90, CStr(S1), 0x2Eu);
        const uint16_t cx = h2::rd<uint16_t>(ext, 0);
        e += 1;
        h2::wr<uint16_t>(P(e), 0, cx);
        const uint8_t dl = h2::rd<uint8_t>(ext, 2);
        h2::wr<uint8_t>(P(e), 2, dl);
    }
    h2::callThis<uint32_t>(0x005B2A60, out, A(S1));
    h2::callThis<uint32_t>(0x005B28D0, S1);
    return A(out);
}

} // namespace h2::impl
