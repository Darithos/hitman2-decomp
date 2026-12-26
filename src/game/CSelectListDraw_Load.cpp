// CSelectListDraw_Load -- 0x0055C8C0 -- selectlistdraw.cpp, CSelectListDraw::Load(ZLoadGame&): reads the select list's state back from a load-game stream `s`.
//
//   uint32_t __thiscall CSelectListDraw_Load(CSelectListDraw* this, ZLoadGame* s);   // RET 4
//
//   this[8] &= ~0x40;
//   0x0055B230(this, this->vf9());        (vf9 = +0x24 on own this, no stack argument: the DBREAD of the list; 0x0055B230 = ReadInput, thiscall RET 4)
//   s >> this[0x72]; s >> this[0x76];     (0x0042BDE0: thiscall RET 4 on `s`, read a dword into the pointed dword; every reader below is thiscall RET 4 on `s`)
//   for (i = 0; i < (int)this[0x275A] /*re-read each pass*/; ++i) {
//       s >> tmp;  this[0x7E + 4 * i] = 0x00424330(engine, tmp);   (GeomRefToPtr: thiscall RET 4 on [g_pSysInterface+0x98], re-read each pass)
//       0x0042BEA0(s, this + 0x26EE + 12 * i);                     (read a 12-byte vector)
//   }
//   this[0x96] = 0;
//   s >> this[0x26A2], [0x26A6], [0x26AA], [0x26AE], [0x26B2], [0x26B6], [0x26BE], [0x26C2], [0x26CE];
//   0x0042BEA0(s, this + 0x272A / 0x2736 / 0x2742 / 0x274E);  0x0042BE20(s, this + 0x2768 .. 0x276F) (read a byte);
//   s >> this[0x26C6], [0x26CA], [0x26BA];
//   return AL = 1;
//
// tmp is the original's `push ecx` frame slot: it starts as the entry ECX (= this) and keeps the previous pass's value when the reader does not write it; the
// local here starts as `this` for the same reason. The loop counter lives in the original's own argument slot ([esp+0x14] = 0: writes own arg slot); a local here.
// EAX AT THE RET: `mov al,1` after the last 0x0042BDE0 call: bits 8..31 are that call's EAX (0x0042BDE0 ends `mov eax,esi ; pop esi ; ret 4`: always all of
// EAX, = s). vf9's result is pushed as an argument: the call goes through a naked preload thunk (CSelectListDraw_Load_CallEax0) that enters it with
// EAX = this's vtable pointer as the original does (`mov eax,[esi] ; ... ; call [eax+0x24]`), so a callee that leaves EAX alone passes the same value on.
// Verified in the function lab (tests/lab/CSelectListDraw_Load.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// __stdcall(fn, ecx, eax): mov ecx,ecxv ; mov eax,eaxIn ; call fn  -- a __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall CSelectListDraw_Load_CallEax0(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall CSelectListDraw_Load(void* self, void* /*edx*/, void* s) {
    uint8_t* const t = static_cast<uint8_t*>(self);
    const uint32_t flags = h2::rd<uint32_t>(t, 8) & ~0x40u;
    const uint32_t vt = h2::rd<uint32_t>(t, 0);
    h2::wr<uint32_t>(t, 8, flags);
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(vt)), 9 * 4);
    const uint32_t reader = CSelectListDraw_Load_CallEax0(fn, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), vt);
    h2::callThis<uint32_t>(0x0055B230, self, reader);
    h2::callThis<uint32_t>(0x0042BDE0, s, t + 0x72);
    h2::callThis<uint32_t>(0x0042BDE0, s, t + 0x76);
    uint32_t tmp = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    if (h2::rd<int32_t>(t, 0x275A) > 0) {
        int32_t i = 0;
        do {
            h2::callThis<uint32_t>(0x0042BDE0, s, &tmp);
            const uint32_t ref = tmp;
            void* engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
            h2::wr<uint32_t>(t, 0x7E + 4 * i, h2::callThis<uint32_t>(0x00424330, engine, ref));
            h2::callThis<uint32_t>(0x0042BEA0, s, t + 0x26EE + 12 * i);
            ++i;
        } while (i < h2::rd<int32_t>(t, 0x275A));
    }
    h2::wr<uint32_t>(t, 0x96, 0);
    static const uint16_t kDwords[] = {0x26A2, 0x26A6, 0x26AA, 0x26AE, 0x26B2, 0x26B6, 0x26BE, 0x26C2, 0x26CE};
    for (uint16_t off : kDwords) h2::callThis<uint32_t>(0x0042BDE0, s, t + off);
    static const uint16_t kVecs[] = {0x272A, 0x2736, 0x2742, 0x274E};
    for (uint16_t off : kVecs) h2::callThis<uint32_t>(0x0042BEA0, s, t + off);
    for (uint32_t k = 0; k < 8; ++k) h2::callThis<uint32_t>(0x0042BE20, s, t + 0x2768 + k);
    h2::callThis<uint32_t>(0x0042BDE0, s, t + 0x26C6);
    h2::callThis<uint32_t>(0x0042BDE0, s, t + 0x26CA);
    const uint32_t r = h2::callThis<uint32_t>(0x0042BDE0, s, t + 0x26BA);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
