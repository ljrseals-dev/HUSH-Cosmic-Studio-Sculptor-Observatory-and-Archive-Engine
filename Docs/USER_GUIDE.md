# HUSH user guide — current foundation

## What HUSH currently is

HUSH is an offline-first C++20 audio-engine foundation with optional Qt 6 mixer UI and optional Linux ALSA host. It is not yet a complete DAW. The current UI/host should be treated as an engineering mixer and audio-path foundation.

## Build choices

See [BUILDING.md](BUILDING.md) for core-only, ALSA, and Qt configurations.

## Recording API status

The source includes a single-stream recording session API. It accepts interleaved float samples through a bounded capture ring and writes a float WAV file on a worker thread. It is not yet connected to the ALSA host or exposed as a complete GUI recording workflow.

A caller must:
- Start the session from a control thread before capture begins.
- Supply complete interleaved frames to the single capture producer.
- Monitor dropped-frame counts.
- Stop from a control thread and check the returned result.
- Treat a failed stop or nonzero dropped-frame count as an incomplete recording.

Do not use this foundation as a claim of multitrack recording, punch, comping, latency compensation, or crash-safe take recovery.

## Projects and media

The schema-v1 project model can persist track/bus information and optional media-source/clip metadata. Clip positions are integer frames. The offline clip renderer requires decoded buffers supplied by the caller; it is not an automatic media browser or realtime clip player.

## Audio device

The optional ALSA host is explicitly started and uses local capture/playback devices. It is not a hardware qualification tool. Device names, sample rates, period sizes, latency, and xrun behavior must be recorded for any target-machine test.

## Privacy

Projects and audio are intended to remain local. HUSH has no intended telemetry or automatic cloud upload. The source audit does not prove that a running binary makes no network connections; runtime observation remains a release gate.
