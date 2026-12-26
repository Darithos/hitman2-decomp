// CDoorBase_Save -- 0x004CE0F0 -- doors.cpp: CDoorBase::Save(stream): writes the door's state into the save stream.
//   bytes (0x0042BE00, zero-extended): [+0x260] [+0x261] [+0x2C] [+0x263] [+0x262];  0x0042BF00([+0x4E]);  byte [+0x265];
//   dwords (0x0042BDC0): [+0x39] [+0x3D] [+0x53] [+0x57] [+0x1F7] [+0x1FB] [+0x1FF] [+0x203] [+0x207] [+0x5B] [+0x5F] [+0x63] [+0x49];
//   r = this->vf2()->vf58(0x00680E38); if (r) { [+0x2D] = r->vf34(0, 0, 2, 0); if ([+0x2D] == 0) [+0x2D] = r->vf34(0, 0, 3, 0); }
//   if (byte [+0x263] == 0 && [+0x2D] == 0) { h = g_pInt3Handler (0x006A8C88); if (h) h(); else INT3; }
//   list [+0x67] (re-read before every use): null -> write 0; else write its count (vf5), then every element (vf18 = first, vf20 = next; the iterator ends the loop);
//   embedded list this+0x6B: write its count (vf5), then for every entry e (vf18 = first, vf21 = next entry or 0): write e[0], then e[1]->vf1(stream) (the object saves itself).
//
//   uint32_t __thiscall CDoorBase_Save(CDoorBase* this, ZStream* stream);   // RET 4
//   EAX at the RET: `mov al,1` on an EAX that is 0 on every reachable path (the last test of the vf21 result) = 1 in full. The only other way to the epilogue, the
//   `test esi,esi ; jz` on this+0x6B, is never taken for a real object (the compiler drops it here: same result for every reachable input).
//
// Calls: 0x0042BE00 / 0x0042BF00 / 0x0042BDC0 are __thiscall(stream, one dword) RET 4. Virtual slots (slot = byte offset / 4; no vtable is stored by this function,
// receivers: this (CDoorBase family: slot 2), the object it returns (slot 58), r (slot 34, 4 args), the list [+0x67] (slots 5, 18, 20), the embedded list this+0x6B
// (slots 5, 18, 21), each entry's object (slot 1, 1 arg). The null-handler (0x006A8C88) is a `void(*)()` that reads no register (as in CBar_dtor_CBar).
// Global: 0x006A8C88 (read once, only on the handler path). Address 0x00680E38 is passed to vf58.
// Pad: 0x004CE2FD (3 bytes `lea ecx,[ecx]`, executed in the original; not reproduced). Size 576 (queue). Verified in tests/lab/CDoorBase_Save.cpp. Not hooked into the game.
#include <cstdint>
#include <intrin.h>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall CDoorBase_Save(void* self, void* /*edx*/, void* stream) {
    constexpr uintptr_t kWriteByte = 0x0042BE00, kWriteF00 = 0x0042BF00, kWriteDword = 0x0042BDC0;
    auto byteAt = [&](int off) { return static_cast<uint32_t>(h2::rd<uint8_t>(self, off)); };
    h2::callThis<uint32_t>(kWriteByte, stream, byteAt(0x260));
    h2::callThis<uint32_t>(kWriteByte, stream, byteAt(0x261));
    h2::callThis<uint32_t>(kWriteByte, stream, byteAt(0x2C));
    h2::callThis<uint32_t>(kWriteByte, stream, byteAt(0x263));
    h2::callThis<uint32_t>(kWriteByte, stream, byteAt(0x262));
    h2::callThis<uint32_t>(kWriteF00, stream, h2::rd<uint32_t>(self, 0x4E));
    h2::callThis<uint32_t>(kWriteByte, stream, byteAt(0x265));
    static const int kDwords[] = {0x39, 0x3D, 0x53, 0x57, 0x1F7, 0x1FB, 0x1FF, 0x203, 0x207, 0x5B, 0x5F, 0x63, 0x49};
    for (int off : kDwords) h2::callThis<uint32_t>(kWriteDword, stream, h2::rd<uint32_t>(self, off));

    void* owner = h2::vcall<void*>(self, 2);
    void* r = h2::vcall<void*>(owner, 58, static_cast<uint32_t>(0x00680E38));
    if (r != nullptr) {
        uint32_t v = h2::vcall<uint32_t>(r, 34, 0u, 0u, 2u, 0u);
        h2::wr<uint32_t>(self, 0x2D, v);
        if (v == 0u) h2::wr<uint32_t>(self, 0x2D, h2::vcall<uint32_t>(r, 34, 0u, 0u, 3u, 0u));
    }
    if (h2::rd<uint8_t>(self, 0x263) == 0 && h2::rd<uint32_t>(self, 0x2D) == 0u) {
        const uint32_t handler = h2::g<uint32_t>(0x006A8C88);
        if (handler != 0u) reinterpret_cast<void(__cdecl*)()>(handler)();
        else __debugbreak();
    }

    // RefRun: the REFTAB iterator is 12 bytes (slot 18 0x005AE270 writes [it]=head [it+4]=0 [it+8]=1; docs/ENGINE_NOTES.md); the original reserves 12
    uint32_t it[3];
    void* list = h2::rdp(self, 0x67);
    if (list == nullptr) {
        h2::callThis<uint32_t>(kWriteDword, stream, 0u);
    } else {
        h2::callThis<uint32_t>(kWriteDword, stream, h2::vcall<uint32_t>(list, 5));
        list = h2::rdp(self, 0x67);
        if (list != nullptr) {
            h2::vcall<uint32_t>(list, 18, it);
            uint32_t v = h2::vcall<uint32_t>(h2::rdp(self, 0x67), 20, it);
            while (it[0] != 0u) {
                h2::callThis<uint32_t>(kWriteDword, stream, v);
                v = h2::vcall<uint32_t>(h2::rdp(self, 0x67), 20, it);
            }
        }
    }

    void* items = static_cast<uint8_t*>(self) + 0x6B;
    h2::callThis<uint32_t>(kWriteDword, stream, h2::vcall<uint32_t>(items, 5));
    h2::vcall<uint32_t>(items, 18, it);
    for (void* e = h2::vcall<void*>(items, 21, it); e != nullptr; e = h2::vcall<void*>(items, 21, it)) {
        const uint32_t key = h2::rd<uint32_t>(e, 0);
        void* obj = h2::rdp(e, 4);
        h2::callThis<uint32_t>(kWriteDword, stream, key);
        h2::vcall<uint32_t>(obj, 1, stream);
    }
    return 1u;
}

} // namespace h2::impl
