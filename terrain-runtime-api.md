# Terrain Runtime API

Runtime query and modification API for the CTerrain3 terrain subsystem. These functions are called by gameplay systems (pathfinding, unit placement, camera), the Editor (sculpting, painting), and rendering (dirty region updates, geometry rebuild).

For file I/O, struct layouts, and the loading pipeline, see [terrain-loading-pipeline.md](terrain-loading-pipeline.md).

## Runtime Struct Layouts

### TerrainVertex

See [terrain-loading-pipeline.md](terrain-loading-pipeline.md) for the `TerrainVertex` layout.

### TerrainPatchCell (112 bytes)

The patch cell grid at `terrain+144` manages rendering sub-objects at 112B stride. Each cell can hold multiple render objects (cliff meshes, terrain patches, doodads).

```c
struct TerrainPatchCell {               // 112 bytes (0x70)
    /* +0x00 */ uint32  sub_object_count;
    /* +0x04 */ char    _gap_04[12];    // bounds or flags
    /* +0x10 */ void  **sub_objects;     // array of ptrs to render objects
    /* +0x18 */ char    _rendering_state[88]; // LOD, visibility, culling data
};
// Sub-objects at sub_objects[i] have: vtable at +0, flags at +16 (bit 31 = visited)
// Grid descriptor at terrain+144: same layout as Grid2D (+0 width, +4 height, +24 data ptr)
```

### TerrainZone (264 bytes)

Terrain zones at `terrain+1576` (DynArray, 24B descriptor) manage material/texture regions. Each zone owns rendering resources, shader paths, and a dynamic array of 12B entries.

```c
struct TerrainZone {                    // 264 bytes (0x108)
    /* +0x00 */ int32   zone_id;
    /* +0x04 */ char    _gap_04[12];
    /* +0x10 */ void   *texture_data;   // heap-allocated texture buffer
    /* +0x18 */ char    _gap_18[24];
    /* +0x30 */ char    name_sso[16];   // SSOString (cap=4, inline name)
    /* +0x40 */ char    _gap_40[72];    // material properties, UV params
    /* +0x88 */ void   *render_resource;// checked in FreeAllResources; GPU handle
    /* +0x90 */ char    _gap_90[8];
    /* +0x98 */ char    shader_sso[16]; // SSOString (shader/material path)
    /* +0xA8 */ char    _gap_A8[72];    // additional shader params
    /* +0xF0 */ int32   entry_count;    // 12B-stride sub-entries
    /* +0xF4 */ int32   entry_capacity;
    /* +0xF8 */ int32   entry_flags;    // bit 31 = allocator selector
    /* +0xFC */ void   *entry_data;     // 12B per entry (cell coords + flags?)
    /* +0x104*/ char    _pad[4];
};
// Zone destructor: TerrainZone__Dtor
// Zone array: terrain+1576 count, terrain+1592 data ptr
```

## Height Sampling

Six height query variants with different precision/performance tradeoffs. All take world-space (x, y) coordinates and return a height float.

```c
float CTerrain3__SampleTerrainHeight(
    CTerrain3 *terrain,
    float      world_x,
    float      world_y,
    char       use_smoothing  // 1 = apply smoothing filter
);
// Basic height query. Converts world pos to vertex grid coords,
// reads height from vertex grid at terrain+112. If use_smoothing,
// applies bilinear interpolation between neighboring vertices.
```

```c
float CTerrain3__SampleTerrainHeightEx(
    CTerrain3 *terrain,
    float      world_x,
    float      world_y,
    char       use_smoothing
);
// Extended height query used by ApplyHeightBrush. Same algorithm as
// SampleTerrainHeight but with different rounding behavior at grid edges.
```

```c
float CTerrain3__SampleHeightWithValidation(
    CTerrain3 *terrain,
    float      world_x,
    float      world_y,
    char       use_smoothing,
    bool      *out_on_cliff   // optional: set true if position is on cliff geometry
);
// Height query with cliff detection. Called by RaycastTerrain for
// near-vertical rays. The out_on_cliff flag checks bit 0x9000 in the
// half-res height grid at terrain+120.
```

```c
float CTerrain3__SampleHeightSmoothed(
    CTerrain3 *terrain,
    float     *world_pos,     // float[2] — (x, y)
    char       mode           // smoothing mode
);
// Smoothed height for camera/interpolation. Uses wider sampling kernel
// than the basic query.
```

```c
float CTerrain3__GetTerrainHeightAtPos(
    CTerrain3 *terrain,
    float      world_x,
    float      world_y,
    bool      *out_valid      // optional: false if pos is outside terrain bounds
);
// High-level height query with bounds validation. Returns height or 0
// if outside terrain. Used by gameplay systems for unit Z placement.
```

```c
void CTerrain3__InterpolateVertexHeight(
    CTerrain3 *terrain,
    float     *world_pos,     // float[2] — (x, y)
    float     *out_height     // receives interpolated height
);
// Low-level bilinear interpolation on the vertex grid. Used internally
// by the higher-level sampling functions.
```

## Surface and Info Queries

```c
float *CTerrain3__GetTerrainInfoAtPos(
    CTerrain3 *terrain,
    float     *out_info,      // receives position + normal + surface data
    float      world_x,
    float      world_y,
    char       flags          // query flags (smoothing, cliff check)
);
// Returns full terrain surface information at a world position:
// interpolated height, surface normal, and terrain layer data.
```

```c
float *CTerrain3__GetTerrainSurfaceAtPos(
    CTerrain3 *terrain,
    float     *out_surface,   // receives surface position + normal
    float      world_x,
    float      world_y
);
// Simplified surface query returning position and normal without
// additional terrain layer information.
```

## Raycasting

```c
char CTerrain3__RaycastTerrain(
    CTerrain3 *terrain,
    float     *ray,           // float[7]: origin(3) + direction(3) + max_distance(1)
    float     *out_distance,  // receives hit distance (set to FLT_MAX initially)
    float     *out_hit_pos,   // optional: receives hit position (x,y,z)
    bool      *out_backface,  // optional: true if ray hit backface
    bool      *out_on_cliff   // optional: true if hit point is on cliff
);
// Returns 1 on hit, 0 on miss.
//
// Two code paths based on ray direction:
// - Near-vertical rays (dir.z² > 0.9999): fast path via SampleHeightWithValidation
// - Angled rays: DDA grid traversal (Amanatides-Woo) through the vertex grid,
//   testing ray-triangle intersection on each cell's two triangles (Möller-Trumbore).
//   Uses 1/dx, 1/dy step sizes for efficient grid stepping.
//
// The vertex grid at terrain+112 stores 40-byte vertices with world position
// at +4/+8/+12 and a uint16 cliff flag at +28.
```

## Terrain Projection

```c
bool CTerrain3__ProjectOntoTerrain(
    CTerrain3    *terrain,
    float        *bounds,        // float[4]: AABB (min_x, min_y, max_x, max_y)
    float         height,        // projection height (± 0.5 tolerance)
    unsigned int *out_vertices   // DynArray receiving projected vertex pairs
);
// Projects a horizontal plane at 'height' onto the terrain surface mesh.
// Iterates terrain triangles within the bounds, finds edge intersections
// with the height plane, and outputs vertex pairs forming contour lines.
// Uses internal helpers to gather triangles and test edge-plane intersections.
// Result is a polyline in out_vertices.
// Returns true if any contour segments were generated.
```

## Coordinate Conversion

```c
int *CTerrain3__WorldToPatchCell(
    CTerrain3 *terrain,
    int       *out_cell,      // int[2]: receives (cell_x, cell_y)
    float      world_x,
    float      world_y
);
// Converts world position to patch grid cell coordinates (÷4 resolution).
// Normalizes world pos to [0,1] using terrain bounds at terrain+136,
// scales by grid dims at terrain+120, divides by 4. Used by WeldGeoms
// and patch management.
```

```c
int *CTerrain3__WorldToHalfCell(
    CTerrain3 *terrain,
    int       *out_cell,      // int[2]: receives (cell_x, cell_y)
    float      world_x,
    float      world_y
);
// Same as WorldToPatchCell but ÷2 resolution. Used by ApplyHeightBrush
// and cell-level operations.
```

```c
void CTerrain3__ComputeCellCliffLevels(
    CTerrain3 *terrain,
    int        cell_x,        // cell grid coordinate
    int        cell_y,
    uint8     *out_levels     // uint8[4]: cliff level per corner of 2×2 quad
);
// Reads uint16 cliff heights from the vertex grid's +28 field for
// the 4 vertices of a 2×2 cell quad. Normalizes relative to minimum,
// then looks up in a classification table to classify cliff transitions.
// Output: one byte per corner encoding the cliff level delta.
```

## Terrain Modification (Editor)

```c
char CTerrain3HeightMap__ApplyHeightBrush(
    CTerrain3    *terrain,
    unsigned int *brush_regions,  // DynArray of height modifier regions
    float        *bounds,         // float[4]: affected area AABB
    float         blend_factor    // 0.0–1.0 interpolation strength
);
// Applies weighted height modifications to the vertex grid within bounds.
// For each vertex in the affected area:
//   1. Checks cell flag grid (bit & 0xF) — skips unflagged cells
//   2. Checks cliff level (uint16 at vertex+28) — only modifies matching level
//   3. Iterates brush_regions: computes distance-based falloff weight
//      (linear falloff = (radius - dist) / radius)
//   4. Blends: new_height = old_height + (target - old) * blend_factor
// Triggers dirty region invalidation on success.
// Returns 1 if any vertex was modified, 0 otherwise.
```

```c
void CTerrain3__UpdateDirtyRegion(
    CTerrain3 *terrain,
    __m128    *bounds,        // AABB (min_x, min_y, max_x, max_y)
    char       rebuild_mode   // controls geometry rebuild depth
);
// Marks a region as dirty and triggers cascading updates: vertex normal
// recomputation, geometry patch rebuild, render node invalidation, LOD
// update, collision mesh refresh. Called after height brush application
// or terrain data reload.
```

## Cell Geometry Rebuild

```c
unsigned CTerrain3__RebuildCellGeometry(
    CTerrain3   *terrain,
    __int128    *bounds,        // AABB for the affected region
    uint8        flags          // rebuild flags
);
// Iterates cells in the bounds range. For each cell:
//   1. Calls ComputeCellCliffLevels to get cliff state
//   2. Removes existing patch objects with RemovePatchObjects(flag=2)
//   3. Creates new patches based on cliff levels
//   4. Updates render nodes with flag 4 (terrain changed)
```

## Lifecycle

```c
CTerrain3 *CTerrain3__Init(CTerrain3 *terrain);
// Full CTerrain3 initializer. Sets up SSOString260 name, calls
// CTerrain3__TerrainData__Init for the descriptor sub-struct,
// initializes HardTile/FluffDoodad/Water DynArrays with grow factors,
// sets xml_version=115.
```

```c
void CTerrain3__FreeAllResources(CTerrain3 *terrain);
// Full terrain destructor. Frees in order:
//   1. Patch cell sub-objects
//   2. LOD manager (12,860 B) at +1664
//   3. Grid structures at +144, +152, +128, +112, +120, +136
//   4. Render sync at +320 (504 B)
//   5. Render object at +176 (24 B)
//   6. Render nodes at +368 (pointer array with vtable dtors)
//   7. Terrain zones at +1576
//   8. Named array at +1600
//   9. GPU buffers at +1624/+1640
//  10. Material descriptors at +344 (328 B each with SSOString)
//  11. LOD levels at +296 (72 B each)
```

```c
void CTerrain3HeightMap__AllocVertexGrid(
    void *grid_struct,   // 40-byte Grid2D-like struct
    int   width,         // grid width
    int   height,        // grid height
    void *existing_buf   // 0 = allocate fresh; nonzero = reuse
);
// Allocates width × height × 40 byte vertex grid. Each vertex initialized
// with a default height value, alpha=255, zero position/normal.
// Sets owns_memory flag at +32.
```

## TerrainRegion

TerrainRegion manages oriented rectangular areas on the terrain surface. Used for height brush application, visibility regions, and Editor selection. Entries are 336 bytes with an OBB (oriented bounding box) defined by center, half-extents, and basis vectors.

```c
void TerrainRegion__Init(
    void  *region,        // region struct
    float *basis          // float[2]: initial basis direction
);
// Initializes a terrain region with default 1.0 extents and the given
// basis direction. Sets center to (0,0), half-extents to (1,1).
```

```c
void TerrainRegion__Create(
    unsigned int *array,    // DynArray of 336B entries
    unsigned int  count,    // current count
    void         *pos,      // world position
    void         *size,     // region size
    void         *basis,    // orientation basis
    char          flags     // creation flags
);
// Allocates and initializes a new 336B region entry in the array.
```

```c
void TerrainRegion__FormatDebugString(
    void *region,
    void *sso_string
);
// Formats region as: "u(%e, %e) r(%e, %e) c=(%e, %e) w=%e h=%e"
// (u=basis u-vector, r=basis v-vector, c=center, w=width, h=height)
```

### TerrainRegion Search Functions

| Name | Role |
|------|------|
| `TerrainRegion__FindByID` | Find entry by ID field |
| `TerrainRegion__FindByType` | Find entry by type field |
| `TerrainRegion__FindByIndex` | Find entry by array index |
| `TerrainRegion__FindByFlag` | Find entry by flag bitmask |
| `TerrainRegion__FindActive` | Find first active entry |
| `TerrainRegion__AllMatch` | True if all entries match predicate |
| `TerrainRegion__AnyMatch` | True if any entry matches predicate |

### OBB Geometry Helpers

| Name | Role |
|------|------|
| `TerrainRegion__PointInside` | OBB point containment test with tolerance |
| `TerrainQuad__Intersects` | Separating axis test for two oriented quads |
| `TerrainRegion__HasValidExtents` | Check extents are non-degenerate |
| `TerrainRegion__GetExtents` | Extract half-width/height from region |
| `TerrainRegion__GetBasisVectors` | Extract u/v direction vectors |
| `TerrainRegion__GetCornerVectors` | Compute 4 corner positions from center + basis |
| `TerrainRegion__ComputeEdgeDistance` | Signed distance from point to region edge |
