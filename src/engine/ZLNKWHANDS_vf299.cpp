// ZLNKWHANDS vtable slot 299 -- 0x00483AA0 -- serialise (into a temporary property stream) a sprite-holder list built from `geom` plus an integer, then hand the stream to this->vf87 with the
// 16-bit id stored at this+0x28B.
//
//   uint32_t __thiscall ZLNKWHANDS_vf299(ZLNKWHANDS* this, uint32_t geom, uint32_t itemType);        // RET 8; EAX = whatever the stream destructor 0x005B12D0 leaves (see below)
//
// The original reserves a 0x4170-byte frame (via the stack probe 0x005A1750, not reproduced): at its low end a 0xAC-byte region holding the holder list object (constructed by 0x005AE590,
// destroyed by 0x005AE5C0; it only writes 0x1C bytes but the region up to the stream is the room the callees have: R2), then a 0x40C4-byte stream object (constructed by 0x005B1260,
// destroyed by 0x005B12D0). Reproduced here as two locals of the same sizes.
//
//   strm.ctor:      callThis(0x005B1260, &strm)
//   holder.ctor:    callThis(0x005AE590, &holder)
//   x = geom ? callThis(0x00424310, [g_pSysInterface]->0x98, geom) : 0       // 0x00424310 = `mov ecx,[ecx+4]; jmp 0x004283E0`, thiscall ONE stack arg (RET 4); the full EAX is pushed on
//                                                                          // (0x004283E0 writes EAX on every path: 0 or the tail result of 0x00428370: tools/audit_callee_eax.py: not leaky)
//   callThis(0x005ADEC0, &holder, x)                                         // RET 4; result dead
//   callThis(0x005B0A10, &strm, 0x00687978 /*"lItems"*/, &holder)            // RET 8 (thiscall, 2 stack args); result dead
//   callThis(0x005B0A10, &strm, 0x0068796C /*"lItemType"*/, itemType)        // RET 8; result dead
//   this.vf87(*(uint16_t*)(this+0x28B), &strm)                               // slot 87 (+0x15C), thiscall, TWO stack args (RET 8); the vtable AND the word are read AFTER the calls above
//   callThis(0x005AE5C0, &holder)                                            // holder dtor
//   return callThis(0x005B12D0, &strm)                                       // stream dtor, RET 0
//
// EAX AT THE RET: the result of the stream destructor 0x005B12D0 (a callee result; it writes EAX first thing (`mov eax,fs:[0]`) and its last call is the holder-list destructor 0x005AE5C0, so
// the value is whatever that leaves: a pointer into the freed list or a method result, not a defined value). The destructor is called the same way and its EAX returned; in the real game
// this is the same value as the original's, in the lab the mock supplies a scripted EAX.
// Globals: 0x006A8C64 (g_pSysInterface, pointer, read ONCE and only when geom != 0, used unchecked); 0x00687978 / 0x0068796C are passed by ADDRESS (h2::gaddr). The MSVC 6 exception frame (push -1 /
// handler / fs:[0]) and its try-level stores are not reproduced.
// Verified in the function lab (tests/lab/ZLNKWHANDS_vf299.cpp).
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZLNKWHANDS_vf299(void* self, void* /*edx*/, uint32_t geom, uint32_t itemType) {
    alignas(4) uint8_t holder[0xAC];                           // the original's frame: 0xAC bytes between the stack-probe block start and the stream object
    alignas(4) uint8_t strm[0x40C4];
    h2::callThis<uint32_t>(0x005B1260, strm);
    h2::callThis<uint32_t>(0x005AE590, holder);
    uint32_t x = 0u;
    if (geom != 0u) {
        const void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
        x = h2::callThis<uint32_t>(0x00424310, engine, geom);
    }
    h2::callThis<uint32_t>(0x005ADEC0, holder, x);
    h2::callThis<uint32_t>(0x005B0A10, strm, A(h2::gaddr(0x00687978)), A(holder));
    h2::callThis<uint32_t>(0x005B0A10, strm, A(h2::gaddr(0x0068796C)), itemType);
    const uint32_t id = h2::rd<uint16_t>(self, 0x28B);
    h2::vcall<uint32_t>(self, 87, id, A(strm));
    h2::callThis<uint32_t>(0x005AE5C0, holder);
    return h2::callThis<uint32_t>(0x005B12D0, strm);
}

} // namespace h2::impl
