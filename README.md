# Tile Coverage Planner

Compare eight layouts for a rectangular surface before choosing where to start a tile grid. See opposing edge cut sizes, full vs cut positions and how much to order without relying on material area alone.

```sh
c++ -std=c++17 -O2 planner.cpp -o tile-plan
sh examples/bathroom.sh
sh test.sh
```

Pass the installed width, height, tile width, tile height, and grout width in whole millimetres, followed by tiles per box, waste percent, and minimum acceptable edge piece in millimetres. Use measurements **after** subtracting any perimeter allowance. The example contrasts a 38 mm edge cut in one layout with larger cuts when centering. Read the table as TSV (e.g. in a spreadsheet). "Edge-center" starts with a full tile horizontally and centers vertically; "rotated" swaps tile width and height. Square tiles produce four rows rather than eight. A result below the minimum is labeled `sliver`; `edge-in-joint` means the boundary falls within a grout joint for that start and it is not counted as a usable option. A one-tile span has the same number in both edge columns; it represents one piece, not two.

The centered layout uses the same minimum number of tile positions, with the two opposing cuts balanced to within 1 mm. Quoted boxes round up after adding the requested waste allowance. Estimates count one new tile per position, **without** offcut reuse. The grid has constant-width joints between tiles, no spacing against room edges; it does not model obstacles, diagonals, uneven boundaries, staggered patterns or installation tolerances. Confirm cuts and box counts on site. Inputs support room and tile dimensions from 1 to 1,000,000 mm, grout smaller than both tile sides and waste 0–100%. Invalid input exits 2; layout warnings remain tabular results and exit 0.

MIT licensed.
