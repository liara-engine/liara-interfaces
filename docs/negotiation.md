---
title: Self-description and negotiation
description: The one entry point every module exports, the compatibility rule applied to what it reports, and the three outcomes a host acts on.
sidebar:
  order: 7
---

## Every module describes itself

One entry point, the same shape in every module.

```c
typedef struct liara_module_info_t {
    uint32_t    struct_version;      // = LIARA_MODULE_INFO_VERSION
    uint32_t    abi_version;         // the ABI the module was compiled against
    uint32_t    module_version;      // the module's own version
    uint32_t    abi_prerelease;      // alpha number of abi_version, 0 for a final version
    const char* module_name;         // human-readable module name
    const char* abi_version_str;     // "major.minor.patch" of abi_version, plus "-alpha.N"
    const char* module_version_str;  // "major.minor.patch" of module_version, plus "-alpha.N"
} liara_module_info_t;

#define LIARA_MODULE_INFO_VERSION 1U

const liara_module_info_t* liara_<module>_info(void);
```

The two version fields are not interchangeable, and confusing them is the mistake this struct exists to prevent. `abi_version` is the contract the module was built against, and it is what a host checks first, before trusting anything else the module reports. `module_version` is the module's own semantic version, tracked per repository and shown to users, and it plays no part in compatibility.

The contract of `liara_<module>_info()`:

It returns a pointer to a static instance with process lifetime. The caller does not own it, never frees it, and never gets null back.

`module_name`, `abi_version_str` and `module_version_str` point at static string literals borrowed for the module's lifetime. They exist so a host can print a version without unpacking anything, and the module's own alpha number appears nowhere else.

`abi_prerelease` is part of the contract the module was built against, and a host reads it together with `abi_version`. A module sets it to `LIARA_ABI_VERSION_PRERELEASE`, never to a literal.

The struct is itself a [versioned struct](./breaking-changes/#versioned-structs), with `struct_version` first, so appending fields in a later minor keeps older callers binary-compatible.

It carries data only. A function pointer is never added to it, because dispatch across the boundary goes through named `extern "C"` functions rather than a table, for the reasons under [anti-patterns](./anti-patterns/).

A scalar accessor exists alongside it and is kept even though `info()` covers it, for a pre-check that reads nothing but the ABI word:

```c
uint32_t liara_<module>_abi_version(void);
```

It cannot tell an alpha from its final version, so it is no substitute for `info()` in the negotiation itself.

## The compatibility rule

Compatibility compares a provided version against a required one, through one function in `liara/abi_version.h`.

```c
// Does `provided` satisfy what `required` asks for?
liara_version_compat_t liara_version_provides(uint32_t provided, uint32_t required);
```

Between two final versions, applied in order:

1. **Identical versions are `EXACT`.** Nothing else is tested.
2. **Different majors are never compatible.** Major encodes breaking change, and no minor or patch bridges it.
3. **If either side is a 0.0.x version, only exact equality is compatible.** Pre-0.1 is the Phase 0 playground and promises nothing in either direction, so a 0.0.x version neither satisfies nor is satisfied by anything but itself.
4. **While the major is 0, the minors must be equal, and the provided patch must be at or above the required one.** Before 1.0.0 a breaking change raises the minor and an addition raises the patch, so 0.4.0 does not satisfy 0.3.0, and 0.3.0 may lack a function that 0.3.1 declares.
5. **From 1.0.0, a provided minor at or above the required minor is `COMPATIBLE`, and below it is `INCOMPATIBLE`.** Minor bumps are additive there, so a newer provider satisfies an older requirement.

Rule 4 is rule 5 moved down one component, which is how Cargo reads a 0.x version too. [ADR 0022](https://liara-engine.liara-engine-documentation.workers.dev/liara/latest/guides/adr/0022-staying-on-0x-until-the-contract-is-stable/) records why it was missing until ABI 0.3.0. A patch that only touches documentation is refused like any other when the provider is the older side, because a version number does not say what a patch contains.

Rule 3 is the strictest of the readings available. The alternative, comparing 0.0.x versions by their patch as rule 4 does, would let a playground version pass silently for a released one, and the failure would surface as undefined behavior at a layout mismatch rather than as a refusal at load time.

The argument order is load-bearing and easy to invert, which is why the parameters are named `provided` and `required` rather than being two anonymous `uint32_t`. At the most common call site a wrapper removes the hazard entirely:

```c
// Is the module compatible with the ABI this caller was compiled against?
liara_version_compat_t liara_abi_is_compatible(uint32_t module_abi, uint32_t module_abi_prerelease);
```

### Pre-releases

An ABI version may be an alpha, `2.0.0-alpha.1`. **An alpha is compatible with itself and nothing else**, not with another alpha of the same version, and not with the final one. Breaking changes land between two alphas without raising the version, so nothing weaker would be true.

The packed word is the same for all of them, which is why the number travels beside it, in `abi_prerelease`. This rule is tested before the five above, and applies as soon as either side has a number:

```c
liara_version_compat_t liara_version_provides_prerelease(uint32_t provided, uint32_t provided_prerelease,
                                                         uint32_t required, uint32_t required_prerelease);
```

`liara_abi_is_compatible` goes through it. Calling `liara_version_provides` on the version words alone answers `EXACT` for two alphas that may share no layout at all. [ADR 0020](https://liara-engine.liara-engine-documentation.workers.dev/liara/latest/guides/adr/0020-pre-releases-between-two-abi-versions/) records the reasoning.

## Three outcomes

```c
typedef enum liara_version_compat {
    LIARA_VERSION_COMPAT_EXACT        = 0,  // identical
    LIARA_VERSION_COMPAT_COMPATIBLE   = 1,  // provider newer minor, or newer patch in 0.x; fully usable
    LIARA_VERSION_COMPAT_INCOMPATIBLE = 3,  // breaking difference, older provider, or 0.0.x or alpha inequality
} liara_version_compat_t;
```

`EXACT` and `COMPATIBLE` both mean proceed. Under `COMPATIBLE` the provider is newer than required without a breaking change in between, so everything the host calls exists.

`INCOMPATIBLE` means refuse. A breaking change separates the two versions, the provider is the older one, or a 0.0.x version or an alpha was not matched exactly.

The value 2 was `DEGRADED`, which let an older minor through with some of its functions missing. [ADR 0011](https://liara-engine.liara-engine-documentation.workers.dev/liara/latest/guides/adr/0011-removing-the-degraded-compatibility-state/) removed it, and the number is not reused.

From 1.0.0, patch never affects the outcome: it is documentation and comments and is ignored entirely. Below it, patch counts. Under rule 4 it carries the additions, so an older provided patch is refused. Under rule 3, equality is exact and therefore includes patch, which is the point: in the playground, two patches apart is as good as unrelated.

## Who runs it

The host, meaning the launcher today and the editor later. The core neither loads nor version-checks a sibling, which is [ADR 0003](https://liara-engine.liara-engine-documentation.workers.dev/liara/latest/guides/adr/0003-the-host-composes-modules/).

Both lookup paths exist today and the preset chooses between them. Under a linked build the host calls each module's entry point directly at static-link time. Under the `-runtime` presets it opens the shared libraries with `dlopen` or `LoadLibrary` and resolves `liara_<module>_info` by name. The negotiation logic is identical in both, and only the lookup differs.
