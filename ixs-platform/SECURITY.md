# Security policy

IXS is a developer preview. Do not rely on this snapshot as a production security boundary or as a complete executable sandbox.

## Reporting a vulnerability

Please use GitHub's private vulnerability reporting / Security Advisories feature for this repository when it is enabled. If private reporting is unavailable, contact the repository maintainer through the repository's GitHub account and request a private disclosure channel. Do not publish exploit details before a fix or mitigation can be coordinated.

## Scope notes

The host toolkit validates and manipulates IXS container data, but it does not execute programs or enforce an operating-system process sandbox. The IZS64, CryptoCore, and Platform Sync declaration sets are not runtime implementations. ICZ/IYS reference tooling is Python-based. Security reports should identify the exact component, version/commit, input type, and reproducible impact without including private keys or personal data.
