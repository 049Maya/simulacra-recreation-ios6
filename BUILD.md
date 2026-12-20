# Build and test

Use macOS with Xcode command line tools, a working [Theos installation](https://theos.dev/), an ARMv7-capable compiler and linker, and your own compatible iPhoneOS 8.1 SDK. Place the SDK at `$THEOS/sdks/iPhoneOS8.1.sdk`. The default Theos directory is `$HOME/theos`. Set THEOS to your installation path if different. Apple SDKs and system frameworks are external dependencies governed by Apple's terms.

From the repository root, run

```sh
export THEOS="${THEOS:-$HOME/theos}"
cd Apps/FlapeeBird
make test
sh package.sh
```

Tests run on the Mac. Packaging rebuilds the ARMv7 executable, checks the property list, applies a local ad hoc signature, verifies the signature and architecture, and checks ZIP integrity. The resulting FlapeeBird.ipa is a local build. Signing and archive metadata can change its digest. The published checksum applies to the approved release download only.
