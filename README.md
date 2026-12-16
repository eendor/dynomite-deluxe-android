# Dynomite Deluxe for Android

Unofficial Android port of Dynomite Deluxe. It runs the original game engine recompiled from Windows x86 to ARM, with Vulkan rendering and Android touch and keyboard support.

[Download v1.0.0](https://github.com/eendor/dynomite-deluxe-android/releases/tag/v1.0.0)

## Requirements

- Android 8.0 or later, Vulkan 1.0, and either ARM64 or ARMv7 with NEON.
- Landscape orientation. The port stretches the original 640×480 game view across the display rather than cropping it. The original art is not remastered.

## Controls

- Tap to click. Drag to aim, then lift your finger to fire. The game's aim guide is visible; the mouse pointer is hidden.
- Briefly tap with two fingers to right-click. Hold two fingers or hold the top-right corner for roughly 0.8 seconds and release to toggle the keyboard.
- Text fields open the keyboard automatically. Done confirms text; Back hides the keyboard or sends Escape if it is already hidden.
- The APK works offline and does not request network or storage permissions.

## Source in this repository

This repository contains selected Android input and graphics support code and synthetic test examples, not the complete build tree. It does not contain original Windows executables or assets, translated game sources, or signing material. The installable APK is attached to the release, not checked into Git.

Dynomite Deluxe is originally by PopCap Games. This is an unofficial port and is not endorsed by PopCap. See [third-party notices](THIRD_PARTY_NOTICES.txt) for libraries used in the APK.
