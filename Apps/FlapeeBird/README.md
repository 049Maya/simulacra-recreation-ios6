# Flapee Bird

![Flapee Bird icon](Resources/Icon@2x.png)

Tap to fly through pipes, earn points and beat your saved best. The native port includes the animated title screen, music, sound effects, a particle trail and quick retries. Story and online service integrations are omitted.

## Install version 1.0.0

1. Download [FlapeeBird.ipa](https://github.com/049Maya/simulacra-recreation-ios6/releases/download/flapeebird-v1.0.0/FlapeeBird.ipa) and its checksum from the [release](https://github.com/049Maya/simulacra-recreation-ios6/releases/tag/flapeebird-v1.0.0).
2. Run `shasum -a 256 -c FlapeeBird.ipa.sha256` in the download folder before re-signing.
3. The archive is ad hoc signed. For stock devices, sign with a compatible Apple signing identity and matching provisioning profile, then install through a compatible Xcode device manager.

Build 11 targets ARMv7 iPhones running iOS 6.0 or later. 049Maya reports physical approval on iPhone 5 with iOS 6.1.4. Other configurations are unverified. The identifier `io.github.049maya.flapeebird` gives the app its own data container. Prototype scores do not migrate automatically.

## Build and credits

Follow the [toolchain setup](../../BUILD.md), then run `make test` and `sh package.sh` here.

Native port by 049Maya. Original game by Kaigan Games. See [Game 31](https://github.com/imzahahs/game31), [modification credits](Resources/Credits.txt), [source audit](SOURCE-AUDIT.md) and [non-commercial asset terms](../../ASSET_LICENSE.md). The approved binary retains an earlier planned repository address in its credits. This collection is the publication location.
