# Project overview
- This is a graphics application built in C++20 using Vulkan for Linux.

# Developer Instructions
- Always check the top level file structure and recursive file structure in src/ first using `ls`. 
- Always check for available packages in the root CMakeLists.txt.
- DO NOT use comments unless the logic is unclear. The code should
explain itself

# AI Instructions
- Always compact and summarise before running tasks.
- This is a British English project so no Americanisms in the code (eg.
  initialise instead of initialize).
- Use explicit and final identifiers
- Use const as much as possible

# Architecture and Design
- Data-oriented design 
    - prioritise the efficient processing of objects over their structure
- Entity-component and component-effect structures
    - Where possible effects, abilities, etc must be modular, prioritising many smaller scripts over single larger ones
- Test-driven development
    - Each feature must be modular and testable and expose parameters to be changed by humans for game feel
    - The focus on testing is not in making sure each function has a unit test but that APIs have contracts with pre- and post-conditions and invariants
- Layered architecture
    - Eg. platform, render, etc layers make resources available to the layer above as needed
- Service locator pattern
    - Interfaces are implemented for services and made available via a global service-locator singleton
- SOLID principles followed where possible

# Folder Layout (coreCommon)
- Organise by layer, not by kind. Each layer is one folder under `src/core/src/coreCommon/`
    - `types/` shared value types (eg. `ReturnCode`)
    - `services/` only the service-locator mechanism (`IService`, `ServiceLocator`)
    - `logging/`, `platform/`, ... one folder per layer
- Interfaces sit at the root of their layer folder; implementations go in a subfolder named after their backend
    - eg. `platform/iPlatformService.h`, `platform/iWindow.h`, `platform/glfw/windowGLFW.h`, `platform/linux/platformServiceLinux.h`
- A layer's `I<Layer>Service` is its public face, registered with the `ServiceLocator` and used by the layer above. Its other interfaces (eg. `IWindow`, `IInput`) are parts owned by the service and reached through it (eg. `getWindow()`), never registered directly
- Being a service is a role, not a location: `*Service` in the name means it is registered with the `ServiceLocator`; the folder says which layer it belongs to
- Dependencies point down or sideways within a layer, never up (eg. `platform/` may use `logging/` via the locator, `logging/` must not include `platform/`)
- Include with full paths from the `src/` root (eg. `#include "coreCommon/platform/iWindow.h"`); test headers are included with full paths from the `tests/` root

# Naming Conventions
- Files: camelCase matching the class they hold, interface prefix lower-cased (`ILogger` -> `iLogger.h`, `WindowGLFW` -> `windowGLFW.h`)
    - Every header has a matching `.cpp`, even if it only includes the header
- Types: PascalCase classes and structs
    - Interfaces are prefixed with `I` (`IWindow`, `ILoggerService`)
    - Implementations end with their backend (`WindowGLFW`, `InputGLFW`, `PlatformServiceLinux`)
    - Concrete classes are `final`
- Types: Enums are all caps
    - eg. KeyCodes::ESCAPE
- Functions: camelCase
    - Accessors are `getX()` / `setX()`; boolean queries are `isX()` (`isKeyPressed`, `isExitRequested`)
    - Factory/setup functions are `createX()` / `initX()`
- Variables: camelCase; private members have a trailing underscore (`window_`, `isInitialised_`)
- Namespaces: core code lives in `NS_NEBULA_CORE_BEGIN` / `NS_NEBULA_CORE_END` and uses unqualified names. Code outside the namespace (app, tests) uses the `NC::` alias from `namespaces.h`; never redeclare it per file

# Building
- Run `cmake -G Ninja -B build -DCMAKE_BUILD_TYPE=Debug` then `cmake --build build` (or `make`).

# Testing
- doctest is used for testing. Tests live in `src/core/tests/`, mirroring the layout of `src/core/src/`.
- Contract-style tests are used with pre- and post-conditions and invariants.
- To run tests run `./build/bin/nebula-engine-core-tests` (or `make test`)
- Test files: `test<File>.h` holds the tests; `test<File>.cpp` only includes it and is listed in `src/core/tests/CMakeLists.txt`
- Interface contracts: `TEST_CASE_TEMPLATE_DEFINE("<Interface> contract", Fixture, <interface>_contract)` in `test<Interface>.h` (eg. `iwindow_contract`)
    - Each implementation runs it with `TEST_CASE_TEMPLATE_INVOKE` in its own test header
    - Behaviour specific to an implementation goes in `TEST_CASE("<Implementation> contract")` in the same header
- SUBCASE names start with `Pre-condition: `, `Post-condition: ` or `Invariant: `
- Pre-conditions are enforced in production code with `assert`, with a message starting `Pre-condition: `
- Fakes live in `src/core/tests/fakes/` and are named `Fake<Name>`
    - Fake services derive from `FakeService<Interface>`, which exposes the interface as `::Interface`
    - Fakes must honour the contracts of the interface they fake
    - `ScopedFake<Name>` RAII guards register a fake with the `ServiceLocator` and restore the previous one on destruction

# Debugging
- When debugging graphics pipelines used take screenshots of the application.
- Use RenderDoc.
