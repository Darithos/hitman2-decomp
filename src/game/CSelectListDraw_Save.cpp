// CSelectListDraw_Save -- 0x0055C6D0 -- selectlistdraw.cpp, CSelectListDraw::Save(ZSaveGame&): writes the select list's state into a save-game stream `s`.
//
//   uint32_t __thiscall CSelectListDraw_Save(CSelectListDraw* this, ZSaveGame* s);   // RET 4
//
//   v = this[0x72]; this[8] &= ~0x40;
//   s << v (0x0042BDC0: thiscall RET 4, write a dword; every writer below is thiscall RET 4 on `s` and returns `s`);  s << this[0x76];
//   for (i = 0; i < (int)this[0x275A] /*re-read each pass*/; ++i) {
//       s << 0x00424310(engine, this[0x7E + 4 * i]);           (GeomPtrToRef: thiscall RET 4 on [g_pSysInterface+0x98], both re-read each pass)
//       0x0042BE80(s, this + 0x26EE + 12 * i);                 (write a 12-byte vector)
//   }
//   s << this[0x26A2], [0x26A6], [0x26AA], [0x26AE], [0x26B2], [0x26B6], [0x26BE], [0x26C2], [0x26CE];
//   0x0042BE80(s, this + 0x272A / 0x2736 / 0x2742 / 0x274E);
//   0x0042BE00(s, byte this[0x2768 .. 0x276F]) (write a byte; the byte is pushed zero-extended);
//   s << this[0x26C6], [0x26CA], [0x26BA];
//   return AL = 1;
//
// EAX AT THE RET: `mov al,1` after the last 0x0042BDC0 call: bits 8..31 are that call's EAX (0x0042BDC0 ends `mov eax,esi ; pop esi ; ret 4`: it always
// writes all of EAX, = s). The loop pointer this+0x26EE+12*i is kept by the original in its own argument slot ([esp+0x14], writes own arg slot); a local here.
// Verified in the function lab (tests/lab/CSelectListDraw_Save.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CSelectListDraw_Save(void* self, void* /*edx*/, void* s) {
    uint8_t* const t = static_cast<uint8_t*>(self);
    const uint32_t v72 = h2::rd<uint32_t>(t, 0x72);
    h2::wr<uint32_t>(t, 8, h2::rd<uint32_t>(t, 8) & ~0x40u);
    h2::callThis<uint32_t>(0x0042BDC0, s, v72);
    h2::callThis<uint32_t>(0x0042BDC0, s, h2::rd<uint32_t>(t, 0x76));
    if (h2::rd<int32_t>(t, 0x275A) > 0) {
        int32_t i = 0;
        do {
            const uint32_t geom = h2::rd<uint32_t>(t, 0x7E + 4 * i);
            void* engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
            h2::callThis<uint32_t>(0x0042BDC0, s, h2::callThis<uint32_t>(0x00424310, engine, geom));
            h2::callThis<uint32_t>(0x0042BE80, s, t + 0x26EE + 12 * i);
            ++i;
        } while (i < h2::rd<int32_t>(t, 0x275A));
    }
    static const uint16_t kDwords[] = {0x26A2, 0x26A6, 0x26AA, 0x26AE, 0x26B2, 0x26B6, 0x26BE, 0x26C2, 0x26CE};
    for (uint16_t off : kDwords) h2::callThis<uint32_t>(0x0042BDC0, s, h2::rd<uint32_t>(t, off));
    static const uint16_t kVecs[] = {0x272A, 0x2736, 0x2742, 0x274E};
    for (uint16_t off : kVecs) h2::callThis<uint32_t>(0x0042BE80, s, t + off);
    for (uint32_t k = 0; k < 8; ++k) h2::callThis<uint32_t>(0x0042BE00, s, static_cast<uint32_t>(h2::rd<uint8_t>(t, 0x2768 + k)));
    h2::callThis<uint32_t>(0x0042BDC0, s, h2::rd<uint32_t>(t, 0x26C6));
    h2::callThis<uint32_t>(0x0042BDC0, s, h2::rd<uint32_t>(t, 0x26CA));
    const uint32_t r = h2::callThis<uint32_t>(0x0042BDC0, s, h2::rd<uint32_t>(t, 0x26BA));
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
