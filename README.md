# Seam Carving in C

Content-aware image resizing: shrinks an image's width by repeatedly removing the
lowest-energy vertical "seam" of pixels, so important features (edges, objects) are
kept while flat background is removed.

## How it works
1. **Energy map** (`calc_energy`) – computes a dual-gradient energy for every pixel
   from the RGB differences of its horizontal and vertical neighbours (wrapping at
   the image edges).
2. **Dynamic programming** (`dynamic_seam`) – builds a table of the minimum
   cumulative energy of any seam reaching each pixel, in O(height × width).
3. **Path recovery** (`recover_path`) – finds the cheapest pixel in the bottom row
   and backtracks upward to get the full seam.
4. **Seam removal** (`remove_seam`) – copies every pixel except the seam into a new
   image one pixel narrower.

Repeating steps 1–4 shrinks the image by any number of pixels.

## Built with
C, dynamic memory allocation, dynamic programming. Image I/O helpers
(`create_img`, `get_pixel`, `set_pixel`) were provided as course starter code.

## Example
| Original | After removing [N] seams |
|---|---|
| ![](original.png) | ![](carved.png) |

Course project, [ESC190], University of Toronto.
