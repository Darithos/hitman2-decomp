// ZLNKOBJ vtable slot 180 -- 0x0047C6B0 -- "create the helper object (0x2C bytes, vtable 0x0065F640) for the named resource and initialise it".
//
//   ZLNKOBJ_helper* __thiscall ZLNKOBJ_vf180(ZLNKOBJ* this, const char* name, uint32_t* out);        // RET 8; EAX = the new object, or 0
//
//   *out = 0;                                                         // stored FIRST, before the name is looked at
//   if (name[0] == 0) return 0;
//   sys = [g_pSysInterface 0x006A8C64];                               // read #1; ZSysInterface (the single class behind the global, vtable 0x0063BEC0)
//   r = sys.vf49(&zs, name);                                          // slot 49 (0xC4), __thiscall, args (&zs, name) (RET 8); the callee 0x00416E20 ends in MOV EAX,ESI = &zs (full EAX); zs is a
//                                                                     // 0x80-byte local of the original (E-0x8C .. E-0x0C)
//   str = 0x005B3060(r);                                              // thiscall, no args: `mov eax,[ecx]; ret` (the c_str pointer, kept in EDI across everything below)
//   0x005B28D0(&zs);                                                  // ZString destructor on the local, result unused
//   proc = [[g_pSysInterface 0x006A8C64] + 0x98] + 0x40;              // read #2 (the global and the field are re-read)
//   if (proc == 0) { this.vf9();  return 0; }                         // slot 9 (0x24), no args; result ignored (EAX = ESI = 0)
//   p = cdecl 0x004DFA10(0x2C);  obj = p ? thiscall 0x005C93E0(p) : 0;   // ctor (plain MOV EAX,ECX; vtable store; RET), its result (= its ECX) is kept in ESI
//   w = [[[g_pSysInterface 0x006A8C64] + 0x98] + 0x40];               // read #3 (re-read after the call)
//   v = [[this + 8] + 0x68];
//   ok = obj.vf4(out, str, v, w);                                     // slot 4 (0x10), __thiscall, 4 stack args (RET 16); only AL is tested (`test al,al`)
//   if (ok) return obj;
//   obj.vf0(1);  return 0;                                            // slot 0, scalar deleting destructor, one stack arg 1
//
// EAX AT THE RET: every path ends in an explicit full write: 0 (`xor eax,eax` / `mov eax,esi` with esi = 0) or ESI = the new object (the result of 0x005C93E0, which always ends with EAX = ECX).
// Callee-EAX: the slot-49 result (full EAX = &zs) is used as ECX; slot-4/slot-9 results are tested as AL / ignored.
// ALLOCATION FAILURE: when 0x004DFA10 returns 0 the original goes on with ESI = 0 and dies at `mov edx,[esi]` (an access violation, page 0); this implementation does the same (the
// vtable read of a null object). The lab cannot drive that path with both sides (page 0 is not mappable): it runs the ORIGINAL alone there with a vectored handler (see the test).
// Globals: 0x006A8C64 (g_pSysInterface, pointer, read 3 times, used unchecked).
// The MSVC 6 exception frame (push -1 / handler / fs:[0]) is not reproduced (not observable).
// Verified in the function lab (tests/lab/ZLNKOBJ_vf180.cpp).
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline const void* P(uint32_t v) { return reinterpret_cast<const void*>(static_cast<uintptr_t>(v)); }
inline void* PW(uint32_t v) { return reinterpret_cast<void*>(static_cast<uintptr_t>(v)); }
inline uint32_t U(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline uint32_t procField() { return h2::rd<uint32_t>(h2::rdp(h2::gp(0x006A8C64), 0x98), 0x40); }
} // namespace

uint32_t __fastcall ZLNKOBJ_vf180(void* self, void* /*edx*/, uint32_t name, uint32_t out) {
    uint8_t zs[0x80];                                          // ZString local: the original's frame has 0x80 bytes of room for it
    h2::wr<uint32_t>(PW(out), 0, 0u);
    if (h2::rd<uint8_t>(P(name), 0) == 0u) return 0u;
    const uint32_t r = h2::vcall<uint32_t>(h2::gp(0x006A8C64), 49, static_cast<const void*>(zs), name);
    const uint32_t str = h2::callThis<uint32_t>(0x005B3060, P(r));
    h2::callThis<uint32_t>(0x005B28D0, static_cast<const void*>(zs));
    if (procField() == 0u) {
        h2::vcall<uint32_t>(self, 9);
        return 0u;
    }
    const uint32_t p = h2::callCdecl<uint32_t>(0x004DFA10, 0x2Cu);
    uint32_t obj = 0u;
    if (p != 0u) obj = h2::callThis<uint32_t>(0x005C93E0, P(p));
    const uint32_t w = procField();
    const uint32_t v = h2::rd<uint32_t>(h2::rdp(self, 8), 0x68);
    const uint32_t ok = h2::vcall<uint32_t>(P(obj), 4, out, str, v, w);
    if ((ok & 0xFFu) != 0u) return obj;
    h2::vcall<uint32_t>(P(obj), 0, 1u);
    return 0u;
}

} // namespace h2::impl
