# SIMULACRA Apps Recreation for iOS 6 - HIATUS

# ON HIATUS UNTIL FINISHED WITH IOS 15+ 
Maintained by 049Maya, this is an unofficial, non-commercial collection of native iPhone applications inspired by SIMULACRA.

The project's goal is to preserve individual application experiences on legacy Apple hardware, recreate their original appearance and functionality where possible, and provide independently buildable source code for each port.

This project is driven by an appreciation for SIMULACRA, its fictional universe, its community, and legacy iOS software.

## Applications

| Application | Target | Release |
|---|---|---|
| [Flapee Bird](Apps/FlapeeBird/) | ARMv7, iOS 6.0 minimum. Physically tested on iPhone 5 running iOS 6.1.4 | [Flapee Bird v1.0.0](https://github.com/049Maya/simulacra-recreation-ios6/releases/tag/flapeebird-v1.0.0) |

See [Build and test](BUILD.md) for toolchain setup. Each application builds independently from its own directory.

## AI transparency and development process

Artificial intelligence has played a substantial role in the development of this project. In the interest of transparency, I want users and contributors to understand how, where, and why these tools were used.

### How AI was used

AI-assisted development tools, including ChatGPT, OpenAI Codex and Anthropic Claude, were used throughout the planning, implementation, debugging and documentation of the applications.

Their contributions include:

- Technical research into legacy iOS development and ARMv7 compatibility.
- Analysis of original reference source code and application behaviour.
- Planning application architecture and individual development stages.
- Generating and modifying native Objective-C source code.
- Translating gameplay mechanics into native iOS implementations.
- Recreating user interfaces based on original visual references.
- Investigating crashes, compatibility issues and performance bottlenecks.
- Developing automated tests, build scripts and packaging utilities.
- Preparing technical documentation and release materials, including this README.

A substantial portion of the implementation was generated or modified with AI assistance. This project is not presented as an entirely manually written codebase.

### Why AI was used

Developing applications for iOS 6 presents unique challenges, particularly when using modern development hardware and toolchains.

AI was used to help bridge the gap between modern development environments and legacy iOS APIs, accelerate implementation, investigate compatibility issues, and make a project of this scale more manageable for an individual maintainer.

The objective was not simply to generate applications, but to recreate experiences that remain functional and visually faithful on real legacy hardware.

### Human involvement and verification

Project direction, design decisions, feature requirements, development priorities and release approvals are managed by 049Maya.

Development follows an iterative process in which implementations are built locally, installed on physical hardware, evaluated and refined based on observed behaviour.

AI-generated code is not treated as inherently correct. Physical testing and automated verification are important parts of the development process.

Flapee Bird, the first published application, was physically tested on an iPhone 5 running iOS 6.1.4.

Although considerable effort has been made to ensure stability, compatibility and accuracy, bugs and differences from the original applications may remain.

## Acknowledgements

This project would not have been possible without the work, dedication and contributions of the SIMULACRA community.

Special thanks to the following asset contributors:

- **luminophorum**
- **wineliko (also known as sffont)**
- **azmi**
- **earzu**

Their work in making the original game resources accessible has been invaluable to this recreation project.

Additional thanks to the [Simulacra: Pipe Dreams contributors](https://github.com/imzahahs/game31) for making the reference source available.

A sincere thank you to the developers at **Kaigan Games** for creating SIMULACRA, its memorable fictional universe, and the experiences that inspired this project.

Finally, thank you to every member of the SIMULACRA fandom for keeping the community alive, sharing knowledge, preserving its history and continuing to celebrate the games.

This project is dedicated to the community that made it possible. ♡

## Licensing

This is a free, non-commercial community project.

049Maya licenses the independent native code under [Apache License 2.0](LICENSE). Covered reference code and modifications retain their applicable Apache 2.0 terms.

**Original artwork and audio are restricted to non-commercial use** under the [asset terms](ASSET_LICENSE.md). These resources remain the property of their respective rights holders and are not covered by the native implementation's open-source license.

Gaegu Bold is distributed under its [separate font license](Apps/FlapeeBird/Resources/Gaegu-OFL.txt).

See the [source audit](Apps/FlapeeBird/SOURCE-AUDIT.md) for additional information regarding source provenance, attribution and permission scope.

## Disclaimer

The IPAs recreated for iOS 6 are an unofficial fan project and are not affiliated with, sponsored by, or endorsed by Kaigan Games.

All original intellectual property, characters, branding, artwork and audio remain the property of their respective rights holders.

The applications are provided free of charge, without warranty. Compatibility beyond the explicitly documented devices and operating system versions is not guaranteed.
