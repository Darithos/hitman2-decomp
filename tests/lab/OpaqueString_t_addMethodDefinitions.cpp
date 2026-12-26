// Differential test: OpaqueString_t_addMethodDefinitions (0x005E0740). Mocks: 0x005DF170 addMethod (__thiscall on the list, RET 0xC, 3 args; sets
// list->0x0C to a scripted 0 / non-zero so both branches of every step run), 0x005E0700 registerCallMethod (RET 4, logs ECX too), 0x005DE720 base
// addMethodDefinitions (__thiscall, RET 4; its result is EAX). EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/OpaqueString_t_addMethodDefinitions.cpp"

namespace {
uint8_t* g_uicStrList = nullptr;
uint32_t __fastcall UicStrAddMethod(void* self, void*, uint32_t a, uint32_t b, uint32_t d) {
    lab::rec(0x005DF170, self, a, b, d);
    const uint32_t r = lab::ret32();
    g_uicStrList[0x0C] = (r & 0x100) ? (uint8_t)(r >> 16) : 0;
    return r;
}
} // namespace

LAB_TEST(0x005E0740, 476, OpaqueString_t_addMethodDefinitions) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = reinterpret_cast<Fn>(0x005E0740);
    lab::CallMocks cm;
    cm.mock(0x005DF170, (void*)&UicStrAddMethod);
    cm.mock(0x005E0700, (void*)&lab::MockU32<0x005E0700, uint32_t>::fn);
    cm.mock(0x005DE720, (void*)&lab::MockU32<0x005DE720, uint32_t>::fn);
    cm.sites({0x005E0759, 0x005E076C, 0x005E0782, 0x005E0795, 0x005E07AB, 0x005E07BE, 0x005E07D4, 0x005E07E7, 0x005E07FD, 0x005E0810, 0x005E0826,
              0x005E0839, 0x005E084F, 0x005E0862, 0x005E0878, 0x005E088B, 0x005E08A1, 0x005E08B4, 0x005E08CA, 0x005E08DD, 0x005E08F3, 0x005E0906,
              0x005E0912});
    if (!cm.ok()) { c.fail("call mock setup"); return; }
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t list[0x20];
    g_uicStrList = list;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(list, sizeof list);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, list, sizeof list);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, list); },
                  [&] { return h2::impl::OpaqueString_t_addMethodDefinitions(self, nullptr, list); });
    }
}
