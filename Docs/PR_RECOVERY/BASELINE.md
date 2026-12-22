# HUSH PR Recovery — Baseline

## Execution record

- Recovery branch: `apple-cider/hush-pr-recovery-01`
- Authoritative default branch: `main`
- Baseline main SHA: `dbac9b25c1cc94ba987977d84ecb188df9da5c74`
- Baseline date: 2026-12-22
- Baseline commit message: merge PR #86 (500-track performance report)
- Main branch protection: GitHub branch metadata reported `protected: false`; required status checks were not configured in the returned branch metadata.
- Main was not modified by this recovery operation.

## Scope

The initial open-PR inventory contained 15 pull requests: #106, #99, #95, #94, #88, #84, #82, #81, #78, #74, #70, #67, #64, #63 and #62.

All branches are to be treated as source evidence, not as merge targets until their unique changes are compared with the baseline.

## Current baseline architecture observations

The baseline `CMakeLists.txt` already registers core implementations for:
- project persistence, bus graph and offline bus/clip rendering;
- preallocated bus processing and realtime bus/track routing;
- transport and automation;
- recovery journal and autosave controller;
- recording ring buffer, streaming WAV writer and recording session;
- optional Qt 6 GUI and ALSA host;
- tests for routing, graph publication, recording, recovery, automation, GUI command paths and privacy source audit.

The current `Docs/IMPLEMENTATION_STATUS.md` and `Docs/RELEASE_GATES.md` explicitly leave project-integrated routing/host wiring, complete live mixer behavior, device qualification and other release gates open. These documents are the baseline truth until new evidence is produced.

## Known conflict state

A fresh GitHub PR metadata read confirmed:
- PR #94: `mergeable=false`, `mergeable_state=dirty`.
- PR #95: `mergeable=false`, `mergeable_state=dirty`.

Other PR mergeability must be read again after the current main baseline is established; a previous `unknown` state is not proof of conflict-free status.

## Operating rules

- Do not push directly to `main`.
- Do not force-push.
- Do not close PRs to make the open-PR count smaller.
- Preserve unique contributions and attribution.
- Never resolve a conflict by blindly choosing one side.
- Keep source/CI/hardware evidence separate.
- Record all unexecuted tests as `NOT RUN`.
