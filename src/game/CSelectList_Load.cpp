// CSelectList_Load -- 0x0055AC20 -- selectlist.cpp: read a select list back from a save stream (the counterpart of CSelectList_Save 0x0055AA90). Clears bit 6 of this[8];
// 0x00559100(this, this->vf9()) (+0x24, no argument; thiscall RET 4: ReadInput in Ghidra); reads the dwords this[0x72], [0x76], [0x82], [0x7A], [0xCE], [0xD2], [0xD6], [0xDA], [0xDE], [0xE2]
// with 0x0042BDE0 (stream >> uint32&, thiscall RET 4) and the bytes this[0x12A], [0x12B], [0x12C], [0x12D], [0x12E], [0x130] with 0x0042BE20 (stream >> uint8&, thiscall RET 4); for
// i < this[0x106] (signed, re-read after every element): stream >> tmp; ((uint32_t*)(this+0x86))[i] = 0x00424330([g_pSysInterface+0x98], tmp) (id -> handle, thiscall RET 4); list =
// this+0x9E (an embedded object): list->vf3() (+0xC, no argument: clear); stream >> cnt; for k < cnt (signed): stream->vf6(rec, 0x48) (+0x18, two arguments: Read(buffer, 0x48));
// p = list->vf32(0, 0, rec[0x44]) (+0x80, three arguments: add an element, returns a pointer 4 bytes into it); the 0x48-byte record is copied to p - 4 (`rep movsd`, 0x12 dwords).
// Returns true in AL.
//
//   uint32_t __thiscall CSelectList_Load(void* this, void* stream);   // RET 4; the original keeps its loop counter in its own argument slot (writes own arg slot)
//   EAX AT THE RET: `mov al,1` over the element count cnt (cnt <= 0: `mov eax,[esp+0x10]`; else the loop counter, which ends equal to cnt): (cnt & 0xFFFFFF00) | 1.
//
// Readable C++ (loops as loops; the `rep movsd` as a memcpy of 0x48 bytes from the frame record). The frame is one 0x50-byte array laid out like the original's (cnt at +0, tmp at +4, the
// record at +8: rule R2, the stream callees get pointers into it). receiver unknown slots 9 / 3 / 6 / 32 (pops 0 / 0 / 2 / 3, from the original's stack balance and 0x0042BDE0's own
// `call [eax+0x18]` with two pushes). Globals: 0x006A8C64 (pointer) read once per element.
// Verified in the function lab (tests/lab/CSelectList_Load.cpp). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
void CSelectList_Load_Get32(void* stream, void* dst) { h2::callThis<uint32_t>(0x0042BDE0, stream, dst); }
void CSelectList_Load_Get8(void* stream, void* dst) { h2::callThis<uint32_t>(0x0042BE20, stream, dst); }
} // namespace

uint32_t __fastcall CSelectList_Load(void* self, void* /*edx*/, void* stream) {
    uint8_t* const s = static_cast<uint8_t*>(self);
    alignas(4) uint8_t frame[0x50];                  // +0 cnt, +4 tmp, +8 the 0x48-byte record (the original's [esp+0x10] .. [esp+0x60))
    h2::wr<uint32_t>(self, 0x8, h2::rd<uint32_t>(self, 0x8) & ~0x40u);
    h2::callThis<uint32_t>(0x00559100, self, h2::vcall<uint32_t>(self, 9));
    static const uint32_t kDwords[] = {0x72, 0x76, 0x82, 0x7A, 0xCE, 0xD2, 0xD6, 0xDA, 0xDE, 0xE2};
    for (uint32_t off : kDwords) CSelectList_Load_Get32(stream, s + off);
    static const uint32_t kBytes[] = {0x12A, 0x12B, 0x12C, 0x12D, 0x12E, 0x130};
    for (uint32_t off : kBytes) CSelectList_Load_Get8(stream, s + off);
    for (int i = 0; i < h2::rd<int32_t>(self, 0x106); ++i) {
        CSelectList_Load_Get32(stream, frame + 4);
        const uint32_t id = h2::rd<uint32_t>(frame, 4);
        void* engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
        h2::wr<uint32_t>(self, 0x86 + 4 * i, h2::callThis<uint32_t>(0x00424330, engine, id));
    }
    void* list = s + 0x9E;
    h2::vcall<uint32_t>(list, 3);
    CSelectList_Load_Get32(stream, frame);
    int32_t k = 0;
    for (; k < h2::rd<int32_t>(frame, 0); ++k) {
        h2::vcall<uint32_t>(stream, 6, (void*)(frame + 8), 0x48u);
        uint8_t* p = h2::vcall<uint8_t*>(list, 32, 0u, 0u, h2::rd<uint32_t>(frame, 8 + 0x44));
        std::memcpy(p - 4, frame + 8, 0x48);
    }
    const uint32_t eax = (k > 0) ? (uint32_t)k : h2::rd<uint32_t>(frame, 0);
    return (eax & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
