PHAT BASS — BUILD THE MAC INSTALLER FROM WINDOWS

This project includes a GitHub Actions workflow that uses a hosted Intel Mac
runner to compile the Audio Unit and package it as PHAT BASS.dmg. You do not
need Xcode or a Mac on your Windows PC.

ONE-TIME SETUP
1. Sign in to https://github.com (create a free account if needed).
2. Click the + button near the top-right, then choose New repository.
3. Repository name: PHAT-BASS
4. Choose Public (GitHub-hosted standard macOS runners are free for public
   repositories). You can leave the other settings at their defaults.
5. Click Create repository.
6. On the new repository page choose Add file > Upload files.
7. Extract this ZIP on Windows. Open the PHAT_BASS_v1 folder and select all
   its CONTENTS, including the hidden .github folder, then drag them into the
   GitHub upload page. Do not upload the outer PHAT_BASS_v1 folder itself.
8. Scroll down and click Commit changes.

GET THE DMG
1. Open the repository's Actions tab.
2. Select "Build PHAT BASS for Intel Mac".
3. If the build has not started, click Run workflow, then the green Run workflow.
4. Wait for the run to finish with a green tick.
5. Open that completed run and find Artifacts near the bottom.
6. Download PHAT-BASS-DMG-Intel-Monterey.zip and extract it on Windows.
   Inside is PHAT BASS.dmg. Copy that DMG to your Mac (USB drive, iCloud Drive,
   OneDrive, etc.).

INSTALL ON THE 2015 MACBOOK PRO
1. Double-click PHAT BASS.dmg.
2. In Finder press Command+Shift+G and enter:
   ~/Library/Audio/Plug-Ins/Components
3. Create the Components folder if it does not exist.
4. Drag PHAT BASS.component from the mounted DMG into Components.
5. Restart Logic Pro. Find it under AU Instruments > PHAT Audio > PHAT BASS.

IMPORTANT
- The workflow builds an Intel x86_64 Audio Unit and sets its minimum macOS
  deployment target to 10.13, so it is intended to run on Monterey 12 on your
  2015 Intel MacBook Pro.
- The plugin is an early playable prototype, not a finished commercial synth.
- The DMG is unsigned and not notarized. This is normal for this personal build,
  but Logic may require a plug-in rescan in Plug-in Manager.
- The workflow downloads JUCE 7.0.12 during its first build.
- Keep the repository Public to use GitHub's free standard hosted runner quota.
