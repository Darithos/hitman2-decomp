// ZActionArbiter::vf140 -- 0x00462260 -- record a new action request in a 10-entry ring buffer and, if it has not been seen, register it with the scene.
//
//   uint32_t __thiscall ZActionArbiter_vf140(void* this, void* req);   // RET 4
//
// rec[5] (stack, 20 bytes): rec[0] = [g_pSysInterface+0x38] (0 if that address were the local itself), rec[1..4] = req[+0x80,+0x84,+0x88,+0x8C] (read in the order 84,80,88,8C).
// if (!callee0x462140(this, &rec)) return;                  // __thiscall RET 4, AL = result
// if (!this[0x1AD]) return;
// ring = [this+0x34] + [this+0x38]*20 (5 dwords): ring[0] = rec[0] (skipped if ring == &rec), ring[1..4] = rec[1..4]; if ([this+0x3C] < 10) ++[this+0x3C];
// [this+0x38] = ([this+0x38] + 1) % 10 (signed idiv);
// scene = 0x422270(sys->[0x98]); scene.vf34(0x684EB4, &id) (id was zeroed first; it is the function's own argument slot in the original); geom = 0x424330(sys->[0x98], id);
// if (geom && geom.vf265()) return;                          // vtable +0x424, no args, AL tested
// name = 0x5B3060(req) (= [req]); if (strlen(name) == 0) return 0; if (0x5B24F0(this+0x68, req)) return; 0x5B2B60(this+0x68, req);
// if (&this[0xE8] != sys+0x38) this[0xE8] = [sys+0x38]; this[0xEC] = 1;
// scene = 0x422270(...); scene.vf34(0x686370, &id); geom = 0x424330(sys->[0x98], id) (not tested for null);
// res = 0x4206E0(sys->[0x98], 0x6864F4, 0, 0x686478, 0x2A2)  (RegisterZMsg, RET 0x10); return geom.vf70(res, [req], 0)   (vtable +0x118, 3 stack args: the original's stack balance
// proves RET 0xC: six pushes, RegisterZMsg pops 16, the final push makes 12 bytes left for vf70).
//
// EAX at the ret (all kinds): 0x462140 fails: its full EAX; this[0x1AD] == 0: that EAX with AL cleared (`mov al,[esi+0x1ad]` of a zero byte); vf265 AL != 0: vf265's EAX; strlen == 0: 0;
// 0x5B24F0 AL != 0: its EAX; end: vf70's EAX. vf265 is entered with EAX = ECX = geom pointer and vf70 with EAX = the RegisterZMsg result (preload thunks, callee-EAX rule), because the geometry
// classes behind those slots may return after writing only AL / nothing. Other callees write EAX fully or are followed by an overwrite.
// Limits: the case this+0xE8 == g_pSysInterface+0x38 (aliasing) and ring == &rec are not driven in the lab; the original's SEH-free frame needs no emulation.
// Verified in the function lab (tests/lab/ZActionArbiter_vf140.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov edx,fn ; mov ecx,ecxv ; mov eax,eaxIn ; call edx   (no stack argument)
__declspec(naked) uint32_t __stdcall Vf140_Call0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov edx, [esp + 4]
        mov ecx, [esp + 8]
        mov eax, [esp + 12]
        call edx
        ret 12
    }
}
// three stack arguments a1 (top), a2, a3; the callee pops 12
__declspec(naked) uint32_t __stdcall Vf140_Call3(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2, uint32_t a3) {
    __asm {
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        mov edx, [esp + 16]
        mov ecx, [esp + 20]
        mov eax, [esp + 24]
        call edx
        ret 24
    }
}
uint32_t bits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
void* ptr(uint32_t v) { return reinterpret_cast<void*>(static_cast<uintptr_t>(v)); }
uint32_t slotFn(uint32_t obj, unsigned slot) {
    return h2::rd<uint32_t>(ptr(h2::rd<uint32_t>(ptr(obj), 0)), slot * 4);
}
} // namespace

uint32_t __fastcall ZActionArbiter_vf140(void* self, void* /*edx*/, void* req) {
    uint32_t rec[5];                                                    // the original's 20-byte frame area passed to 0x462140
    const uint32_t src38 = bits(h2::gp(0x006A8C64)) + 0x38;
    uint32_t edi = 0;
    rec[0] = 0;
    if (bits(&rec[0]) != src38) { edi = h2::rd<uint32_t>(ptr(src38), 0); rec[0] = edi; }
    rec[2] = h2::rd<uint32_t>(req, 0x84);
    rec[1] = h2::rd<uint32_t>(req, 0x80);
    rec[3] = h2::rd<uint32_t>(req, 0x88);
    rec[4] = h2::rd<uint32_t>(req, 0x8C);
    const uint32_t r0 = h2::callThis<uint32_t>(0x00462140, self, &rec[0]);
    if ((r0 & 0xFFu) == 0) return r0;
    if (h2::rd<uint8_t>(self, 0x1AD) == 0) return r0 & 0xFFFFFF00u;
    {
        const uint32_t idx = h2::rd<uint32_t>(self, 0x38);
        const uint32_t base = h2::rd<uint32_t>(self, 0x34);
        const uint32_t elem = base + (idx + idx * 4u) * 4u;
        if (bits(&rec[0]) != elem) h2::wr<uint32_t>(ptr(elem), 0, edi);
        const uint32_t v1 = rec[1], v2 = rec[2], v3 = rec[3], v4 = rec[4];
        h2::wr<uint32_t>(ptr(elem), 0x4, v1);
        h2::wr<uint32_t>(ptr(elem), 0x8, v2);
        h2::wr<uint32_t>(ptr(elem), 0xC, v3);
        h2::wr<uint32_t>(ptr(elem), 0x10, v4);
    }
    {
        const int32_t cnt = h2::rd<int32_t>(self, 0x3C);
        if (cnt < 10) h2::wr<int32_t>(self, 0x3C, cnt + 1);
        const int32_t nxt = static_cast<int32_t>(h2::rd<uint32_t>(self, 0x38) + 1u);
        h2::wr<int32_t>(self, 0x38, nxt % 10);
    }
    uint32_t id = 0;
    {
        const uint32_t eng = h2::rd<uint32_t>(h2::gp(0x006A8C64), 0x98);
        const uint32_t scene = h2::callThis<uint32_t>(0x00422270, ptr(eng));
        id = 0;
        h2::vcall<uint32_t>(ptr(scene), 34, static_cast<uint32_t>(0x00684EB4), &id);
    }
    uint32_t geom;
    {
        const uint32_t eng = h2::rd<uint32_t>(h2::gp(0x006A8C64), 0x98);
        geom = h2::callThis<uint32_t>(0x00424330, ptr(eng), id);
    }
    if (geom != 0) {
        const uint32_t r = Vf140_Call0(slotFn(geom, 265), geom, geom);
        if ((r & 0xFFu) != 0) return r;
    }
    const uint32_t name = h2::callThis<uint32_t>(0x005B3060, req);
    {
        uint32_t len = 0;
        while (h2::rd<uint8_t>(ptr(name), len) != 0) ++len;
        if (len == 0) return 0u;
    }
    const uint32_t hs = bits(self) + 0x68;
    const uint32_t r5 = h2::callThis<uint32_t>(0x005B24F0, ptr(hs), req);
    if ((r5 & 0xFFu) != 0) return r5;
    h2::callThis<uint32_t>(0x005B2B60, ptr(hs), req);
    {
        const uint32_t s38 = bits(h2::gp(0x006A8C64)) + 0x38;
        const uint32_t dst = bits(self) + 0xE8;
        if (dst != s38) h2::wr<uint32_t>(ptr(dst), 0, h2::rd<uint32_t>(ptr(s38), 0));
        h2::wr<uint8_t>(self, 0xEC, 1);
    }
    {
        const uint32_t eng = h2::rd<uint32_t>(h2::gp(0x006A8C64), 0x98);
        const uint32_t scene = h2::callThis<uint32_t>(0x00422270, ptr(eng));
        id = 0;
        h2::vcall<uint32_t>(ptr(scene), 34, static_cast<uint32_t>(0x00686370), &id);
    }
    uint32_t g2;
    {
        const uint32_t eng = h2::rd<uint32_t>(h2::gp(0x006A8C64), 0x98);
        g2 = h2::callThis<uint32_t>(0x00424330, ptr(eng), id);
    }
    const uint32_t vt = h2::rd<uint32_t>(ptr(g2), 0);                    // mov edi,[esi]
    const uint32_t nm = h2::callThis<uint32_t>(0x005B3060, req);
    const uint32_t eng2 = h2::rd<uint32_t>(h2::gp(0x006A8C64), 0x98);
    const uint32_t res = h2::callThis<uint32_t>(0x004206E0, ptr(eng2), static_cast<uint32_t>(0x006864F4), 0u, static_cast<uint32_t>(0x00686478), static_cast<uint32_t>(0x2A2));
    const uint32_t fn = h2::rd<uint32_t>(ptr(vt), 0x118);
    return Vf140_Call3(fn, g2, res, res, nm, 0u);
}

} // namespace h2::impl
