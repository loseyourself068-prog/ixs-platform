# IXS Platform : iss eXecutable standard

### The Executable Platform for the XISS Ecosystem

**Version:** 1.0  
**Release channel:** Stable  
**Project:** IXS Platform  
**Primary languages:** C and C++  
**Build system:** CMake  
**Architectures defined by the platform:** x86-64, ARM64, RISC-V64

---

## Overview

**IXS Platform** is an independent executable-format and development-platform project designed for the XISS ecosystem.

Its purpose is to establish a consistent foundation for executable images, application metadata, validation, integrity verification, signing, SDK development, and platform-level interoperability.

IXS is designed around a dedicated executable format rather than depending exclusively on existing executable formats.

The project also provides supporting technologies and development interfaces, including:

- IXS executable-format infrastructure.
- Executable image construction and inspection.
- Integrity verification.
- Cryptographic signing infrastructure.
- Public SDK headers.
- IZS64 API interface definitions.
- ICZ and IYS format interfaces.
- Host-side development utilities.
- CMake-based integration.
- Automated test infrastructure.

IXS Platform is designed to evolve independently of any particular operating-system kernel. Its architecture allows operating-system integration to be implemented as a separate layer.

**IXS Platform is not the ISS kernel, and it does not require ISS kernel integration to be developed as an independent project.**

---

## Project Goals

IXS Platform aims to provide:

1. A dedicated executable format for the XISS ecosystem.
2. A consistent interface for executable metadata.
3. Integrity verification and cryptographic signing.
4. A reusable development SDK.
5. C and C++ compatibility at the public-header level.
6. A foundation for future operating-system integration.
7. Architecture-aware executable metadata.
8. A modular structure that can evolve without requiring immediate kernel integration.
9. Clear boundaries between implemented functionality and future platform services.
10. A maintainable foundation for future XISS development.

---

## Architecture

IXS Platform consists of several related components.

### 1. IXS

IXS is the primary executable-format component.

It provides the infrastructure for representing, constructing, inspecting, and validating IXS executable images.

The format uses a dedicated identification sequence:

```text
IXS\x01
```

The format is designed to carry executable metadata and information required by the platform.

Defined executable attributes include:

| Attribute | Purpose |
|---|---|
| PIE | Position-independent executable metadata |
| SIGNED | Signed executable metadata |
| SYSTEM_APP | System-application classification |

The format infrastructure also includes integrity-related mechanisms and cryptographic metadata.

### 2. IZS64

IZS64 is the API interface layer associated with the IXS ecosystem.

It defines public interfaces intended to provide a consistent programming surface for platform services.

The API catalogue is organized around future platform functionality and is designed to support C and C++ development.

**Important:** Public API declarations are not automatically equivalent to implemented runtime services. Developers must consult the implementation status of each API before depending on it.

### 3. ICZ

ICZ is a format and component within the broader IXS ecosystem.

It has dedicated public interface headers and is intended to provide a standardized foundation for its associated data and application workflows.

Its complete native implementation and supported capabilities must be evaluated separately from the IXS executable-format infrastructure.

### 4. IYS

IYS is another component of the XISS executable and application ecosystem.

It has dedicated public headers and format-related interfaces.

Its complete loading, execution, and runtime behavior is a separate implementation concern and should not be assumed merely from the presence of its headers.

### 5. Host Development Tools

IXS Platform includes host-side utilities for working with IXS images.

The available tool targets include:

| Tool | Purpose |
|---|---|
| `ixs-inspect` | Inspect IXS image information |
| `ixs-verify` | Verify executable-image integrity and validation data |
| `ixs-pack` | Construct or package IXS images |
| `ixs-keygen` | Generate cryptographic key material |
| `ixs-sign` | Sign supported IXS artifacts |

Exact command-line options and supported operations should be taken from the corresponding tool documentation and command help.

---

## Executable Format

IXS is designed as a dedicated executable format for the XISS ecosystem.

### Format identification

```text
IXS\x01
```

The identification sequence distinguishes the format and its version.

### Architecture identifiers

The platform defines architecture identifiers for:

- x86-64
- ARM64
- RISC-V64

An architecture identifier in the format does not, by itself, guarantee that a complete native loader, relocation backend, or execution environment is available for that architecture.

### Executable attributes

The format defines attributes for:

- Position-independent executables.
- Signed executables.
- System applications.

### Integrity and cryptography

The project includes infrastructure associated with:

- CRC32
- SHA-512
- Ed25519
- FNV-1a import hashing

These mechanisms have different purposes:

| Mechanism | Role |
|---|---|
| CRC32 | Data-integrity error detection |
| SHA-512 | Cryptographic hashing |
| Ed25519 | Digital signatures |
| FNV-1a | Import-name hashing |

CRC32 and FNV-1a are not cryptographic security mechanisms.

Digital signatures and cryptographic hashes must be used with an appropriate trust and key-management policy.

---

## SDK

IXS Platform provides an installable CMake-based SDK structure.

The SDK includes public headers for the platform components.

The public interface areas include:

```text
include/
    ixs/

sdk/
    include/
        izs64/
        icz/
        iys/
```

The SDK is intended to provide a consistent development interface for applications and tools that integrate with supported IXS components.

### C and C++ compatibility

The project includes public-header checks for C and C++.

The C interface checks use C11.

The C++ interface checks use C++20.

These checks validate header compatibility. They should not be interpreted as proof that every declared API has a complete runtime implementation.

---

## Repository Structure

The project is organized around the core platform, SDK, tools, examples, and tests.

The following is a conceptual overview of the repository:

```text
ixs-platform/
│
├── include/
│   └── ixs/
│
├── sdk/
│   ├── include/
│   │   ├── izs64/
│   │   ├── icz/
│   │   └── iys/
│   │
│   ├── cmake/
│   ├── examples/
│   └── tests/
│
├── tools/
│   ├── ixs-inspect.cpp
│   ├── ixs-verify.cpp
│   ├── ixs-pack.cpp
│   ├── ixs-keygen.cpp
│   └── ixs-sign.cpp
│
├── tests/
│   ├── test_main.cpp
│   ├── test_adversarial.cpp
│   └── test_properties.cpp
│
└── CMakeLists.txt
```

This overview describes the principal project areas. Consult the repository itself for the complete and authoritative file tree.

---

## Requirements

The project uses the following development technologies:

- CMake
- A compatible C compiler
- A compatible C++20 compiler
- OpenSSL development libraries for the cryptographic functionality that uses OpenSSL EVP

The exact compiler and dependency versions should be taken from the build configuration and release documentation.

---

## Building

### 1. Clone the repository

```bash
git clone https://github.com/loseyourself068-prog/ixs-platform.git
cd ixs-platform/ixs-platform
```

### 2. Configure the project

```bash
cmake -S . -B build
```

### 3. Build

```bash
cmake --build build --config Release
```

### 4. Run tests

```bash
ctest --test-dir build --output-on-failure
```

A successful build does not automatically establish production readiness. Test results should be recorded for each supported compiler, operating system, and architecture.

---

## CMake Options

The project exposes build options for controlling optional components.

The documented option names include:

| Option | Purpose |
|---|---|
| `IXS_BUILD_TOOLS` | Build host development utilities |
| `IXS_BUILD_EXAMPLES` | Build SDK examples |
| `IXS_BUILD_TESTS` | Build and register tests |

For example:

```bash
cmake -S . -B build \
  -DIXS_BUILD_TOOLS=ON \
  -DIXS_BUILD_EXAMPLES=ON \
  -DIXS_BUILD_TESTS=ON
```

---

## Testing

The project contains multiple test groups.

The CMake test configuration includes:

- Format tests.
- Builder tests.
- Security-related tests.
- Widget tests.
- Runtime tests.
- Malformed-input tests.
- Relocation tests.
- Import tests.
- Manifest tests.
- I/O tests.
- Adversarial tests.
- Property tests.
- Terminal tests.
- IZS64 header compatibility tests.
- ICZ and IYS header compatibility tests.

Run the configured test suite with:

```bash
ctest --test-dir build --output-on-failure
```

### Testing limitations

The existence of a test target does not establish that every relevant security property or platform configuration has been tested.

Release maintainers should publish actual test results, including:

- Compiler and compiler version.
- Operating system.
- Target architecture.
- Build configuration.
- Test count.
- Passed and failed tests.
- Sanitizer results.
- Known limitations.

---

## Security

Security is a core design consideration of IXS Platform.

The project includes integrity verification and cryptographic signing infrastructure.

However, cryptographic primitives are only one part of a secure executable platform.

A complete deployment also requires:

- Secure private-key storage.
- Key rotation and revocation policies.
- Trust-store management.
- Signature-validation policy.
- Safe executable loading.
- Memory-permission enforcement.
- Input-validation testing.
- Architecture-specific relocation validation.
- Fuzz testing.
- Dependency review.
- Security issue handling.

### Important security notice

Do not treat the presence of Ed25519, SHA-512, or CRC32 as proof that an entire application execution environment is secure.

Do not use development keys as production signing keys.

Do not execute untrusted executable images merely because their integrity checks succeed.

A valid signature establishes a cryptographic relationship to a signing key. Trust still depends on the identity and authorization of that key.

---

## Operating-System Independence

IXS Platform is designed to be developed independently of the ISS kernel.

This separation is intentional.

The platform can provide host-side format tooling, SDK components, validation infrastructure, and development interfaces without requiring an operating-system kernel implementation.

Future operating-system integration may introduce:

- Native executable loading.
- Process creation and management.
- Memory mapping and page permissions.
- System-call integration.
- Platform service providers.
- Native application lifecycle management.

These are separate integration responsibilities.

**ISS kernel integration is not a prerequisite for the independent development of IXS Platform.**

---

## Toolchain

A complete compiler and toolchain are outside the current scope of this project.

IXS Platform focuses on the executable platform, its supporting infrastructure, and its SDK.

External compilers and development tools may be used where appropriate.

---

## Compatibility

The project defines architecture identifiers for x86-64, ARM64, and RISC-V64.

However, architecture identification and complete architecture support are not interchangeable.

A production compatibility statement should identify, for every target:

- Host operating system.
- Target architecture.
- Compiler.
- ABI compatibility.
- Relocation support.
- Loader availability.
- Runtime availability.
- Test coverage.

Only configurations with verified build and test evidence should be advertised as fully supported.

---

## Versioning

IXS Platform uses versioned releases.

The 1.0 release marks the project's intended first major stable release.

The release archive is distributed separately from the repository source.

### Release archive

```text
ixs-platform.zip
```

The archive should contain a top-level directory named:

```text
ixs-platform/
```

### Release contents

A release should include:

- Source code.
- Public headers.
- SDK files.
- Build configuration.
- Tests.
- Examples.
- Documentation.
- License information.
- Release notes.
- SHA-256 checksum.
- Dependency information.

Release checksums should be generated from the final archive itself.

---

## Project Scope

The following distinctions are important when evaluating IXS Platform.

| Component | Role |
|---|---|
| IXS | Primary executable-format infrastructure |
| IZS64 | Public API interface layer |
| ICZ | Related format and interface component |
| IYS | Related executable/application component |
| Host tools | Image inspection, packaging, verification, and signing utilities |
| SDK | Development headers and CMake integration |
| ISS integration | Future operating-system integration |
| Toolchain | Outside the current project scope |

The availability of an interface or header does not necessarily mean its complete runtime implementation is available.

Refer to the implementation documentation before relying on individual services.

---

## Roadmap

The long-term direction of IXS Platform includes:

### Platform development

- Further refinement of the IXS format.
- Expanded conformance testing.
- More complete architecture-specific support.
- Continued SDK development.
- Improved host tooling.
- More comprehensive documentation.

### Runtime development

- Native loader implementation.
- Architecture-specific relocation support.
- Runtime and process integration.
- Platform service providers.
- More complete IZS64 implementation.

### Ecosystem integration

- ICZ implementation expansion.
- IYS implementation expansion.
- Future ISS kernel integration.
- Additional XISS ecosystem compatibility.

The roadmap is not a statement that every listed capability is already implemented.

---

## Contributing

Contributions, technical reviews, bug reports, and documentation improvements are welcome.

Before submitting a contribution:

1. Explain the problem or proposed change.
2. Keep changes focused.
3. Preserve compatibility where possible.
4. Include tests for new behavior.
5. Document public API changes.
6. Avoid claiming support for unimplemented functionality.
7. Clearly identify security-sensitive changes.

For substantial architectural changes, open an issue before submitting a pull request.

---

## Reporting Security Issues

Please do not publish sensitive vulnerability details in a public issue before maintainers have had an opportunity to assess them.

Use a private security-reporting channel if one is configured for this repository.

If no private reporting channel is available, contact the project maintainer through an appropriate private method.

Security reports should include:

- Affected component.
- A concise description.
- Reproduction information.
- Potential impact.
- Suggested mitigation, if known.

---

## License

The repository-root `LICENSE` and this project's `COPYING` file contain the GNU General Public License, version 2. See the accompanying license notices for the applicable terms.

Do not assume that every third-party dependency uses the same license as IXS Platform.

Review the relevant license files and dependency notices before redistributing binaries or source packages.

---

## Production Readiness

# **IXS Platform 1.0 is declared PRODUCTION READY by the project maintainer.**

**Release status: STABLE 1.0**  
**Repository validation: PASSED**  
**CodeQL security analysis: PASSED**

The final GitHub Actions checks for the latest source revision completed successfully:

| Final check | Result |
|---|---|
| IXS Source Validation | **PASSED** |
| IXS CodeQL Security Analysis | **PASSED** |
| GitHub required checks | **All checks passed** |

All remaining repository publication checks for this release stage have passed. The source repository is published and the Stable 1.0 release designation is retained.

The production-ready designation is the project's maintainer declaration, supported by the successful checks listed above. These checks confirm the configured source-validation and CodeQL workflows; they are not a claim that every future runtime, loader, architecture, or operating-system integration has been independently certified.

For deployment, users should still verify that the specific IXS components and target configurations they rely on are implemented and supported. Future runtime and ecosystem development does not invalidate the completion of this Stable 1.0 source-release stage.

---

## A Note About the Project

IXS Platform is part of the broader XISS ecosystem.

It is being developed as an independent platform with its own format, interfaces, tools, and SDK.

The objective is to establish a foundation that can be used across future XISS operating systems without making the executable platform dependent on a single kernel implementation.

**One platform. A dedicated executable format. An extensible ecosystem.**

---

**IXS Platform 1.0**  
Part of the XISS Ecosystem.
