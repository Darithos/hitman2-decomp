// ZPathfinder3 constructor -- 0x0059A660 -- construct a ZPathfinder3 in place (base ctor, defaults, three allocated helper objects, three localised ids, a registration on the engine object).
//
//   ZPathfinder3* __thiscall ZPathfinder3_ctor(ZPathfinder3* this, uint32_t a1, uint32_t a2, uint32_t a3);     // RET 12; EAX = this
//
// 0x00455100(this, a1, a2, a3);                          // base constructor (__thiscall, 3 stack args)
// [this]=0x65E6B0 (vtable); [0x36]=[0x3A]=0 (dwords), [0x47]=0 (byte), [0x64]=0;
// p = alloc(0x11); [this+0x18] = p ? 0x00598B60(p, 0x2DC6C0, 0x3C) : 0;          // alloc = 0x004DFA10 (__cdecl, 1 arg); the ctor returns its ECX (mov eax,esi), the result is stored unchanged
// p = alloc(0x22B); [this+0x1C] = p ? 0x00598C60(p, [this+0x18] /*re-read*/) : 0; // ctor returns ESI as well
// [0x20]=0 (dword), [0x46]=0 (byte), global byte [0x006965D8]=1, [0x25]=3, [0x24]=0 (byte), [0x2D]=[0x32]=[0x7C]=0, [0x31]=1 (byte), [0x68]=0x4E20, [0x80]=0, [0x58]=[0x5C]=[0x60]=8, [0x4C]=[0x50]=[0x54]=0
// three lookups through the engine object E = [[0x006A8C64]+0x98] (re-read each time): E.0x004206E0(str, 0, 0x696650, line) stored as WORDS at [0x92] (0x69669C, 0x24E9), [0x94] (0x68670C, 0x24EA), [0x96] (0x68B4B8, 0x24EB)
// o = E.0x00422270()  (E + 0x1C4B);  vt = [o];  r = E.0x00424310(this)  (E re-read; `mov ecx,[ecx+4]; jmp 0x4283E0`, result passed on);  o.vcall(slot 19 = vt+0x4C)(0x6864A8, r)
// [0x48]=0; p = alloc(0x14); [this+0x78] = p ? 0x00599630(p, 0x32) : 0;   (the ctor returns ESI)  [0x74]=1; return this.
// The original also links an SEH frame (handler 0x637E79) into FS:[0]; not observable unless a callee throws, so not reproduced.
// Globals: 0x006A8C64 (pointer, re-read before each use), 0x006965D8 (byte, written 1). Verified in the function lab (tests/lab/ZPathfinder3_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
const void* ZPathfinder3_ctor_engine() { return h2::rdp(h2::gp(0x006A8C64), 0x98); }
uint16_t ZPathfinder3_ctor_lookup(uint32_t str, uint32_t line) {
    return static_cast<uint16_t>(h2::callThis<uint32_t>(0x004206E0, ZPathfinder3_ctor_engine(), str, 0u, 0x00696650u, line));
}
} // namespace

void* __fastcall ZPathfinder3_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x00455100, self, a1, a2, a3);
    h2::wr<uint32_t>(self, 0, 0x0065E6B0u);
    h2::wr<uint32_t>(self, 0x36, 0);
    h2::wr<uint32_t>(self, 0x3A, 0);
    h2::wr<uint8_t>(self, 0x47, 0);
    h2::wr<uint32_t>(self, 0x64, 0);
    void* p = h2::callCdecl<void*>(0x004DFA10, 0x11u);
    uint32_t r = 0;
    if (p) r = h2::callThis<uint32_t>(0x00598B60, p, 0x002DC6C0u, 0x3Cu);
    h2::wr<uint32_t>(self, 0x18, r);
    p = h2::callCdecl<void*>(0x004DFA10, 0x22Bu);
    r = 0;
    if (p) r = h2::callThis<uint32_t>(0x00598C60, p, h2::rd<uint32_t>(self, 0x18));
    h2::wr<uint32_t>(self, 0x1C, r);
    h2::wr<uint32_t>(self, 0x20, 0);
    h2::wr<uint8_t>(self, 0x46, 0);
    h2::gset<uint8_t>(0x006965D8, 1);
    h2::wr<uint32_t>(self, 0x25, 3);
    h2::wr<uint8_t>(self, 0x24, 0);
    h2::wr<uint32_t>(self, 0x2D, 0);
    h2::wr<uint32_t>(self, 0x32, 0);
    h2::wr<uint32_t>(self, 0x7C, 0);
    h2::wr<uint8_t>(self, 0x31, 1);
    h2::wr<uint32_t>(self, 0x68, 0x4E20u);
    h2::wr<uint32_t>(self, 0x80, 0);
    h2::wr<uint32_t>(self, 0x58, 8);
    h2::wr<uint32_t>(self, 0x5C, 8);
    h2::wr<uint32_t>(self, 0x60, 8);
    h2::wr<uint32_t>(self, 0x4C, 0);
    h2::wr<uint32_t>(self, 0x50, 0);
    h2::wr<uint32_t>(self, 0x54, 0);
    h2::wr<uint16_t>(self, 0x92, ZPathfinder3_ctor_lookup(0x0069669Cu, 0x24E9u));
    h2::wr<uint16_t>(self, 0x94, ZPathfinder3_ctor_lookup(0x0068670Cu, 0x24EAu));
    h2::wr<uint16_t>(self, 0x96, ZPathfinder3_ctor_lookup(0x0068B4B8u, 0x24EBu));
    void* const obj = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x00422270, ZPathfinder3_ctor_engine())));
    const uint32_t vt = h2::rd<uint32_t>(obj, 0);                       // mov ebp,[edi]: read before the next call
    const uint32_t id = h2::callThis<uint32_t>(0x00424310, ZPathfinder3_ctor_engine(), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)));
    reinterpret_cast<uint32_t(__thiscall*)(const void*, uint32_t, uint32_t)>(static_cast<uintptr_t>(h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x4C)))(obj, 0x006864A8u, id);
    h2::wr<uint32_t>(self, 0x48, 0);
    p = h2::callCdecl<void*>(0x004DFA10, 0x14u);
    r = 0;
    if (p) r = h2::callThis<uint32_t>(0x00599630, p, 0x32u);
    h2::wr<uint32_t>(self, 0x78, r);
    h2::wr<uint32_t>(self, 0x74, 1);
    return self;
}

} // namespace h2::impl
