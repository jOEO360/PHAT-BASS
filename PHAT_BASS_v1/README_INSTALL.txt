PHAT BASS v1.0 - SOURCE PROJECT
Target: Intel MacBook Pro (2015), macOS Monterey, Logic Pro AU

IMPORTANT
---------
This download is the plugin SOURCE project, not a precompiled .component.
A native macOS AU binary must be built on your Mac. The included script
does that and copies the result into your user Audio Units Components folder.

WHAT IT IS
----------
PHAT BASS is a lightweight saw-based bass instrument with:
- PHAT: saw body / fundamental weight
- THROAT: moving vowel-like resonance
- SIZZLE: upper harmonics
- GRIT: saturation
- WOBBLE: modulation speed/depth
- SUB: sine sub level
- LEVEL: output

It accepts MIDI notes and supports five factory programs:
PHAT SAW, DIRTY LECCY, THROAT RIPPER, ACID GRIND, SIZZLE BASS.

BUILD REQUIREMENTS
------------------
- macOS Monterey
- Xcode Command Line Tools
- CMake (brew install cmake)
- Internet connection for the first build (downloads JUCE 7.0.12)

BUILD AND INSTALL
-----------------
1. Unzip PHAT_BASS_v1.zip somewhere in your home folder.
2. Open Terminal and run:
     xcode-select --install
   (If already installed, continue.)
3. Install CMake if needed:
     brew install cmake
4. In Finder, right-click build_monterey_intel.command and choose Open.
   Or in Terminal:
     cd /path/to/PHAT_BASS_v1
     chmod +x build_monterey_intel.command
     ./build_monterey_intel.command
5. Wait for the build to finish. The first build downloads JUCE.
6. Restart Logic Pro.
7. Create a Software Instrument track and select:
     AU Instruments > PHAT Audio > PHAT BASS

If macOS blocks the script, use right-click > Open. Only run this script
if you trust the source project and have reviewed its contents.

TROUBLESHOOTING
---------------
- If CMake is missing: brew install cmake
- If compiler tools are missing: xcode-select --install
- If Logic does not list it: restart Logic, then open Logic Pro >
  Settings > Plug-in Manager and rescan PHAT BASS.
- If the plugin fails validation, check the build output in Terminal.

NOTES / LIMITATIONS
-------------------
This is an initial playable instrument prototype. Its formant/growl
processing is a synthesized approximation, not an extraction of the
uploaded reference track. The current implementation uses a compact
custom voice engine; it is intentionally lightweight.

The build script targets x86_64 for the 2015 Intel Mac. It does not
produce an Apple Silicon binary. The plugin is unsigned, so macOS may
show a first-launch security warning.

Project license: source code authored for this user. JUCE is fetched
separately under its own license; see juce.com/legal.

EASIER OPTION: BUILD THE DMG ON GITHUB FROM WINDOWS
--------------------------------------------------
If you do not have Xcode or access to another Mac, use the included
README_GITHUB_BUILD.txt. It explains how to upload this project to a free
public GitHub repository and let a hosted Intel Mac build PHAT BASS.dmg.
