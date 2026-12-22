# HUSH PR Recovery — Integration Test Report

## Current tested revision

- Branch: `apple-cider/hush-pr-recovery-01`
- Commit: `3be4cda556aeaa6fe7037065e6387e9e444bd0fc`
- Tracking PR: [#108](https://github.com/ljrseals-dev/HUSH-Cosmic-Studio-Sculptor-Observatory-and-Archive-Engine/pull/108)

## Automated evidence

### Core build/test/package workflow

<badge>PASS</badge>

- GitHub Actions run: [51144004936](https://github.com/ljrseals-dev/HUSH-Cosmic-Studio-Sculptor-Observatory-and-Archive-Engine/actions/runs/51144004936)
- Job: `build-test-package`
- Exact tested head: `3be4cda556aeaa6fe7037065e6387e9e444bd0fc`
- Steps passed: checkout, offline core CMake configure, build, tests, source archive/checksum creation and artifact upload.

This is a successful core workflow result for the exact revision above.

### Extended validation matrix

<badge color="warning">PENDING</badge>

- Workflow run: [51144004930](https://github.com/ljrseals-dev/HUSH-Cosmic-Studio-Sculptor-Observatory-and-Archive-Engine/actions/runs/51144004930)
- Jobs: repository artifact hygiene, Linux C++20, Qt 6 mixer, Qt 6 + ALSA, TSan, ASan and ALSA-enabled build.
- At report creation, all seven jobs were queued. No pass/fail claim is made.

## Not run

- Local container build/tests: `NOT RUN`; the container could not resolve github.com for a source clone, and no local worktree was available.
- Physical ALSA device tests: `NOT RUN`.
- Audio loopback latency/xrun/long-duration qualification: `NOT RUN`.
- Target-platform lock-free atomic verification: `NOT RUN`.
- Power-loss durability tests: `NOT RUN`.

## Evidence policy

A result for an earlier head is historical evidence only. Re-run all required checks after any source/test commit. Do not merge PR #108 while the current-head extended matrix is missing or red, and do not merge before the PR #94/#95 canonical pipeline decision is settled.
