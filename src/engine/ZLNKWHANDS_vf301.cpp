// ZLNKWHANDS vtable slot 301 -- 0x00483C50 -- put one name/value pair (the global name string 0x006873A4, the engine-resolved reference of `geom`) into a temporary property stream and hand
// the stream to this->vf87 with the 16-bit id stored at this+0x28D.
//
//   uint32_t __thiscall ZLNKWHANDS_vf301(ZLNKWHANDS* this, uint32_t geom);        // RET 4; EAX = whatever the stream destructor 0x005B12D0 leaves (see below)
//
// The original reserves a 0x40C4-byte frame (via the stack probe 0x005A1750, not reproduced) holding the stream object (constructed by 0x005B1260, destroyed by 0x005B12D0): reproduced here as a
// local of the same size (R2: the callees may write the whole region).
//
//   strm.ctor:      callThis(0x005B1260, &strm)
//   engine = [g_pSysInterface]->0x98                                          // pointer global, read ONCE after the constructor, used unchecked
//   x = callThis(0x00424310, engine, geom)                                    // `mov ecx,[ecx+4]; jmp 0x004283E0`, thiscall ONE stack arg (RET 4); the full EAX is pushed on
//                                                                             // (0x004283E0 writes EAX on every path: 0 or the tail result of 0x00428370: tools/audit_callee_eax.py: not leaky)
//   callThis(0x005B0A10, &strm, 0x006873A4, x)                                // RET 8 (thiscall, 2 stack args: the ADDRESS of a global name string, the value); result dead
//   this.vf87(*(uint16_t*)(this+0x28D), &strm)                             // slot 87 (+0x15C), thiscall, TWO stack args (RET 8); the vtable AND the word are read AFTER the calls above
//   return callThis(0x005B12D0, &strm)                                        // stream dtor, RET 0
//
// EAX AT THE RET: the result of the stream destructor 0x005B12D0 (a callee result; it writes EAX first thing (`mov eax,fs:[0]`) and its last call is the list destructor 0x005AE5C0, so the
// value is whatever that leaves: not a defined value). The destructor is called the same way and its EAX returned; in the real game this is the same value as the original's, in the lab the
// mock supplies a scripted EAX.
// Globals: 0x006A8C64 (g_pSysInterface, pointer, read once, used unchecked); 0x006873A4 is passed by ADDRESS (h2::gaddr). The MSVC 6 exception frame (push -1 / handler / fs:[0]) and its
// try-level stores are not reproduced.
// Verified in the function lab (tests/lab/ZLNKWHANDS_vf301.cpp).
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZLNKWHANDS_vf301(void* self, void* /*edx*/, uint32_t geom) {
    alignas(4) uint8_t strm[0x40C4];
    h2::callThis<uint32_t>(0x005B1260, strm);
    const void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t x = h2::callThis<uint32_t>(0x00424310, engine, geom);
    h2::callThis<uint32_t>(0x005B0A10, strm, A(h2::gaddr(0x006873A4)), x);
    const uint32_t id = h2::rd<uint16_t>(self, 0x28D);
    h2::vcall<uint32_t>(self, 87, id, A(strm));
    return h2::callThis<uint32_t>(0x005B12D0, strm);
}

} // namespace h2::impl
