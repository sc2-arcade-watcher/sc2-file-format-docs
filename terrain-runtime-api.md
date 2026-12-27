# Terrain Runtime API

Runtime query and modification behaviour of the terrain subsystem. These operations are used by gameplay systems (pathfinding, unit placement, camera), the Editor (sculpting, painting), and rendering (dirty region updates, geometry rebuild). This document keeps the algorithms and data layouts; it does not catalog internal routines.

For file I/O, struct layouts, and the loading pipeline, see [terrain-loading-pipeline.md](terrain-loading-pipeline.md), which also holds the `TerrainVertex` layout.

## Runtime Struct Layouts

The `TerrainVertex` layout is in [terrain-loading-pipeline.md](terrain-loading-pipeline.md). Offsets in this section are decimal byte offsets into the terrain object unless written as `+0x..` within a record.

### Terrain object members used by this API

| Offset | Member | Notes |
|--------|--------|-------|
| +112 | Vertex grid | 40-byte vertices (see TerrainVertex); `Grid2D`-like descriptor |
| +120 | Half-resolution height grid | Cell mask word (bit `0x9000` = cliff); also holds the grid dimensions |
| +128 | Grid structure | Role not established |
| +136 | Half-cell flag grid | 8 bytes per cell, low nibble holds flags. World bounds are in the vertex grid descriptor (+8) |
| +144 | Patch cell grid | `TerrainPatchCell` records, 112-byte stride |
| +152 | Grid structure | Role not established |
| +176 | Render object | 24 bytes |
| +296 | LOD levels | 72 bytes each |
| +320 | Render sync | 504 bytes |
| +344 | Material descriptors | 328 bytes each, each with an SSOString |
| +368 | Render nodes | Pointer array of objects with virtual destructors |
| +1576 | Terrain zones | `TerrainZone` records in a dynamic array (24-byte descriptor): count at +1576, data pointer at +1592 |
| +1600 | Named array | |
| +1624, +1640 | GPU buffers | |
| +1664 | LOD manager | 12,860 bytes |

Teardown releases them in this order: patch cell sub-objects, LOD manager (+1664), grids (+144, +152, +128, +112, +120, +136), render sync (+320), render object (+176), render nodes (+368), terrain zones (+1576), named array (+1600), GPU buffers (+1624/+1640), material descriptors (+344), LOD levels (+296). Initialization of `CTerrain3` (the load-time data struct, not the runtime object with the offsets above) sets up its name, descriptor and dynamic arrays, and sets `xml_version = 115`.

### TerrainPatchCell (112 bytes)

The patch cell grid at `terrain+144` manages rendering sub-objects at 112-byte stride. Each cell can hold multiple render objects (cliff meshes, terrain patches, doodads).

<!-- generated: struct:TerrainPatchCell -->
```c
struct TerrainPatchCell {               // 112 bytes (0x70)
    /* +0x00 */ uint32_t         sub_object_count;      // number of objects in sub_objects
    /* +0x04 */ char             _pad[12];              // bounds or flags (unverified)
    /* +0x10 */ void **          sub_objects;           // array of pointers to the cell's patch objects
    /* +0x18 */ char             _rendering_state[88];  // LOD, visibility, culling data (unverified)
};
```
<!-- /generated: struct:TerrainPatchCell -->

Each object in `sub_objects` starts with an 8-byte object header and has flags at +16 (bit 31 = visited). The grid descriptor at `terrain+144` has the `Grid2D` layout (width at +0, height at +4, data pointer at +24).

### TerrainZone (264 bytes)

Terrain zones are kept at `terrain+1576` (dynamic array, 24-byte descriptor). A zone is built from one hard-tile group (see [t3hardtile.md](t3hardtile.md)): it holds a copy of the group's tiles and name, a render resource created from the tiles, and a dynamic array of 12-byte entries.

<!-- generated: struct:TerrainZone -->
```c
struct TerrainZone {                    // 264 bytes (0x108)
    /* +0x000 */ int32_t          tile_count;       // number of 60-byte tile entries, copied from the source hard tile group
    /* +0x004 */ char             _pad_4[12];
    /* +0x010 */ void *           tile_data;        // tile entry array copied from the source hard tile group; freed by the destructor
    /* +0x018 */ char             _pad_18[24];
    /* +0x030 */ SSOString80      sso1;             // string freed by the destructor; content not established
    /* +0x088 */ void *           render_resource;  // handle created from the zone's tiles; released at terrain teardown if non-zero
    /* +0x090 */ char             _pad_90[8];
    /* +0x098 */ SSOString80      group_name;       // copy of the source hard tile group's name
    /* +0x0F0 */ int32_t          dyn_count;        // number of 12-byte entries (unverified)
    /* +0x0F4 */ int32_t          _pad_F4;
    /* +0x0F8 */ int32_t          dyn_capacity;     // capacity of the 12-byte entry array
    /* +0x0FC */ uint32_t         dyn_grow;         // low 31 bits: minimum number of elements added when the array grows (default 21); bit 31: the buffer is on the general heap
    /* +0x100 */ void *           dyn_data;         // array of 12-byte entries, freed by the destructor
};
```
<!-- /generated: struct:TerrainZone -->

---

## Height Sampling

All height queries take world-space (x, y) and return a height float, with different precision/performance trade-offs:

| Variant | Behaviour |
|---------|-----------|
| Basic sample | Converts the world position to vertex-grid coordinates and reads the vertex grid. With smoothing enabled, bilinearly interpolates between neighbouring vertices. |
| Extended sample | Same algorithm with different rounding at grid edges; used by the height brush. |
| Validated sample | Adds cliff detection: the optional `on_cliff` output is true when bit `0x9000` of the half-resolution mask is set and the flag nibble of that cell (+136) is zero. Used by the raycast for near-vertical rays. |
| Smoothed sample | Takes `float[2]` (x, y) and a smoothing mode; uses a wider sampling kernel than the basic query. For camera and interpolation. |
| Height at position | High-level query. Clamps the position to the grid and never returns less than the lowest vertex height; the optional output is the cliff flag. |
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

The vertex grid stores 40-byte vertices with the world position at +4/+8/+12 and a `uint16` cliff level at +28.

## Terrain Projection

Projects a horizontal plane at `height` (tolerance ±0.5) onto the terrain surface mesh within an AABB `float[4] (min_x, min_y, max_x, max_y)`: terrain triangles in the bounds are visited, their edge intersections with the height plane are found, and the result is a polyline of vertex pairs forming contour lines. Returns true if any segment was generated.

## Coordinate Conversion

- **World to patch cell** (`÷4` resolution): normalize the world position to [0,1] using the terrain bounds, scale by the grid dimensions, divide by 4. Result `int[2] (cell_x, cell_y)`. Used for patch management and geometry welding.
- **World to half cell** (`÷2` resolution): the same with `÷2`. Used by the height brush and other cell-level operations.

## Cell Cliff Levels

Given a cell `(cell_x, cell_y)`, the `uint16` cliff heights (vertex field +28) of the four vertices of the 2×2 cell quad are read, normalized relative to their minimum, and classified through a lookup table. Output: `uint8[4]`, one letter per corner: the value (shifted so a nonzero minimum becomes 1) indexes 'ABC…', so 0 is 'A'.

## Terrain Modification (Editor)

The height brush takes a list of height-modifier regions, an AABB `float[4]` and a blend factor (0.0-1.0). For each vertex in the affected area:

1. Cell flag grid (`flag & 0xF`): vertices inside flagged cells are left unchanged.
2. Cliff level (`uint16` at vertex +28): only vertices of the matching level are modified.
3. Iterate the brush regions and compute a distance-based falloff weight, `(radius - dist) / radius`.
4. Blend: `new_height = old_height + (target - old) * blend_factor`.

Dirty region invalidation follows a successful modification; the brush returns 1 if any vertex changed.

A dirty region update (AABB plus a rebuild mode) cascades: vertex normal recomputation, geometry patch rebuild, render node invalidation, LOD update and collision mesh refresh. The cell geometry rebuild iterates the cells in the bounds, computes each cell's cliff levels, removes the cell's existing patch objects, creates new patches from the cliff levels and flags the render nodes as terrain-changed.

## Vertex Grid Allocation

The vertex grid is `width × height × 40` bytes. Each vertex has its position and height fields zeroed, the +30 dword set to 0xFFFFFFFF and alpha set to 255; +0 is not written. The grid struct carries an `owns_memory` flag at +32 (set when the allocator owns the buffer; an existing buffer can be reused).

## TerrainRegion

TerrainRegion manages oriented rectangular areas on the terrain surface, used for height brush application, visibility regions and Editor selection. Entries are 336 bytes with an OBB (oriented bounding box) defined by center, half-extents and basis vectors. The region header is a 32-byte struct; the array entries that embed it are 336 bytes. A region is initialised from an AABB `float[4]`: center and half-extents come from the box, basis u=(0,1), r=(1,0).

The debug string format is `u(%e, %e) r(%e, %e) c=(%e, %e) w=%e h=%e`, where `u` is the basis u-vector, `r` the basis v-vector, `c` the center, `w` the width and `h` the height.

Supported operations: lookup by ID, type, array index or flag bitmask; first active entry; all/any-match predicates; OBB point containment with tolerance; separating-axis test for two oriented quads; extents validity check; extraction of half-width/height and of the u/v basis vectors; the four corner positions from center + basis; and the signed distance from a point to the region edge.

See also: [painted-pathing-layer.md](painted-pathing-layer.md).
