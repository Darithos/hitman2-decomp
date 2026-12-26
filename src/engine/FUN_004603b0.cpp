// FUN_004603b0 -- 0x004603B0 -- allocmany.cpp: add a geometry reference to this list if it is not in it yet: id = GeomPtrToRef(sys+0x98, obj) (0x00424310, __thiscall, one stack argument, RET 4), then
// obj->vtable slot 11 (+0x2C, no argument; result ignored); search the dword array [this+0x68] (count at [this+0x60]) for id; if found return its index, else append a freshly computed
// id (a SECOND 0x00424310 call, g_pSysInterface re-read) at [this+0x68][count] and increment the count (read-modify-write of memory re-read after the call).
//
//   uint32_t __thiscall FUN_004603b0(void* this, void* obj);   // RET 4; EAX = index when found (0..count-1), else the second 0x00424310 result
//
// Global g_pSysInterface 0x006A8C64 is read twice (once per call). pad 004603DF (1 byte NOP before the loop): not reproduced (C++ loop). The signed count test (`jle`) is reproduced as int.
// Slot 11 is the virtual call `call [edx+0x2c]` through the argument's own vtable: its arity (none) is read from the push sequence only, not from a slot target (limit).
// Verified in tests/lab/FUN_004603b0.cpp.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_004603b0(void* self, void* /*edx*/, void* obj) {
    void* sys = h2::gp(0x006A8C64);
    const uint32_t id = h2::callThis<uint32_t>(0x00424310, h2::rdp(sys, 0x98), obj);
    h2::vcall<uint32_t>(obj, 11);
    const int count = h2::rd<int>(self, 0x60);
    uint32_t i = 0;
    if (count > 0) {
        const uint8_t* p = reinterpret_cast<const uint8_t*>(h2::rdp(self, 0x68));
        do {
            if (h2::rd<uint32_t>(p, 0) == id) return i;
            ++i;
            p += 4;
        } while (static_cast<int>(i) < count);
    }
    sys = h2::gp(0x006A8C64);
    const uint32_t id2 = h2::callThis<uint32_t>(0x00424310, h2::rdp(sys, 0x98), obj);
    const uint32_t n = h2::rd<uint32_t>(self, 0x60);
    uint8_t* const base = reinterpret_cast<uint8_t*>(h2::rdp(self, 0x68));
    h2::wr<uint32_t>(base, n * 4, id2);
    h2::wr<uint32_t>(self, 0x60, h2::rd<uint32_t>(self, 0x60) + 1);
    return id2;
}

} // namespace h2::impl
