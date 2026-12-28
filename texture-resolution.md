# Texture lookup and missing textures

How the client turns a texture path such as `Assets/Textures/CleanBeam.dds` into a bound texture, and what happens when that fails. For mip levels and `.lvl0` files see [dds-lvl0-mips.md](dds-lvl0-mips.md).

> Observed on S2C 5.0.15.96921.

## 1. Which file wins

The lookup asks two sources once each and compares the results:

1. the open archives and folders (the map, its dependencies, loose files);
2. the content index of the installed game data (CASC), if one is active.

If both know the path, the archive with the higher priority wins; of two equal priorities, the one that was opened later. A map or mod therefore overrides a stock texture by shipping a file with the same path. Priorities are described in [archive-system.md](archive-system.md#archive-priority-system).

## 2. Lookup result

The lookup returns a code, not just yes or no:

| Code | Meaning |
|---|---|
| 0 | not found |
| 1 | found, data available |
| 2 | found, but not through an archive (a loose file on disk) |
| 3 | listed in the content index, but the data is **not downloaded yet** |

The texture loader only asks whether the code is 0. A stock texture that is listed but not downloaded counts as found, and the loader then falls back to the low-resolution `.lvl0` file if that one is present. Results are cached; a cached 3 is checked again on every use and becomes 1 when the data has arrived.

**For authors:** textures inside the map's own archive are always available. Textures that come from a dependency are streamed, so whether they are ready can differ between computers and between two starts on the same computer.

## 3. Header check

The loader reads exactly 128 bytes and accepts the file only if it begins with the DDS magic (`"DDS "`) and a header size of 124. When the texture database has an entry for the file, the header must match it as well.

| Log message | Cause |
|---|---|
| `WARNING: Corrupt texture ` | the 128 bytes could not be read |
| `WARNING: Texture DB does not match file info or file is corrupt for ` | wrong magic or header size, or a mismatch with the texture database |

## 4. There is no placeholder texture

A texture that cannot be loaded is **not** replaced by a white, black or magenta one. The client contains no such asset and no such path. Loading fails quietly, and the draw goes on without a texture in that slot. The renderer does not wait for streamed data either: it requests the load and draws the frame with what is there.

What the shader then reads depends on the graphics API and the driver. The client normally runs on Direct3D 9, which does not define the value. One measurement (Direct3D 9, one computer) gave black with full alpha: `(0, 0, 0, 1)`. With that value:

| The layer uses | Reads | Effect as an alpha mask |
|---|---|---|
| its alpha channel | 1 | no masking at all |
| its red, green or blue channel | 0 | the whole surface becomes invisible |

A missing texture never switches the layer off. Whether a layer is active depends on the model file (does it name a texture path?), not on whether the file was found.

## 5. Material layers in the shaders

A standard material has 18 texture layers. The shader variables of each layer are named prefix + layer + suffix, for example `b_iAlphaMask2LayerEnable` or `p_sAlphaMask2Sampler`.

| # | Layer in the shaders | Layer in the M3 material |
|---|---|---|
| 0 | `Diffuse` | diffuse |
| 1 | `Decal` | decal |
| 2 | `Specular` | specular |
| 3 | `SpecularExponent` | gloss |
| 4 | `Emissive` | emissive 1 |
| 5 | `Emissive2` | emissive 2 |
| 6 | `Envio` | environment |
| 7 | `EnvioMask` | environment mask |
| 8 | `AlphaMask` | alpha 1 |
| 9 | `AlphaMask2` | alpha 2 |
| 10 | `Normal` | normal |
| 11 | `Heightmap` | height |
| 12 | `Lightmap` | light |
| 13 | `AmbientOcclusion` | ambient occlusion |
| 14 | `NormalBlendMask` | normal blend 1 mask |
| 15 | `NormalBlendMask2` | normal blend 2 mask |
| 16 | `NormalBlendNormal` | normal blend 1 |
| 17 | `NormalBlendNormal2` | normal blend 2 |

These settings of a layer are compiled into the shader. A change selects another shader variant instead of setting a value at run time:

| Suffix | Values | Meaning |
|---|---|---|
| `LayerEnable` | 0-1 | the layer exists; a disabled layer is left out of the shader completely |
| `UVEmitter` | 0-8 | UV set |
| `TextureType` | 0-3 | kind of texture |
| `ChannelSelect` | 0-6 | which channels are used; 2 = alpha, 4 = green |
| `Invert`, `Clamp`, `IsRTTTexture` | 0-1 | flags |
| `UVMapping` | 0-19 | how UV coordinates are made |
| `Op` | 0-7 | blend operation |
| `TeamColorMode` | 0-3 | team colour use |
| `UseMask`, `UseConstantColor` | 0-1 | flags |
| `FresnelMode`, `FresnelTransformMode` | 0-3 | fresnel term |
| `FresnelSaturate` | 0-1 | flag |

Ordinary parameters, which can be animated: `UVTransform`, `MultiplyAddAlphaTrans` (the multiply and add tracks of the layer), `ConstantColor`, `AtlasParams`, `FresnelExponentBiasScale`, `FresnelTransform`, `RTTTextureOffsetScale`.

## Not known

- What the texture database checks beyond the header, field by field.
- The value an empty slot gives on other drivers.
