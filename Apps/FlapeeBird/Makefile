THEOS ?= $(HOME)/theos
ARCHS = armv7
TARGET = iphone:clang:8.1:6.0
include $(THEOS)/makefiles/common.mk
APPLICATION_NAME = FlapeeBird
FlapeeBird_FILES = main.m Game.c Soundtrack.m
FlapeeBird_FRAMEWORKS = UIKit Foundation QuartzCore CoreGraphics AVFoundation
FlapeeBird_CFLAGS = -ffp-contract=off
main.m_CFLAGS = -marm
# Keep Objective-C IMPs in ARM state with this linker on iOS 6.
Soundtrack.m_CFLAGS = -marm
include $(THEOS_MAKE_PATH)/application.mk

.PHONY: test
test:
	@mkdir -p .theos
	xcrun --sdk macosx clang -std=c11 -Wall -Wextra -Werror -ffp-contract=off -fsanitize=address,undefined Game.c Tests.c -o .theos/tests
	.theos/tests
	xcrun --sdk macosx clang -framework Foundation BestTests.m -o .theos/best-tests
	@suite=io.github.049maya.flapeebird.tests.$$(uuidgen); .theos/best-tests $$suite && .theos/best-tests $$suite read
	@set -e; for suite in Audio Fidelity Flash Title; do \
	  xcrun --sdk macosx clang -ffp-contract=off $${suite}Tests.c Game.c -o .theos/$$suite; \
	  .theos/$$suite; \
	done
