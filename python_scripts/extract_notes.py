from __future__ import annotations

import argparse
from dataclasses import dataclass
from pathlib import Path

import pretty_midi


@dataclass(frozen=True)
class MelodyEvent:
    frequency_hz: int
    duration_ms: int
    pause_ms: int


class MidiLoopExtractor:
    """Extract the longest repeated note phrase and write it as a compact C++ loop."""

    def __init__(
        self,
        midi_path: Path,
        output_path: Path,
        instrument_index: int = 0,
    ) -> None:
        self.midi_path = midi_path
        self.output_path = output_path
        self.instrument_index = instrument_index

    def extract(self) -> tuple[list[MelodyEvent], int, int]:
        midi = pretty_midi.PrettyMIDI(str(self.midi_path))
        if self.instrument_index >= len(midi.instruments):
            raise ValueError(
                f"MIDI has {len(midi.instruments)} instruments; "
                f"index {self.instrument_index} is unavailable"
            )

        instrument = midi.instruments[self.instrument_index]
        if instrument.is_drum:
            raise ValueError("Selected MIDI instrument is a drum track")

        source_notes = sorted(instrument.notes, key=lambda note: note.start)
        if len(source_notes) < 6:
            raise ValueError("Selected instrument has too few notes to find a loop")

        note_tokens = [
            (
                note.pitch,
                round((note.end - note.start) * 1000),
            )
            for note in source_notes
        ]
        first_start, second_start, loop_length = self._find_longest_repeat(
            note_tokens
        )

        loop_notes = source_notes[first_start : first_start + loop_length]
        events: list[MelodyEvent] = []
        for offset, note in enumerate(loop_notes):
            next_note = source_notes[first_start + offset + 1]
            duration_ms = round((note.end - note.start) * 1000)
            pause_ms = max(0, round((next_note.start - note.end) * 1000))
            frequency_hz = round(
                440.0 * (2 ** ((note.pitch - 69) / 12.0))
            )
            events.append(
                MelodyEvent(frequency_hz, duration_ms, pause_ms)
            )

        return events, first_start, second_start

    @staticmethod
    def _find_longest_repeat(
        note_tokens: list[tuple[int, int]],
    ) -> tuple[int, int, int]:
        note_count = len(note_tokens)
        best_start = -1
        best_second_start = -1
        best_length = 0

        for first_start in range(note_count):
            for second_start in range(first_start + 1, note_count):
                maximum_length = min(
                    second_start - first_start,
                    note_count - second_start,
                )
                length = 0
                while (
                    length < maximum_length
                    and note_tokens[first_start + length]
                    == note_tokens[second_start + length]
                ):
                    length += 1

                if length > best_length:
                    best_start = first_start
                    best_second_start = second_start
                    best_length = length

        if best_length < 3:
            raise ValueError("No repeated phrase of at least three notes found")

        return best_start, best_second_start, best_length

    def write_header(
        self,
        events: list[MelodyEvent],
        first_start: int,
        second_start: int,
    ) -> None:
        entries = [
            self._format_entry(event)
            for event in events
        ]
        source_end = first_start + len(events)
        header_lines = [
            "#pragma once",
            '#include "../IO/Speaker/Melody/Melody.h"',
            "#include <avr/pgmspace.h>",
            "",
            (
                f"// MIDI instrument {self.instrument_index}, repeated note "
                f"range [{first_start}, {source_end}) starts again at "
                f"{second_start}."
            ),
            "static const MelodyEntry notes[] PROGMEM = {",
            *[f"    {entry}," for entry in entries],
            "};",
            "",
            "static Melody melody(notes, sizeof(notes) / sizeof(notes[0]));",
            "",
        ]
        self.output_path.parent.mkdir(parents=True, exist_ok=True)
        self.output_path.write_text("\n".join(header_lines), encoding="utf-8")

    @staticmethod
    def _format_entry(event: MelodyEvent) -> str:
        duration_units = round(event.duration_ms / 8)
        pause_units = round(event.pause_ms / 8)
        if not 0 <= duration_units <= 0x7F:
            raise ValueError(f"Note duration is outside packed range: {event}")
        if not 0 <= pause_units <= 0x7F:
            raise ValueError(f"Note pause is outside packed range: {event}")

        packed_timing = (duration_units << 7) | pause_units
        return f"{{ {event.frequency_hz}, 0x{packed_timing:04X} }}"

    @classmethod
    def main(cls) -> None:
        repository_root = Path(__file__).resolve().parents[1]
        parser = argparse.ArgumentParser(description=cls.__doc__)
        parser.add_argument(
            "--midi",
            type=Path,
            default=(
                repository_root
                / "python_scripts"
                / "music"
                / "pokemon-rgby-game-corner-music.mid"
            ),
        )
        parser.add_argument(
            "--output",
            type=Path,
            default=repository_root / "src" / "Constants" / "Melodies.h",
        )
        parser.add_argument(
            "--instrument-index",
            type=int,
            default=0,
            help="Zero-based MIDI instrument index; defaults to the lead track.",
        )
        arguments = parser.parse_args()

        extractor = cls(
            arguments.midi,
            arguments.output,
            arguments.instrument_index,
        )
        events, first_start, second_start = extractor.extract()
        extractor.write_header(events, first_start, second_start)
        duration_seconds = sum(
            event.duration_ms + event.pause_ms for event in events
        ) / 1000
        print(
            f"Extracted {len(events)} notes from instrument "
            f"{arguments.instrument_index}, repeated at note indexes "
            f"{first_start} and {second_start} "
            f"({duration_seconds:.1f}s loop): {arguments.output}"
        )


if __name__ == "__main__":
    MidiLoopExtractor.main()
