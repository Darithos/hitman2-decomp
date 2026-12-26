// ZIKLNKOBJ::vf218 -- 0x00470BB0 -- read one named float property through a temporary property-stream object (ST0 = the float).
//
//   float __thiscall ZIKLNKOBJ_vf218(ZIKLNKOBJ* this);        // RET; result in ST0 (FLD dword ptr [local])
//
// The original reserves a 0x40CC byte frame (via the stack probe 0x005A1750, not reproduced) holding: [S+0] a dword out slot, [S+4] a float copy of it, and at [S+8] a 0x40C4-byte
// stream object (constructed by 0x005B1260, destroyed by 0x005B12D0). Reproduced here as two locals of the same sizes (R2: the callees may write the whole region).
//
//   strm.ctor:        callThis(0x005B1260, &strm)                         // RET (no args); strm = 0x40C4 bytes
//   obj = callThis(0x005BF0F0, this->0x08, 1)                              // RET 4; the result is dereferenced UNCHECKED (a pointer to an object with a vtable)
//   engine = [0x006A8C64] -> +0x98;  vt = [obj + 0];                       // both read AFTER the call above and BEFORE the next one (vt is NOT re-read afterwards)
//   id = callThis(0x004206E0, engine, 0x00686AC0, 0, 0x00686A84, 0x2BF)    // RET 16 (the full EAX is kept: AX is the id, bits 16..31 are whatever the callee leaves)
//   vt[0x118/4](obj, id, &strm, 0)                                         // virtual slot 70, thiscall, 3 stack args (RET 12: verified by the stack layout of the following code); result unused
//   out = 0;  callThis(0x005B0DD0, &strm, 0x00686AB0, &out)                // RET 8; copies the named property into &out (the callee can write up to 8 bytes: out[2])
//   f = out;  strm.dtor: callThis(0x005B12D0, &strm)                       // RET (no args)
//   return f (FLD of the dword out[0] copied to a float slot)
// EAX AT THE RET: whatever the destructor chain 0x005B12D0 leaves (a callee result: not a defined value); the function returns a float and callers read ST0 only, so EAX is NOT reproduced
// (it is stack/callee junk in the original too). The test compares ST0 only.
// Globals: 0x006A8C64 (g_pSysInterface, pointer, read once, used unchecked); 0x00686AC0 / 0x00686A84 / 0x00686AB0 are passed by ADDRESS (h2::gaddr).
// The MSVC 6 exception frame (push -1 / handler / fs:[0]) is not reproduced (not observable).
// Verified in the function lab (tests/lab/ZIKLNKOBJ_vf218.cpp).
#include <cstdint>
#include <cstring>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

float __fastcall ZIKLNKOBJ_vf218(void* self, void* /*edx*/) {
    alignas(4) uint8_t strm[0x40C4];
    uint32_t out[2];
    h2::callThis<uint32_t>(0x005B1260, strm);
    const uint32_t ctx = h2::rd<uint32_t>(self, 0x08);
    const void* const obj = reinterpret_cast<const void*>(static_cast<uintptr_t>(
        h2::callThis<uint32_t>(0x005BF0F0, reinterpret_cast<const void*>(static_cast<uintptr_t>(ctx)), 1u)));
    const void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const* const vt = reinterpret_cast<void* const*>(h2::rdp(obj, 0));
    const uint32_t id = h2::callThis<uint32_t>(0x004206E0, engine, A(h2::gaddr(0x00686AC0)), 0u, A(h2::gaddr(0x00686A84)), 0x2BFu);
    reinterpret_cast<uint32_t(__thiscall*)(const void*, uint32_t, const void*, uint32_t)>(vt[0x118 / 4])(obj, id, static_cast<const void*>(strm), 0u);
    out[0] = 0u;
    out[1] = 0u;
    h2::callThis<uint32_t>(0x005B0DD0, strm, A(h2::gaddr(0x00686AB0)), static_cast<const void*>(out));
    const uint32_t bits = out[0];
    h2::callThis<uint32_t>(0x005B12D0, strm);
    float f;
    std::memcpy(&f, &bits, 4);
    return f;
}

} // namespace h2::impl
