# Terrain Runtime API

Runtime query and modification behaviour of the terrain subsystem. These operations are used by gameplay systems (pathfinding, unit placement, camera), the Editor (sculpting, painting), and rendering (dirty region updates, geometry rebuild). This document keeps the algorithms and data layouts; it does not catalog internal routines.

For file I/O, struct layouts, and the loading pipeline, see [terrain-loading-pipeline.md](terrain-loading-pipeline.md), which also holds the `TerrainVertex` layout.

## Height Sampling

All height queries take world-space (x, y) and return a height float, with different precision/performance trade-offs:

| Variant | Behaviour |
|---------|-----------|
| Basic sample | Converts the world position to vertex-grid coordinates and reads the vertex grid. With smoothing enabled, bilinearly interpolates between neighbouring vertices. |
| Extended sample | Same algorithm with different rounding at grid edges; used by the height brush. |
| Validated sample | Adds cliff detection: an optional `on_cliff` output is set when bit `0x9000` of the half-resolution height grid's mask is set. Used by the raycast for near-vertical rays. |
| Smoothed sample | Takes `float[2]` (x, y) and a smoothing mode; uses a wider sampling kernel than the basic query. For camera and interpolation. |
| Height at position | High-level query with bounds validation (optional `valid` output). Returns 0 outside the terrain. Used for unit Z placement. |
| Vertex interpolation | Low-level bilinear interpolation on the vertex grid; the building block of the others. |

## Surface and Info Queries

- **Terrain info at position** `(out_info, x, y, flags)` returns the interpolated height, the surface normal and terrain layer data. `flags` selects smoothing and the cliff check.
- **Terrain surface at position** `(out_surface, x, y)` returns the position and normal only, without terrain layer information.

## Raycasting

```c
char Raycast(
    float *ray,           // float[7]: origin(3) + direction(3) + max_distance(1)
    float *out_distance,  // receives hit distance (set to FLT_MAX initially)
    float *out_hit_pos,   // optional: hit position (x,y,z)
    bool  *out_backface,  // optional: true if the ray hit a backface
    bool  *out_on_cliff   // optional: true if the hit point is on a cliff
);
// Returns 1 on hit, 0 on miss.
```

Two code paths, chosen by ray direction:

- Near-vertical rays (`dir.z² > 0.9999`): fast path through the validated height sampler.
- Angled rays: DDA grid traversal (Amanatides-Woo) through the vertex grid, testing ray-triangle intersection (Möller-Trumbore) on each cell's two triangles, stepping with the precomputed `1/dx`, `1/dy` step sizes.

The vertex grid stores 40-byte vertices with the world position at +4/+8/+12 and a `uint16` cliff flag at +28.

## Terrain Projection

Projects a horizontal plane at `height` (tolerance ±0.5) onto the terrain surface mesh within an AABB `float[4] (min_x, min_y, max_x, max_y)`: terrain triangles in the bounds are visited, their edge intersections with the height plane are found, and the result is a polyline of vertex pairs forming contour lines. Returns true if any segment was generated.

## Coordinate Conversion

- **World to patch cell** (`÷4` resolution): normalize the world position to [0,1] using the terrain bounds, scale by the grid dimensions, divide by 4. Result `int[2] (cell_x, cell_y)`. Used for patch management and geometry welding.
- **World to half cell** (`÷2` resolution): the same with `÷2`. Used by the height brush and other cell-level operations.

## Cell Cliff Levels

Given a cell `(cell_x, cell_y)`, the `uint16` cliff heights (vertex field +28) of the four vertices of the 2×2 cell quad are read, normalized relative to their minimum, and classified through a lookup table. Output: `uint8[4]`, one byte per corner encoding the cliff level delta.

## Terrain Modification (Editor)

The height brush takes a list of height-modifier regions, an AABB `float[4]` and a blend factor (0.0-1.0). For each vertex in the affected area:

1. Cell flag grid (`flag & 0xF`): skip unflagged cells.
2. Cliff level (`uint16` at vertex +28): only vertices of the matching level are modified.
3. Iterate the brush regions and compute a distance-based falloff weight, `(radius - dist) / radius`.
4. Blend: `new_height = old_height + (target - old) * blend_factor`.

Dirty region invalidation follows a successful modification; the brush returns 1 if any vertex changed.

A dirty region update (AABB plus a rebuild mode) cascades: vertex normal recomputation, geometry patch rebuild, render node invalidation, LOD update and collision mesh refresh. The cell geometry rebuild iterates the cells in the bounds, computes each cell's cliff levels, removes the cell's existing patch objects, creates new patches from the cliff levels and flags the render nodes as terrain-changed.

## Vertex Grid Allocation

The vertex grid is `width × height × 40` bytes. Each vertex is initialized with a default height, alpha = 255 and zero position/normal. The grid struct carries an `owns_memory` flag at +32 (set when the allocator owns the buffer; an existing buffer can be reused).

## TerrainRegion

TerrainRegion manages oriented rectangular areas on the terrain surface, used for height brush application, visibility regions and Editor selection. Entries are 336 bytes with an OBB (oriented bounding box) defined by center, half-extents and basis vectors. A new region has default half-extents (1, 1), center (0, 0) and a given basis direction.

The debug string format is `u(%e, %e) r(%e, %e) c=(%e, %e) w=%e h=%e`, where `u` is the basis u-vector, `r` the basis v-vector, `c` the center, `w` the width and `h` the height.

Supported operations: lookup by ID, type, array index or flag bitmask; first active entry; all/any-match predicates; OBB point containment with tolerance; separating-axis test for two oriented quads; extents validity check; extraction of half-width/height and of the u/v basis vectors; the four corner positions from center + basis; and the signed distance from a point to the region edge.

See also: [painted-pathing-layer.md](painted-pathing-layer.md).
