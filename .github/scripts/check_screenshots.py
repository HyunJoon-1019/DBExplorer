#!/usr/bin/env python3
"""공개한 실행 화면이 실제로 온전한 PNG 인지 확인한다.

이 저장소가 보여주는 것은 대부분 스크린샷이다. 이미지가 LFS 포인터만
남거나 전송 중에 잘려도 GitHub 에서는 깨진 그림 한 칸으로만 보이므로,
파일 자체를 열어 확인한다. 외부 패키지 없이 PNG 청크를 직접 읽는다.
"""
import struct
import sys
from pathlib import Path

PNG_MAGIC = b"\x89PNG\r\n\x1a\n"
IMAGES = Path("docs/images")
MIN_BYTES = 4096          # 이보다 작으면 스크린샷일 수 없다


def read_png(path):
    """(width, height, chunk_count) 를 돌려준다. 문제가 있으면 예외."""
    data = path.read_bytes()

    if not data.startswith(PNG_MAGIC):
        raise ValueError("PNG 시그니처가 아닙니다 (앞 8바이트: {!r})".format(data[:8]))

    pos = len(PNG_MAGIC)
    width = height = None
    chunks = 0
    saw_iend = False

    while pos + 8 <= len(data):
        length, kind = struct.unpack(">I4s", data[pos:pos + 8])
        pos += 8

        if pos + length + 4 > len(data):
            raise ValueError("청크 {} 가 파일 끝에서 잘렸습니다".format(kind.decode("ascii", "replace")))

        if kind == b"IHDR":
            width, height = struct.unpack(">II", data[pos:pos + 8])

        pos += length + 4      # 데이터 + CRC
        chunks += 1

        if kind == b"IEND":
            saw_iend = True
            break

    if width is None:
        raise ValueError("IHDR 청크가 없습니다")
    if not saw_iend:
        raise ValueError("IEND 청크가 없습니다 (파일이 잘렸습니다)")

    return width, height, chunks


def main() -> int:
    if not IMAGES.is_dir():
        print("{} 디렉터리가 없습니다.".format(IMAGES))
        return 1

    pngs = sorted(IMAGES.glob("*.png"))
    if not pngs:
        print("{} 안에 PNG 가 없습니다.".format(IMAGES))
        return 1

    failed = []
    for png in pngs:
        size = png.stat().st_size
        try:
            if size < MIN_BYTES:
                raise ValueError("{} bytes — 스크린샷으로 보기엔 너무 작습니다".format(size))
            width, height, chunks = read_png(png)
            print("  ok      {}  {}x{}  {:,} bytes  청크 {}개".format(
                png.as_posix(), width, height, size, chunks))
        except Exception as exc:                      # noqa: BLE001
            print("  FAIL    {}  {}".format(png.as_posix(), exc))
            failed.append(png)

    print("---")
    print("이미지 {}개, 실패 {}개".format(len(pngs), len(failed)))
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
