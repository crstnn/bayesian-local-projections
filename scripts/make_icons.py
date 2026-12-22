"""Draw the site mark (an impulse response with its band over a zero line) as
the icon images in blp-app/public, and paste it into the link preview image.

The drawing is the one in blp-app/public/favicon.svg and
blp-app/src/components/Logo.tsx: change the three together.

Needs Pillow (not in the server's requirements):  pip install pillow
Run from the repository root:                     python scripts/make_icons.py
"""

from __future__ import annotations

from pathlib import Path

from PIL import Image, ImageDraw

PUBLIC_DIR = Path(__file__).resolve().parents[1] / "blp-app" / "public"

# The drawing, in the SVG's 64 x 64 units. Curves are cubic Béziers: (start, control, control, end).
VIEW_BOX = 64
TILE_CORNER_RADIUS = 14
TILE_COLOUR = (37, 106, 191)        # #256abf
BAND_COLOUR = (124, 166, 217)       # #7ca6d9
ZERO_LINE_COLOUR = (190, 210, 236)  # #bed2ec
RESPONSE_COLOUR = (255, 255, 255)

RESPONSE_CURVES = [((13, 45), (20, 45), (21, 20), (29, 20)), ((29, 20), (38, 20), (42, 37), (51, 39))]
BAND_UPPER_CURVES = [((13, 45), (19, 43), (20, 14), (29, 14)), ((29, 14), (39, 14), (43, 31), (51, 33))]
BAND_LOWER_CURVES = [((51, 45), (43, 44), (37, 26), (29, 26)), ((29, 26), (23, 26), (21, 45), (13, 45))]
ZERO_LINE = [(13, 45), (51, 45)]
RESPONSE_WIDTH = 4.5
ZERO_LINE_WIDTH = 2.5
BAND_OUTLINE_WIDTH = 2  # rounds the band's corners

# Pixels drawn per output pixel, then averaged, for smooth edges
SUPERSAMPLING = 8
POINTS_PER_CURVE = 60
# The share of a maskable icon that every launcher shows
MASKABLE_SAFE_SHARE = 0.8

Point = tuple[float, float]


def bezier_points(curve: tuple[Point, Point, Point, Point]) -> list[Point]:
    start, control_1, control_2, end = curve
    points = []
    for step in range(POINTS_PER_CURVE + 1):
        t = step / POINTS_PER_CURVE
        weights = ((1 - t) ** 3, 3 * (1 - t) ** 2 * t, 3 * (1 - t) * t ** 2, t ** 3)
        points.append(tuple(sum(w * p[axis] for w, p in zip(weights, (start, control_1, control_2, end)))
                            for axis in (0, 1)))
    return points


def path_points(curves: list[tuple[Point, Point, Point, Point]]) -> list[Point]:
    return [point for curve in curves for point in bezier_points(curve)]


def draw_mark(size: int, *, maskable: bool = False) -> Image.Image:
    """The mark as a size x size image: a rounded tile on a transparent
    background, or (maskable) a full square with the drawing in the safe area."""
    pixels = size * SUPERSAMPLING
    drawing_share = MASKABLE_SAFE_SHARE if maskable else 1.0
    scale = pixels * drawing_share / VIEW_BOX
    margin = pixels * (1 - drawing_share) / 2

    def to_pixels(points: list[Point]) -> list[Point]:
        return [(margin + x * scale, margin + y * scale) for x, y in points]

    image = Image.new("RGBA", (pixels, pixels), (0, 0, 0, 0))
    draw = ImageDraw.Draw(image)

    def stroke(points: list[Point], width: float, colour: tuple[int, int, int]) -> None:
        """A line with round ends and joins: a disc at every point of a dense path."""
        radius = width * scale / 2
        pixel_points = to_pixels(points)
        draw.line(pixel_points, fill=colour, width=round(width * scale))
        for x, y in pixel_points:
            draw.ellipse((x - radius, y - radius, x + radius, y + radius), fill=colour)

    if maskable:
        draw.rectangle((0, 0, pixels, pixels), fill=TILE_COLOUR)
    else:
        draw.rounded_rectangle((0, 0, pixels - 1, pixels - 1), radius=TILE_CORNER_RADIUS * scale, fill=TILE_COLOUR)

    band_outline = path_points(BAND_UPPER_CURVES) + path_points(BAND_LOWER_CURVES)
    draw.polygon(to_pixels(band_outline), fill=BAND_COLOUR)
    stroke(band_outline + band_outline[:1], BAND_OUTLINE_WIDTH, BAND_COLOUR)
    stroke(ZERO_LINE, ZERO_LINE_WIDTH, ZERO_LINE_COLOUR)
    stroke(path_points(RESPONSE_CURVES), RESPONSE_WIDTH, RESPONSE_COLOUR)
    return image.resize((size, size), Image.LANCZOS)


# Where the mark sits in the 1200 x 630 link preview image
PREVIEW_MARK_CORNER = (80, 122)
PREVIEW_MARK_SIZE = 144


def main() -> None:
    draw_mark(180).save(PUBLIC_DIR / "apple-touch-icon.png", optimize=True)
    draw_mark(192).save(PUBLIC_DIR / "icon-192.png", optimize=True)
    draw_mark(512).save(PUBLIC_DIR / "icon-512.png", optimize=True)
    draw_mark(512, maskable=True).save(PUBLIC_DIR / "icon-maskable-512.png", optimize=True)
    draw_mark(256).save(PUBLIC_DIR / "favicon.ico", sizes=[(16, 16), (32, 32), (48, 48)])

    preview_path = PUBLIC_DIR / "og-image.png"
    preview = Image.open(preview_path).convert("RGBA")
    mark = draw_mark(PREVIEW_MARK_SIZE)
    preview.alpha_composite(mark, PREVIEW_MARK_CORNER)  # the new tile covers the old one exactly
    preview.convert("RGB").save(preview_path, optimize=True)


if __name__ == "__main__":
    main()
