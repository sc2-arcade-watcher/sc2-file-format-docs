# Splats and projectors: shader variants and typical faults

How a projected decal (a splat, or an M3 projector) gets its shape on the ground, which part of that the engine may switch off, and how to tell faults apart. Material layers and missing textures: [texture-resolution.md](texture-resolution.md).

> Observed on S2C 5.0.15.96921.

## 1. What shapes a projected decal

A projector draws its material onto everything inside a box. Three things decide how visible the result is at each point:

1. **The alpha layers.** `AlphaMask` (alpha 1) and `AlphaMask2` (alpha 2) are multiplied into the final alpha. They are the only parts that fade the decal towards the **sides** of the box. If the product is not zero at the side of the box, that side shows as a straight, hard edge.
2. **Splat attenuation.** A fade by distance from the projector's plane. It stops a ground decal from smearing up a cliff:

   ```hlsl
   d      = abs(dot(float4(worldPos, 1), plane));
   factor = saturate((halfHeight - d) / (halfHeight - minHeight));
   ```

   On flat ground `d` is about 0 and the factor is 1, so attenuation being on or off makes no visible difference there.
3. **Depth blend.** Only active if the material sets a depth blend falloff above 0.

## 2. Shader variants

Each material setting is a compile-time constant (`b_...`). The client packs all of them into one key per shader set, writes them as `#define` lines in front of the `.fx` file and compiles, or takes the result from the [shader cache](shader-cache-bin.md). `VERTEX_SHADER_VERSION` and `PIXEL_SHADER_VERSION` come from the graphics profile, not from the material, so they are the same for all materials on one computer.

A setting can be meant for the vertex shader, the pixel shader or both:

| Used in | Examples |
|---|---|
| vertex shader | `b_iUseWorldTriPlanarTangentSpace`, `b_iUseLocalTriPlanarTangentSpace` |
| pixel shader | all material layer settings, `b_useSpecular`, `b_litOnly` |
| both | `b_splatAttenuationEnabled`, `b_splatTextureProjectorEnabled`, `b_useParallaxMapping`, `b_iTwoSided` |

## 3. The engine can drop splat attenuation

Vertex and pixel shader exchange values through a limited number of registers:

| Shader version (engine number) | Registers |
|---|---|
| below 8 | 6 |
| 8 to 10 | 8 |
| 11 | 10, or 8 on some devices |
| 12 and above | 11, or 10 or 8 on some devices |

If a material needs more, the engine drops one feature, counts again, and repeats until it fits. Splat attenuation is one of the first candidates when a projector is active, because it occupies three of these values. The variant is then compiled with `b_splatAttenuationEnabled = 0`: the decal no longer fades with height and climbs cliffs at full strength. The options menu does not show this.

The more layers a material enables, the more registers it needs. Layers themselves are not dropped, as far as we found; only features are.

## 4. Fault finding

| Symptom | Likely cause | Not the cause |
|---|---|---|
| Solid red or purple surface | the shader failed to compile; the client uses a one-colour replacement | a missing texture |
| Decal invisible | an alpha layer that reads red, green or blue has no texture; or the multiply track of an alpha layer stays at 0 | |
| Decal climbs cliffs at full strength | splat attenuation dropped (section 3) | a missing texture |
| Hard, straight edge at the side of the box, flat ground | the alpha product is not 0 at the box side: check wrap flags, UV scale and the multiply value of the alpha layers | splat attenuation, which has no effect on flat ground |
| Texture Quality has no effect on one texture | the file has a single mip level; it is then always loaded at full size | |

Checks, cheapest first:

1. Put every texture that the material names into the map, with the same path. This rules out the dependency chain and streaming.
2. Check that the animation really drives the multiply track of each alpha layer.
3. Save textures with a full mip chain.
4. Enable fewer layers in the material, if attenuation is lost.
5. Delete the local shader cache only as a last step: every entry is protected by versions and checksums, and the caches shipped with the game stay in place.

## Not known

- When a projector is left out completely because of level of detail or a splat limit.
- The complete order in which features are dropped.
