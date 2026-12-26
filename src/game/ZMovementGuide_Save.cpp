// ZMovementGuide::Save -- 0x00459520 -- zmovement.cpp: serialises the movement-guide state to the stream a1 (a writer object: every write is a __thiscall on the stream, 1 stack arg, RET 4, which returns the stream).
//   0x004587A0(this, a1)                                    // base-class state (RET 4)
//   w32(a1, [this+0x44C]);  w32(a1, id([this+0x450]));  w32(a1, id([this+0x454]))          // id(x) = 0x00424310([g_pSysInterface+0x98], x): thiscall, 1 arg, RET 4 (a tail jump to 0x004283E0)
//   w12(a1, this+0x458);  w12(a1, this+0x464);  w32(a1, [this+0x474]);  w8(a1, [this+0x478]);  w8(a1, [this+0x479]);  w12(a1, this+0x47A);  w8(a1, [this+0x486]);  w8(a1, [this+0x487]);  w8(a1, [this+0x488]);  w8(a1, [this+0x489])
//   w32 = 0x0042BDC0, w8 = 0x0042BE00 (the byte is zero-extended: `xor edx,edx ; mov dl,[..]`), w12 = 0x0042BE80 (pointer to 12 bytes); all thiscall on the stream, RET 4.
//
//   uint32_t __thiscall ZMovementGuide_Save(void* this, void* stream);   // RET 4
//   EAX AT THE RET: `mov al,1` over the result of the last call (0x0042BE00, which returns its ECX = the stream and writes all of EAX on every path), i.e. (last result & 0xFFFFFF00) | 1: the upper 24 bits
//   are the writer's result. The result is the callee's own full-EAX write, so no preload thunk is needed (checked: 0x0042BDC0 / 0x0042BE00 / 0x0042BE80 all end in `mov eax,esi`).
//   Globals: g_pSysInterface 0x006A8C64 (pointer, read twice, [+0x98] used unchecked as the receiver of the id lookup).
// C++; the read order of the original is kept (the field is loaded before the global is read for each id lookup). The 12 direct calls are thiscalls with ECX = the stream (or `this` / the engine object).
// Verified in the function lab (tests/lab/ZMovementGuide_Save.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZMovementGuide_Save(void* self, void* /*edx*/, void* stream) {
    h2::callThis<uint32_t>(0x004587A0, self, stream);
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x44C));
    {
        const uint32_t v = h2::rd<uint32_t>(self, 0x450);
        const uint32_t id = h2::callThis<uint32_t>(0x00424310, h2::rdp(h2::gp(0x006A8C64), 0x98), v);
        h2::callThis<uint32_t>(0x0042BDC0, stream, id);
    }
    {
        const uint32_t v = h2::rd<uint32_t>(self, 0x454);
        const uint32_t id = h2::callThis<uint32_t>(0x00424310, h2::rdp(h2::gp(0x006A8C64), 0x98), v);
        h2::callThis<uint32_t>(0x0042BDC0, stream, id);
    }
    h2::callThis<uint32_t>(0x0042BE80, stream, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + 0x458u);
    h2::callThis<uint32_t>(0x0042BE80, stream, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + 0x464u);
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x474));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x478)));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x479)));
    h2::callThis<uint32_t>(0x0042BE80, stream, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + 0x47Au);
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x486)));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x487)));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x488)));
    const uint32_t last = h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x489)));
    return (last & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
