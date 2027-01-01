---
title: Changelog
description: The changelog for the Liara engine, with links to the GitHub compare view for each version.
sidebar:
    order: 1
---

# Changelog

## [0.3.0](https://github.com/liara-engine/liara-interfaces/compare/v0.2.5...v0.3.0) (2027-01-01)


### ⚠ BREAKING CHANGES

* **version:** liara_version_provides, and liara_abi_is_compatible through it, answer INCOMPATIBLE for two 0.x versions whose minors differ, and for a provided 0.x patch older than the required one.
* **version:** liara_module_info_t::reserved is renamed abi_prerelease, to be set to LIARA_ABI_VERSION_PRERELEASE, and liara_abi_is_compatible takes the module's abi_prerelease as a second argument.
* liara_render_packet_t is replaced by a packet of views (LIARA_RENDER_PACKET_VERSION 2) whose drawables reference meshes uploaded through liara_renderer_mesh_upload; liara_core_draw_mesh is added.
* liara_renderer_create takes a const liara_renderer_create_info_t* before its output parameter.
* **core,renderer:** liara_core_destroy and liara_renderer_destroy return void instead of liara_result_t and take a non-const handle. A caller that checked the return value no longer compiles.
* remove DEGRADED compatibility state ([#34](https://github.com/liara-engine/liara-interfaces/issues/34))
* **core:** and call liara_core_update once per tick.

### Features

* add entry point definitions for runtime loading of modules ([#35](https://github.com/liara-engine/liara-interfaces/issues/35)) ([a8b8bd3](https://github.com/liara-engine/liara-interfaces/commit/a8b8bd3186b396b326f8133353f3c75ec58753a7))
* an experimental render packet of views and mesh references, and mesh upload ([#41](https://github.com/liara-engine/liara-interfaces/issues/41)) ([c71438b](https://github.com/liara-engine/liara-interfaces/commit/c71438be61eba88e529abb707f0b8a2f2547a481))
* **core:** remove the provisional loop entry points ([#33](https://github.com/liara-engine/liara-interfaces/issues/33)) ([afb9ce8](https://github.com/liara-engine/liara-interfaces/commit/afb9ce8456e0e63fb5b9220dae824d74b43380ed))
* document renderer creation failures and the unknown-code rule ([#39](https://github.com/liara-engine/liara-interfaces/issues/39)) ([d959fa0](https://github.com/liara-engine/liara-interfaces/commit/d959fa026c823b742e6498fb7db0cbd3e01a0ab2))
* give renderer creation a create-info, and add presentation result codes ([#40](https://github.com/liara-engine/liara-interfaces/issues/40)) ([f800fff](https://github.com/liara-engine/liara-interfaces/commit/f800fff46051a53c0f6eeae6a91b637ab2477593))
* **platform:** add platform lifecycle, and time and signal entry points ([#37](https://github.com/liara-engine/liara-interfaces/issues/37)) ([28e6796](https://github.com/liara-engine/liara-interfaces/commit/28e67969a1aac696af5e06ed75ce676e0ae11b6e))
* **platform:** declare the platform module namespace ([#31](https://github.com/liara-engine/liara-interfaces/issues/31)) ([b548532](https://github.com/liara-engine/liara-interfaces/commit/b548532ff98b22fab7d5f721cbc7aa8cefa7b819))
* **platform:** windows, their native handle and events ([#38](https://github.com/liara-engine/liara-interfaces/issues/38)) ([679ab76](https://github.com/liara-engine/liara-interfaces/commit/679ab76d0e02bdd6389543a61dad8999a53f1ba6))
* remove DEGRADED compatibility state ([#34](https://github.com/liara-engine/liara-interfaces/issues/34)) ([db11f6d](https://github.com/liara-engine/liara-interfaces/commit/db11f6d0f04e55821e393f28ad7ea8316e18a414))
* tell the renderer its window was resized ([#42](https://github.com/liara-engine/liara-interfaces/issues/42)) ([76d2739](https://github.com/liara-engine/liara-interfaces/commit/76d2739fc5c8c18ec01520e126c5227943126256))
* **version:** tell ABI alphas apart in the negotiation ([#43](https://github.com/liara-engine/liara-interfaces/issues/43)) ([0500ee1](https://github.com/liara-engine/liara-interfaces/commit/0500ee169a6a9a56abae72768d2ffe08170b7da5))


### Bug Fixes

* **version:** refuse a different minor while the major is 0 ([#45](https://github.com/liara-engine/liara-interfaces/issues/45)) ([8015fc1](https://github.com/liara-engine/liara-interfaces/commit/8015fc18cef6ce9be48d43c2accf72d98b625a47))


### Code Refactoring

* **core,renderer:** destroy returns void and takes a mutable handle ([#36](https://github.com/liara-engine/liara-interfaces/issues/36)) ([c20d8ae](https://github.com/liara-engine/liara-interfaces/commit/c20d8ae816e2953a78a4894dec60c30db220b516))

## [0.2.5](https://github.com/liara-engine/liara-interfaces/compare/v0.2.4...v0.2.5) (2026-09-20)


### Bug Fixes

* **ci:** remove main branch trigger since push to main is now refused ([5b6bbbd](https://github.com/liara-engine/liara-interfaces/commit/5b6bbbdb33706ec7801e1fd2da87981146f202d6))
* **ci:** remove main branch trigger since push to main is now refused ([f3219af](https://github.com/liara-engine/liara-interfaces/commit/f3219af9a8314f3217272d008edc45ed4485d9b8))
* **clang-tidy:** adjust header filter regex and update checks ([970f56a](https://github.com/liara-engine/liara-interfaces/commit/970f56a6b71fb3ace51339991adf212763d48015))

## [0.2.4](https://github.com/liara-engine/liara-interfaces/compare/v0.2.3...v0.2.4) (2026-09-17)


### Bug Fixes

* **release:** add ninja-build ([730fcb6](https://github.com/liara-engine/liara-interfaces/commit/730fcb643e4d545edc565d3a0da77739018c3fd3))
* **release:** uncomment conditional checks and clean up artifact upload steps ([31458dc](https://github.com/liara-engine/liara-interfaces/commit/31458dc159b5af2c801c3a6497af4be117ad536c))
* **release:** update paths for liara_abi_oracle in build and upload steps ([b9dae4d](https://github.com/liara-engine/liara-interfaces/commit/b9dae4d21e10bf190d43f57e4d565d60b87defa2))
* **release:** update release-please.yml to install clang-18 ([afd7e0c](https://github.com/liara-engine/liara-interfaces/commit/afd7e0c38d4538737e8fcc1bd1fd1a2ffcaa6a3f))
* **release:** update repository path and adjust build steps in release workflow ([17bd47f](https://github.com/liara-engine/liara-interfaces/commit/17bd47f51aa5d22da0f84e00605b390e1eafe530))

## [0.2.3](https://github.com/liara-engine/liara-interfaces/compare/v0.2.2...v0.2.3) (2026-09-01)


### Bug Fixes

* **release:** update release workflow to use CMake presets ([81b4d45](https://github.com/liara-engine/liara-interfaces/commit/81b4d456d17c851511de56a093fe783225f1e1cb))

## [0.2.2](https://github.com/liara-engine/liara-interfaces/compare/v0.2.1...v0.2.2) (2026-09-01)


### Features

* **abi_oracle:** add ABI compatibility checker ([d2aaeba](https://github.com/liara-engine/liara-interfaces/commit/d2aaeba53950738c1ccfe8841892ff0d854d7e54))


### Bug Fixes

* **manifest:** update schema URL and version for module manifest v2 ([13d19e9](https://github.com/liara-engine/liara-interfaces/commit/13d19e90879ea2b71579d3f0bb5a30e897c983e7))

## [0.2.1](https://github.com/liara-engine/liara-interfaces/compare/v0.2.0...v0.2.1) (2026-08-07)


### Features

* **ci:** update workflows to use v1 version of .github, complete CI with lint and test ([#18](https://github.com/liara-engine/liara-interfaces/issues/18)) ([9c66018](https://github.com/liara-engine/liara-interfaces/commit/9c660187616b0668390c61fffc4f30362c69829a))
* enhance CI workflows and improve documentation clarity ([#23](https://github.com/liara-engine/liara-interfaces/issues/23)) ([146e51f](https://github.com/liara-engine/liara-interfaces/commit/146e51f18ded980454e62c614689ca7e72dfdd92))


### Bug Fixes

* **tests:** add conditional checks for cross-language tests on Windows ([1962f68](https://github.com/liara-engine/liara-interfaces/commit/1962f680077a19bcb52ae9094a1d29587092f8a7))

## [0.2.0](https://github.com/liara-engine/liara-interfaces/compare/v0.1.1...v0.2.0) (2026-08-04)


### ⚠ BREAKING CHANGES

* portability ([#19](https://github.com/liara-engine/liara-interfaces/issues/19))
* **private_utils:** remove redundant API visibility macros for cleaner code
* liara_result replaced by liara_result_t, all functions deprecated in v0.1.1 removed

### Features

* add LIARA_TYPEDEF_STRUCT macro for struct type definitions ([19f9c58](https://github.com/liara-engine/liara-interfaces/commit/19f9c58b8d7e12556048adfcc2a45a80c135e47d))
* **manifest:** add new version entry for 0.2.0 with ABI compatibility ([094e375](https://github.com/liara-engine/liara-interfaces/commit/094e375a46271f564bef9562aeb28478e9a83410))
* portability ([#19](https://github.com/liara-engine/liara-interfaces/issues/19)) ([b95993b](https://github.com/liara-engine/liara-interfaces/commit/b95993b840e3be08eaf5093b11461093416d15db))


### Bug Fixes

* **clang-tidy:** refine checks and add readability rules for better code quality ([665dc77](https://github.com/liara-engine/liara-interfaces/commit/665dc7799d6e2d68b388a7779dd699c4d48beaab))
* **cmake:** GNUInstallDirs and set export name for liara_interfaces ([2ed2375](https://github.com/liara-engine/liara-interfaces/commit/2ed2375783eeaf144db374d03e27c3a03494b476))
* include private_utils.h in packet and modules headers ([b4b278a](https://github.com/liara-engine/liara-interfaces/commit/b4b278af5c8d2ab1bd610c467aea483d0e64e9bb))


### Code Refactoring

* **private_utils:** remove redundant API visibility macros for cleaner code ([df4676b](https://github.com/liara-engine/liara-interfaces/commit/df4676ba94a924cf3ab6c56f380efd8ff0acfbe7))
* replace deprecated liara_result with liara_result_t in core and renderer APIs ([#11](https://github.com/liara-engine/liara-interfaces/issues/11)) ([d5f4fd4](https://github.com/liara-engine/liara-interfaces/commit/d5f4fd4234d9f0a5a62665133314e915cf296d84))

## [0.1.1](https://github.com/liara-engine/liara-interfaces/compare/v0.1.0...v0.1.1) (2026-07-28)


### Features

* interfaces result t and version compare ([#9](https://github.com/liara-engine/liara-interfaces/issues/9)) ([ca6c8eb](https://github.com/liara-engine/liara-interfaces/commit/ca6c8ebb8269c543c51ac45bb0e2152b7944a165))
* **renderer:** add render packet ([#10](https://github.com/liara-engine/liara-interfaces/issues/10)) ([1992902](https://github.com/liara-engine/liara-interfaces/commit/1992902b442932cefcbe360d69589a92f2bd23af))
* Standardize macros, improve documentation, and enhance ABI features ([#7](https://github.com/liara-engine/liara-interfaces/issues/7)) ([6be3e0a](https://github.com/liara-engine/liara-interfaces/commit/6be3e0afec1613c772d84212f1ae20a57716eb31))

## [0.1.0](https://github.com/liara-engine/liara-interfaces/compare/v0.0.1...v0.1.0) (2026-07-18)


### ⚠ BREAKING CHANGES

* **version:** liara_try_make_version now return liara_result, 0 is now a success

### Features

* **abi:** introduce LIARA_STATIC_ASSERT ([f388fe3](https://github.com/liara-engine/liara-interfaces/commit/f388fe3429ea88fe899b20a57e7e1d832f6ec9dc))
* **ci:** add CI workflow ([#6](https://github.com/liara-engine/liara-interfaces/issues/6)) ([e6ea14e](https://github.com/liara-engine/liara-interfaces/commit/e6ea14e59b5a2afc228e05ef0c663d9aba6d11f7))
* **core:** add a first very basic Liara core API ([bb90517](https://github.com/liara-engine/liara-interfaces/commit/bb90517be2297d3e7dcf090826235e8f6c6852c2))
* **manifest:** update ABI compatibility for versions 0.0.1 and 0.1.0 ([cc35622](https://github.com/liara-engine/liara-interfaces/commit/cc3562211d09cd7b8fda82e9df554f4b822f35d5))
* **renderer:** add a first very basic Liara renderer API (console only) ([0809a0a](https://github.com/liara-engine/liara-interfaces/commit/0809a0abf3da9ada61517013f4a817658a9654d4))
* **renderer:** add functions to retrieve renderer version and println ([1f990a9](https://github.com/liara-engine/liara-interfaces/commit/1f990a97c69000f73661534831a29fd161590224))
* **renderer:** update renderer functions to return liara_result for better error handling ([06450ac](https://github.com/liara-engine/liara-interfaces/commit/06450aca44213f3dfdb54831377f70ac0d49797e))
* **result:** add liara_result type and error code definitions ([62815b2](https://github.com/liara-engine/liara-interfaces/commit/62815b279fb4676b1211467ecd59ca238d4f0d81))
* **version:** update liara_try_make_version to return error codes for null pointer and out of range values ([d5fabd6](https://github.com/liara-engine/liara-interfaces/commit/d5fabd6464f9936e64354e099b8dae695eda11ee))


### Bug Fixes

* **format:** update clang-format and clang-tidy ([d8dd48e](https://github.com/liara-engine/liara-interfaces/commit/d8dd48e5f9cd4185224c62fce1c2206cf5528ff5))
* **renderer:** add missing liara result include ([68dfb3c](https://github.com/liara-engine/liara-interfaces/commit/68dfb3c1bfa4a6ed9384b1c5e5cf67feb75f153b))

## 0.0.1 (2026-07-15)


### Features

* **abi:** add Liara ABI version definition and compatibility functions ([ca4e3cc](https://github.com/liara-engine/liara-interfaces/commit/ca4e3cc4a6367a38df0ac2aefa4b1cd6cf094536))
* add versioning macros for Liara project ([224f980](https://github.com/liara-engine/liara-interfaces/commit/224f9809de1f678093f338beaf2e0ff6f53e5c87))
* **docs:** add alias for thread safety in Doxyfile ([4f19c4e](https://github.com/liara-engine/liara-interfaces/commit/4f19c4e86e3e607d2681013287a86bbb16bcc018))
* **docs:** add initial book configuration for user guide ([83167a8](https://github.com/liara-engine/liara-interfaces/commit/83167a89519651d23a67c7b250782eefef0d1b27))
* **docs:** add initial documentation module configuration ([2d16b58](https://github.com/liara-engine/liara-interfaces/commit/2d16b58c00eb7dbb37b2753c6aafcddeb52dadc9))
* **docs:** add project icon and enable code folding in Doxyfile ([cc1bbe8](https://github.com/liara-engine/liara-interfaces/commit/cc1bbe8e33196d823c84d152e5645c8e0d933f01))
* **docs:** add workflows for documentation preview and cleanup on pull requests ([ce72c58](https://github.com/liara-engine/liara-interfaces/commit/ce72c58e728b910823050220d6f7dd3da116cc62))
* enhance versioning system with detailed macros and inline functions ([ad37dbf](https://github.com/liara-engine/liara-interfaces/commit/ad37dbfb41c04bd075f1f3febb26b43f55a7d329))
* **manifest:** add initial module manifest ([f019313](https://github.com/liara-engine/liara-interfaces/commit/f0193131bf09c99854b7ad3faa3f4bd547fa1156))
* **release:** add configuration files for release-please automation ([f11fdf2](https://github.com/liara-engine/liara-interfaces/commit/f11fdf2d7baa8b49ea7a0aade429ef85a58f5138))
* **release:** update release-please configuration for pre-major versioning ([9b6068d](https://github.com/liara-engine/liara-interfaces/commit/9b6068d19a3cc67b603aca50b420ec6056be1bb5))
* **tests:** add platform-specific Zig and Rust test commands ([a4e6ad4](https://github.com/liara-engine/liara-interfaces/commit/a4e6ad4d1ea711ff84519d3336fa58196e36bf60))
* **version:** enhance version handling with safety checks and new comparison functions ([5c1fc9a](https://github.com/liara-engine/liara-interfaces/commit/5c1fc9a393d191e236e7fe84e89a2fdcbcdbb75c))
* **versioning:** automate version management with generated config header ([3cf4e4f](https://github.com/liara-engine/liara-interfaces/commit/3cf4e4f2ea1f9b1df0b709d40d55795d3d8493c8))


### Bug Fixes

* add extern "C" linkage for versioning macros in version.h ([dd50268](https://github.com/liara-engine/liara-interfaces/commit/dd5026895c73392543308e24dcdec2fbd4b6ceff))
* **docs:** update Doxyfile output directory and resource paths ([93f4da2](https://github.com/liara-engine/liara-interfaces/commit/93f4da21cfe17b3543c07499fd3ced514499bac4))
* **docs:** update image reference in documentation workflow to fix a typo ([a343e18](https://github.com/liara-engine/liara-interfaces/commit/a343e18f8c0da1275d93278e8674471932ee98fe))
* **docs:** update links in documentation for consistency and accuracy ([5d4006b](https://github.com/liara-engine/liara-interfaces/commit/5d4006bfdca8083d7c9c97e2880897ba0d888e61))
* **docs:** update permissions for packages in docs-preview.yml ([52e984d](https://github.com/liara-engine/liara-interfaces/commit/52e984d65440399a3c3e58d1526c4830875c244e))
* **docs:** update permissions for preview workflow in docs-preview.yml ([64b842e](https://github.com/liara-engine/liara-interfaces/commit/64b842ebff5403b8613662eb191b7fdc674caa13))
* **docs:** update repository URLs and add navbar configuration file ([6486d07](https://github.com/liara-engine/liara-interfaces/commit/6486d07ea68dcf5760dec466b43c2e62af0bcace))
* **doxygen:** fix thread safety annotations and formatting in Doxyfile ([#2](https://github.com/liara-engine/liara-interfaces/issues/2)) ([d63e9da](https://github.com/liara-engine/liara-interfaces/commit/d63e9dacef718439b9e2d602cb117c22e3cf51cc))
* fix project name and input paths in Doxyfile ([ff77761](https://github.com/liara-engine/liara-interfaces/commit/ff77761f08414a35ce036c97d6115a51209bdccb))
* **test:** update patch version to 1 in each test ([39b5196](https://github.com/liara-engine/liara-interfaces/commit/39b5196b127e317f5ddeda1b73dc83efb1154f93))
* update CMakeLists.txt for conditional C and C++ standard settings ([651fbec](https://github.com/liara-engine/liara-interfaces/commit/651fbec6271ba882d3ef0d2b1aae24c216ad8dad))
