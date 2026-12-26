// CCutSequenceList_Load -- 0x00493860 -- CCutSequenceList::Load(ZLoadGame*) (cutsequence.cpp; vtable 0x0064BD88 slot 3, no direct caller): restore the list's state from a save game.
//
//   uint32_t __thiscall CCutSequenceList::Load(ZLoadGame* lg);       // RET 4; EAX = the result of the last call (0x0042C050 returns lg) with AL = 1
//
//   [this+8] &= ~0x40;
//   this->vf34(this->vf9());                                // slot 9 (+0x24) = 0x00422720 `lea eax,[ecx+0x34]` (the reader); slot 34 (+0x88) = LoadInit, RET 4
//   lg >> dword [this+0x9E/0xA2/0xA6/0xAA/0xAE/0xB2/0xB6];  // 0x0042BDE0 = ZLoadGame::operator>>(int*)  (__thiscall, RET 4)
//   lg >> bool  [this+0xC7/0xC8/0xC9/0xCA/0xC2/0xC3/0xC4/0xC5];   // 0x0042BE20 = operator>>(bool*)
//   lg >> dword [this+0x104/0x108/0x10C];
//   lg >> n;                                                // n = a local dword
//   twice (k = 0, 1):  lg->vf4(&p, n);                      // slot 4 (+0x10) of lg: hands out a pointer to n bytes of the save data (2 stack args)
//                      d = 0x004DFA10(n);                   // operator new (__cdecl, plain RET; ECX not read)
//                      [this+0xBA / 0xBE] = d;  memcpy(d, p, n)   // `rep movsd` of n/4 dwords, then `rep movsb` of n&3 bytes; n is re-read from the local for the 2nd round
//   lg >> dword [this+0x114]; lg >> dword [this+0x110];
//   lg >> REFTAB [this+0x11C]; lg >> REFTAB [this+0x138];    // 0x0042C010 (RET 4)
//   q = [0x006AC664]; q->vf3();                             // the cut-sequence queue (slot 3 = +0xC, no stack arg); re-read below
//   r = 0x0042C050(lg, [0x006AC664]);                       // operator>> (RET 4), returns lg in all of EAX (`mov eax,esi`)
//   return (r & 0xFFFFFF00) | 1;                            // `mov al,1`
//
// Stack: the original's frame is exactly the two locals n and p (sub esp,8). Every callee writes all of EAX (0x0042C050 ends in `mov eax,esi`), slot 9 (CCutSequenceList only,
// 0x00422720) writes EAX before it is pushed. Global: 0x006AC664 (pointer, read twice, unchecked). Verified in the function lab (tests/lab/CCutSequenceList_Load.cpp). Not hooked.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CCutSequenceList_Load(void* self, void* /*edx*/, void* lg) {
    uint8_t* const s = static_cast<uint8_t*>(self);
    h2::wr<uint32_t>(self, 0x8, h2::rd<uint32_t>(self, 0x8) & 0xFFFFFFBFu);
    h2::vcall<uint32_t>(self, 34, h2::vcall<uint32_t>(self, 9));

    static const uint16_t kDwords1[7] = {0x9E, 0xA2, 0xA6, 0xAA, 0xAE, 0xB2, 0xB6};
    static const uint16_t kBools[8] = {0xC7, 0xC8, 0xC9, 0xCA, 0xC2, 0xC3, 0xC4, 0xC5};
    static const uint16_t kDwords2[3] = {0x104, 0x108, 0x10C};
    for (uint16_t off : kDwords1) h2::callThis<uint32_t>(0x0042BDE0, lg, s + off);
    for (uint16_t off : kBools) h2::callThis<uint32_t>(0x0042BE20, lg, s + off);
    for (uint16_t off : kDwords2) h2::callThis<uint32_t>(0x0042BDE0, lg, s + off);

    uint32_t n = 0;
    uint8_t* src = nullptr;
    h2::callThis<uint32_t>(0x0042BDE0, lg, &n);
    for (int k = 0; k < 2; ++k) {
        h2::vcall<uint32_t>(lg, 4, &src, n);
        uint8_t* const d = h2::callCdecl<uint8_t*>(0x004DFA10, n);
        h2::wr<uint32_t>(self, k == 0 ? 0xBA : 0xBE, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(d)));
        std::memcpy(d, src, n);
    }

    h2::callThis<uint32_t>(0x0042BDE0, lg, s + 0x114);
    h2::callThis<uint32_t>(0x0042BDE0, lg, s + 0x110);
    h2::callThis<uint32_t>(0x0042C010, lg, s + 0x11C);
    h2::callThis<uint32_t>(0x0042C010, lg, s + 0x138);
    h2::vcall<uint32_t>(h2::gp(0x006AC664), 3);
    const uint32_t r = h2::callThis<uint32_t>(0x0042C050, lg, h2::gp(0x006AC664));
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
