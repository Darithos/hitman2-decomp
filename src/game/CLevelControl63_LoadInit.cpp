// CLevelControl63_LoadInit -- 0x00501520 -- c6_3.cpp (CLevelControl63::LoadInit): looks up the level objects of mission 6-3 by name: this+0x271 = this->vf47(0x0068D6A4); nine words
// this+0x281 / 0x283 / 0x285 / 0x287 / 0x28D / 0x28F / 0x289 / 0x28B / 0x291 = 0x004206E0(engine, name, 0, 0x0068D680, line 0x34..0x3C) (the low 16 bits of each result) with
// engine = [g_pSysInterface]+0x98 re-read before each call; then the engine's name table 0x00422270(engine) gives (vf34) the id of the name 0x00684EB4 into a local (cleared first) and
// this+0x293 = 0x00424330(engine, id).
//
//   uint32_t __thiscall CLevelControl63_LoadInit(void* this);   // plain RET, no stack arguments; ECX = this (read before written)
//   EAX = the result of 0x00424330 (GeomRefToPtr; the pointer also stored at this+0x293).
//
// Callees: slot 0xBC = 47 of this (1 arg), 0x004206E0 (__thiscall RET 16: four arguments), 0x00422270 (__thiscall RET 0, `lea eax,[ecx+0x1C4B]`), slot 0x88 = 34 of that object (2 args),
// 0x00424330 (__thiscall RET 4: `mov ecx,[ecx+4] ; jmp 0x00428470`). Plain C++. Verified in the function lab (tests/lab/CLevelControl63_LoadInit.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall CLevelControl63_LoadInit(void* self, void* /*edx*/) {
    h2::wr<uint32_t>(self, 0x271, h2::vcall<uint32_t>(self, 47, 0x0068D6A4u));
    struct Item { uint32_t name, line, off; };
    static const Item items[] = {
        {0x0068D668u, 0x34u, 0x281}, {0x0068D654u, 0x35u, 0x283}, {0x0068D640u, 0x36u, 0x285}, {0x0068D630u, 0x37u, 0x287}, {0x0068D624u, 0x38u, 0x28D},
        {0x0068D618u, 0x39u, 0x28F}, {0x0068D604u, 0x3Au, 0x289}, {0x0068D5F0u, 0x3Bu, 0x28B}, {0x0068D5E0u, 0x3Cu, 0x291},
    };
    for (const Item& it : items) {
        const uint32_t r = h2::callThis<uint32_t>(0x004206E0, h2::rdp(h2::gp(0x006A8C64), 0x98), it.name, 0u, 0x0068D680u, it.line);
        h2::wr<uint16_t>(self, it.off, static_cast<uint16_t>(r));
    }
    void* names = h2::callThis<void*>(0x00422270, h2::rdp(h2::gp(0x006A8C64), 0x98));
    uint32_t id = 0;
    h2::vcall<uint32_t>(names, 34, 0x00684EB4u, &id);
    const uint32_t p = h2::callThis<uint32_t>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), id);
    h2::wr<uint32_t>(self, 0x293, p);
    return p;
}

} // namespace h2::impl
