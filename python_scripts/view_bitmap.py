from __future__ import annotations

import argparse
import re
import struct
import zlib
from pathlib import Path


class BitmapPreviewer:
    """Render the Arduino XBM symbols as a nearest-neighbor PNG contact sheet."""

    def __init__(self, header_path: Path) -> None:
        self.header_path = header_path

    def load_symbols(self) -> list[tuple[str, int, int, list[int]]]:
        source = self.header_path.read_text(encoding="utf-8")
        bitmaps: dict[str, list[int]] = {}
        bitmap_pattern = re.compile(
            r"static unsigned char (\w+)_bitmap\[\]\s*=\s*\{(.*?)\};",
            re.DOTALL,
        )
        for match in bitmap_pattern.finditer(source):
            bitmaps[match.group(1)] = [
                int(value, 16)
                for value in re.findall(r"0x([0-9A-Fa-f]{2})", match.group(2))
            ]

        symbols: dict[str, tuple[int, int, list[int]]] = {}
        symbol_pattern = re.compile(
            r"static Symbol (\w+)\s*=\s*\{\s*(\w+)_bitmap,\s*(\d+),\s*(\d+)\s*\};"
        )
        for match in symbol_pattern.finditer(source):
            symbol_name, bitmap_name, width, height = match.groups()
            bitmap = bitmaps.get(bitmap_name)
            if bitmap is None:
                raise ValueError(f"No bitmap data found for {symbol_name}")
            width_value = int(width)
            height_value = int(height)
            expected_size = ((width_value + 7) // 8) * height_value
            if len(bitmap) != expected_size:
                raise ValueError(
                    f"{symbol_name} has {len(bitmap)} bytes; expected {expected_size}"
                )
            symbols[symbol_name] = (width_value, height_value, bitmap)

        slot_match = re.search(
            r"static Symbol\* const slotSymbols\[\]\s*=\s*\{(.*?)\};",
            source,
            re.DOTALL,
        )
        if slot_match is None:
            raise ValueError("slotSymbols array was not found")

        ordered_names = re.findall(r"&(\w+)", slot_match.group(1))
        ordered_symbols: list[tuple[str, int, int, list[int]]] = []
        for name in ordered_names:
            symbol = symbols.get(name)
            if symbol is None:
                raise ValueError(f"Symbol data was not found for {name}")
            width, height, bitmap = symbol
            ordered_symbols.append((name, width, height, bitmap))
        return ordered_symbols

    def write_preview(self, output_path: Path, scale: int = 8) -> None:
        symbols = self.load_symbols()
        columns = 3
        rows = (len(symbols) + columns - 1) // columns
        max_width = max(symbol[1] for symbol in symbols)
        max_height = max(symbol[2] for symbol in symbols)
        cell_width = (max_width + 2) * scale
        cell_height = (max_height + 2) * scale
        image_width = columns * cell_width
        image_height = rows * cell_height
        pixels = bytearray([255]) * (image_width * image_height * 3)

        for index, (_, width, height, bitmap) in enumerate(symbols):
            column = index % columns
            row = index // columns
            origin_x = column * cell_width + (cell_width - width * scale) // 2
            origin_y = row * cell_height + (cell_height - height * scale) // 2
            bytes_per_row = (width + 7) // 8
            for y in range(height):
                for x in range(width):
                    byte_value = bitmap[y * bytes_per_row + x // 8]
                    if byte_value & (1 << (x % 8)):
                        self._fill_scaled_pixel(
                            pixels,
                            image_width,
                            origin_x + x * scale,
                            origin_y + y * scale,
                            scale,
                        )

        output_path.parent.mkdir(parents=True, exist_ok=True)
        self._write_png(output_path, image_width, image_height, pixels)

    @staticmethod
    def _fill_scaled_pixel(
        pixels: bytearray,
        image_width: int,
        x: int,
        y: int,
        scale: int,
    ) -> None:
        for offset_y in range(scale):
            for offset_x in range(scale):
                pixel_index = ((y + offset_y) * image_width + x + offset_x) * 3
                pixels[pixel_index : pixel_index + 3] = b"\x00\x00\x00"

    @staticmethod
    def _png_chunk(chunk_type: bytes, data: bytes) -> bytes:
        chunk_data = chunk_type + data
        checksum = zlib.crc32(chunk_data) & 0xFFFFFFFF
        return (
            struct.pack(">I", len(data))
            + chunk_data
            + struct.pack(">I", checksum)
        )

    @classmethod
    def _write_png(
        cls,
        output_path: Path,
        width: int,
        height: int,
        pixels: bytearray,
    ) -> None:
        scanline_width = width * 3
        raw_data = b"".join(
            b"\x00" + pixels[row * scanline_width : (row + 1) * scanline_width]
            for row in range(height)
        )
        png_data = (
            b"\x89PNG\r\n\x1a\n"
            + cls._png_chunk(
                b"IHDR",
                struct.pack(">IIBBBBB", width, height, 8, 2, 0, 0, 0),
            )
            + cls._png_chunk(b"IDAT", zlib.compress(raw_data))
            + cls._png_chunk(b"IEND", b"")
        )
        output_path.write_bytes(png_data)

    @classmethod
    def main(cls) -> None:
        repository_root = Path(__file__).resolve().parents[1]
        parser = argparse.ArgumentParser(description=cls.__doc__)
        parser.add_argument(
            "--header",
            type=Path,
            default=repository_root / "src" / "Constants" / "Symbols.h",
        )
        parser.add_argument("--output", type=Path, required=True)
        arguments = parser.parse_args()

        cls(arguments.header).write_preview(arguments.output)
        print(f"Symbol preview written to {arguments.output}")


if __name__ == "__main__":
    BitmapPreviewer.main()
