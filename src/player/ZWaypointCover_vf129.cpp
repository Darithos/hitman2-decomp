// ZWaypointCover::vf129 -- 0x0050EE30 -- with no object: "this->0x20 == 0"; otherwise ask vf128 about the vector the object reports (vf34).
//
//   bool __thiscall ZWaypointCover_vf129(ZWaypointCover* this, void* obj, uint32_t a2, uint32_t a3);   // RET 0xC; bool in AL
//
// if (!obj) return this->0x20 == 0;
// uint32_t v[3] = {0, 0, 0};  obj.vf34(&v);  return this.vf128(&v, a2, a3);                           // v: 12-byte local, only its address is passed; vf128's EAX is passed through
//
// EAX AT THE vf128 CALL (partial-EAX audit 2026-10-11: NO CHANGE NEEDED for the flagged call, a false positive): the original calls vf128 with EAX = this's vtable pointer
// (`mov eax,[esi]`). The only vtable in the exe that holds this function is ZWaypointCover's (0x006580F0) and its slot 128 (0x0050EEA0) loads EAX (`mov eax,[edi]`) before it ever reads
// it, so the result does not depend on the EAX at the call and a plain vcall returns what the original does. (The static audit looked at the same slot of EVERY class.)
// The result is a bool by design (R1: the original defines only AL on every path; the `obj == null` path is `mov al,[esi+0x20] ; test al,al ; setz al` and keeps the caller's EAX in bits
// 8..31): the lab compares AL only (mask 0xFF) and callers test AL.
// Verified in the function lab (tests/lab/ZWaypointCover_vf129.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

bool __fastcall ZWaypointCover_vf129(void* self, void* /*edx*/, void* obj, uint32_t a2, uint32_t a3) {
    if (obj == nullptr) return rd<uint8_t>(self, 0x20) == 0;
    uint32_t v[3] = {0, 0, 0};
    h2::vcall<void>(obj, 34, &v[0]);
    return h2::vcall<bool>(self, 128, &v[0], a2, a3);
}

} // namespace h2::impl
