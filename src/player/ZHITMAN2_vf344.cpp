// ZHITMAN2 vtable slot 344 -- 0x0051A3A0 -- switch the "active" state of the player (arg != 0 : enter), after inspecting what the two hand objects hold.
//
//   uint32_t __thiscall ZHITMAN2_vf344(ZHITMAN2* this, uint32_t enter);       // RET 4; EAX = the result of the LAST call made (see below)
//
// if (this->0x11F0 == 1 && !(this->0x440 & 0x800) && enter) this->0x11ED = 1;       // byte store
// if (enter)  0x00520840(this, 3);                                                     // __thiscall, 1 stack arg
// else if (this->0x440 & 0x800) 0x00520870(this);                                      // __thiscall, no args
// if (enter) {
//     o = this.vf308();  if (o && (o2 = o.vf177()) && streq9(o2->0x4 ?: "<NONAME>", 0x68F5BC) && (r = 0x005178F0(this, 0), (r & 0xFF) == 0)) return r;
//     o = this.vf309();  if (o && (o2 = o.vf177()) && streq13(o2->0x4 ?: "<NONAME>", 0x68F81C) && (r = 0x005177D0(this, 0), (r & 0xFF) == 0)) return r;
// }
// return 0x0045C4A0(this, enter);                                                      // __thiscall, 1 stack arg
// (the string compares are REPE CMPSB over 9 / 13 bytes against .data constants: they stop at the first differing byte.)
// EAX AT THE RET: always the full EAX of a callee (5178F0 / 5177D0 when their AL is 0, otherwise 45C4A0); every path returns through one of them.
// Callee-EAX: 5178F0, 5177D0 (`mov eax,[esi+0x11c3]` first) and 45C4A0 (`mov eax,[esi+0x440]` first) write the whole EAX before anything else, so none of them depends on the EAX
// the caller had when calling; 5178F0/5177D0 end in `mov al,1` / `xor al,al`, their upper 24 bits are their own business and are returned as they come.
// Limits: the virtual results of slots 308/309 (-> ZLNKWHANDS_vf308/309: `mov eax,[ecx+..]; jmp [eax+0x10]`) and 177 are only tested (full EAX) and dereferenced; the entry
// EAX that the original has at those virtual calls (the vtable pointer / the object) is not reproduced.
// Globals: only the ADDRESSES of the constants 0x684A94 ("<NONAME>"), 0x68F5BC, 0x68F81C.
// Verified in the function lab (tests/lab/ZHITMAN2_vf344.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// REPE CMPSB of `n` bytes of the constant at constAddr against `s`: true when all n bytes match (never reads past the first difference).
bool ZHITMAN2_vf344_eq(uintptr_t constAddr, const uint8_t* s, unsigned n) {
    const uint8_t* p = static_cast<const uint8_t*>(h2::gaddr(constAddr));
    for (unsigned i = 0; i < n; ++i)
        if (p[i] != s[i]) return false;
    return true;
}
// the name string of a hand object's item: [o2+4], or "<NONAME>" when that is null
const uint8_t* ZHITMAN2_vf344_name(const void* o2) {
    const void* name = h2::rdp(o2, 4);
    if (!name) name = h2::gaddr(0x00684A94);
    return static_cast<const uint8_t*>(name);
}
} // namespace

uint32_t __fastcall ZHITMAN2_vf344(void* self, void* /*edx*/, uint32_t enter) {
    bool skipTo3df = false;
    if (h2::rd<uint32_t>(self, 0x11F0) == 1u && !(h2::rd<uint32_t>(self, 0x440) & 0x800u)) {
        if (enter == 0) skipTo3df = true;
        else h2::wr<uint8_t>(self, 0x11ED, 1);
    }
    if (!skipTo3df && enter != 0) {
        h2::callThis<uint32_t>(0x00520840, self, 3u);
    } else if (h2::rd<uint32_t>(self, 0x440) & 0x800u) {
        h2::callThis<uint32_t>(0x00520870, self);
    }
    if (enter != 0) {
        const void* o = h2::vcall<void*>(self, 308);
        if (o) {
            const void* o2 = h2::vcall<void*>(o, 177);
            if (o2 && ZHITMAN2_vf344_eq(0x0068F5BC, ZHITMAN2_vf344_name(o2), 9)) {
                const uint32_t r = h2::callThis<uint32_t>(0x005178F0, self, 0u);
                if ((r & 0xFFu) == 0) return r;
            }
        }
        o = h2::vcall<void*>(self, 309);
        if (o) {
            const void* o2 = h2::vcall<void*>(o, 177);
            if (o2 && ZHITMAN2_vf344_eq(0x0068F81C, ZHITMAN2_vf344_name(o2), 13)) {
                const uint32_t r = h2::callThis<uint32_t>(0x005177D0, self, 0u);
                if ((r & 0xFFu) == 0) return r;
            }
        }
    }
    return h2::callThis<uint32_t>(0x0045C4A0, self, enter);
}

} // namespace h2::impl
