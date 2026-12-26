// ZGROUP::vf166 -- 0x0043F940 -- read one dword from the stream argument and report whether it is zero.
//
//   uint32_t __thiscall ZGROUP_vf166(ZGROUP* this /* ignored: ECX is overwritten */, Stream* stream);   // RET 4; EAX see below
//
// slot = <the stream pointer itself>;  0x005C0460(stream, &slot, 1)   (__thiscall, 2 stack args: reads 1 dword into the caller's own ARGUMENT SLOT)
// EAX = slot;  AL = (slot == 0)              (`mov eax,[slot]; test eax,eax; setz al`: bits 8..31 stay the loaded value)
// return (slot & 0xFFFFFF00) | (slot == 0 ? 1 : 0);
//
// The slot starts as the stream pointer (the original passes the address of its own argument slot), so when the callee writes nothing the
// result is computed from that pointer. `this` (ECX on entry) is unused: the first instruction loads ECX from the stack argument.
// Verified in the function lab (tests/lab/ZGROUP_vf166.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGROUP_vf166(void* /*self*/, void* /*edx*/, void* stream) {
    uint32_t slot = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream));
    h2::callThis<uint32_t>(0x005C0460, stream, &slot, 1u);
    return (slot & 0xFFFFFF00u) | (slot == 0u ? 1u : 0u);
}

} // namespace h2::impl
