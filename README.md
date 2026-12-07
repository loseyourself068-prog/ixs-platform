# IXS Platform

**An open-source, cross-platform application ecosystem.**

IXS Platform is a software ecosystem designed to provide a unified foundation for application development, execution, packaging, and system integration across different operating systems and processor architectures.

## Core Components

| Component | Description |
|---|---|
| IXS | Native executable format of the platform |
| IZS64 API | Application and system API interface |
| IXS SDK | Development tools and headers for IXS applications |
| IXS Runtime | Runtime environment for IXS applications |
| ICZ | Compression and code-sharing technology |
| LUFC | Lossless, reusable code storage |
| NCOM | General-purpose lossless compression |
| IYS | Single-file application packaging format |
| IXS-Runner | Cross-platform execution environment |

## Architecture Support

The platform targets these processor architectures:

- x86-64
- ARM32 / ARM64
- RISC-V32 / RISC-V64

## Operating System Targets

- XISS
- Windows
- Linux

IXS-Runner is being developed to provide an execution environment for IXS applications on supported host operating systems.

## Design Goals

- Cross-platform compatibility
- Native application format
- Modular architecture
- Security and application isolation
- Efficient memory and resource usage
- Reusable development APIs
- Portable application packaging
- Consistent developer experience

## Project Structure

The platform is organized into independent components, allowing its SDK, APIs, runtime, packaging systems, and compatibility tools to evolve separately.

## Development Status

IXS Platform is under active development.

Some components have initial implementations or development packages, while others are still being developed and integrated. API declarations do not necessarily represent fully implemented runtime functionality.

The project is not yet a production-ready application platform. Compatibility, security, and execution behavior require further implementation and testing.

## License

See the `LICENSE` file for licensing terms.

## Project Vision

IXS Platform aims to make application development and execution more consistent across operating systems while providing a shared ecosystem for developers.

**Build once. Reach multiple platforms.**
