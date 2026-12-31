// Shadows and lights drawn over the finished picture, from its depth, normals
// and materials.
//
// The game's copies of the pixel programs hold their debug data: the file they
// came from, the line of each instruction and the names of the variables. The
// #lines give those lines back, and some lines look odd because the compiled
// code asks for them: a depth is read twice, or by a dot product.
//
// READ_DEPTH and READ_SHADOW say how the depth and the shadow map are stored
// (the readDepth functions).
// Without SPOT or POINT the shadow covers the scene and the light is a point.
// ACCUMULATE keeps the darkest shadow so far.

#ifndef READ_DEPTH
#define READ_DEPTH readDepthFloat
#endif
#ifndef READ_SHADOW
#define READ_SHADOW READ_DEPTH
#endif

float4x4 viewProj : register(c0);
float4x4 world : register(c16);
float4 screen_size : register(c45);
float4 projection_params : register(c49);
float4 frustum_params : register(c50);

float3 g_ShadowLightDirPos : register(c133);
float4 g_ShadowParams1 : register(c134); // x: how dark
float4 g_ShadowParams2 : register(c136); // yz: distance where it fades, how fast; w: where it ends
float4x4 g_ShadowTransformA : register(c137);
float4 g_ShadowBiasA : register(c143); // zw: distance where it fades, how fast
float4 lightPosRadius : register(c170);
float4 lightColor : register(c171);
float4 lightParams1 : register(c172); // specular, ambient, diffuse
float4x4 spotViewProj : register(c173);

sampler2D depth_tex : register(s0);
sampler2D stencilValues_tex : register(s1);
sampler2D normal_tex : register(s2);
sampler2D previousLuminance_tex : register(s3);
sampler2D shadows_tex0 : register(s4);
sampler2D luminance_tex : register(s5);
sampler2D albedo_tex : register(s6);

struct Interpolants {
  float4 coords : TEXCOORD0; // zw: position at distance 1; both by w for a light's volume
  float4 projection_params : TEXCOORD1; // y: w
};

struct Vertex {
  float4 position : POSITION;
  Interpolants interpolants;
};

// GLOBAL: LEGOBATMAN 0x00878ce8 g_unk00878ce8 vs_3_0 deferredScene_vx
Vertex deferredScene_vx(float4 position : POSITION, float2 uv : TEXCOORD0) {
  Vertex OUT;
  OUT.position = position;
  OUT.interpolants.coords.xy = uv;
  OUT.interpolants.coords.zw = (uv - 0.5) * frustum_params.yw * float2(1, -1);
  OUT.interpolants.projection_params = projection_params;
  return OUT;
}

// GLOBAL: LEGOBATMAN 0x008790d8 g_unk008790d8 vs_3_0 deferredVolume_vx
Vertex deferredVolume_vx(float4 position : POSITION) {
  Vertex OUT;
  float4 projected = mul(mul(position, world), viewProj);
  OUT.interpolants.coords.xy = projected.xy * float2(0.5, -0.5) + projected.w * 0.5;
  OUT.interpolants.coords.zw = projected.xy * frustum_params.yw * 0.5;
  OUT.position = projected;
  OUT.position.x -= 1 / screen_size.x;
  OUT.position.y += 1 / screen_size.y;
  OUT.interpolants.projection_params = projection_params;
  OUT.interpolants.projection_params.y = projected.w;
  return OUT;
}

// Where the material changes between two frames.
// GLOBAL: LEGOBATMAN 0x00878e50 g_unk00878e50 ps_3_0 materialEdge_px
half4 materialEdge_px(half2 uv : TEXCOORD0) : COLOR {
  half2 coords = uv;
  float4 luminance = tex2D(luminance_tex, coords);
  half lit = luminance.y >= 0.1 ? 1 : 0;
  half facing = 1 - tex2D(normal_tex, coords).z;
  half albedo = tex2D(albedo_tex, float2(coords.x - 1 / screen_size.x * (1 / screen_size.x) * 512,
                                         coords.y - 1 / screen_size.y * (1 / screen_size.y) * 512)).y >= 0.1 ? 1 : 0;
  half strength = luminance.x * (1 - facing);
  return half4(0, 0, 0, abs(albedo - lit) * strength);
}

#line 162 "c:\TT\legobatman1_clean\Batman_Resub2\nu2api\nu3d\Shaders\deferredFilter.hlsl"
float readDepthFloat(sampler2D tex, float2 coords) { return dot(tex2D(tex, coords), float4(1, 0, 0, 0)); }

#line 166
float readDepthARG(sampler2D tex, float2 coords) {

  float4 depthColor = tex2D(tex, coords);


  return dot(floor(depthColor.wxy * 255 + 0.5), float3(65536, 256, 1) / 16777215);
}

#line 175
float readDepthRGB(sampler2D tex, float2 coords) {

  float3 depthColor = tex2D(tex, coords).xyz;

  return dot(floor(depthColor * 255 + 0.5), float3(65536, 256, 1) / 16777215);
}

#line 300
float4 computeFragmentEye(float zProj, float4 coords, float4 params) {

  float zFragEye = params.x / (1 - zProj * params.w);


  return float4(coords.zw * zFragEye / params.x, zFragEye, 1);
}

#line 330
half computeShadow(float4 fragPosLightProj, float zFragEye, out float out_shadowDistance, out float out_shadowBlurFactor) {
  half lightIntensity;
  float4 occluderPosLight = 0;
#line 336
  occluderPosLight.z = READ_SHADOW(shadows_tex0, fragPosLightProj.xy);
#line 336
  if (occluderPosLight.z >= 1)
#line 336
    occluderPosLight.z = 1000;
#line 336
  else
#line 336
    occluderPosLight.z = READ_SHADOW(shadows_tex0, fragPosLightProj.xy);
#line 341
  lightIntensity = 1;
#line 341
  out_shadowDistance = 0;
#line 341
  out_shadowBlurFactor = 1;
#line 341
  if (fragPosLightProj.z > occluderPosLight.z) {
#line 344
    lightIntensity = saturate((zFragEye - g_ShadowBiasA.z) * g_ShadowBiasA.w);
#line 341
    out_shadowDistance = 1;
#line 341
    out_shadowBlurFactor = 0;
  }
#if defined(SPOT) || defined(POINT)
#line 357
  half shadowIntensity = 1 - lightIntensity;
#else
#line 364
  half shadowIntensity = 1 - lightIntensity;
#endif
  return shadowIntensity;
}

#line 385
half computeShadow(float4 fragPosEye, out float out_shadowDistance, out float out_shadowBlurFactor) {
#line 391
  float4 fragPosLightProj = mul(fragPosEye, g_ShadowTransformA);
  fragPosLightProj.xyz /= fragPosLightProj.w;
  return computeShadow(fragPosLightProj, fragPosEye.z, out_shadowDistance, out_shadowBlurFactor);
}

// GLOBAL: LEGOBATMAN 0x0087e3e0 g_unk0087e3e0 ps_3_0 deferredshadowscene_px /Zi /DREAD_DEPTH=readDepthARG
// GLOBAL: LEGOBATMAN 0x00884ac8 g_unk00884ac8 ps_3_0 deferredshadowscene_px /Zi /DREAD_DEPTH=readDepthARG /DSPOT=1
// GLOBAL: LEGOBATMAN 0x0088a118 g_unk0088a118 ps_3_0 deferredshadowscene_px /Zi /DREAD_DEPTH=readDepthARG /DPOINT=1
// GLOBAL: LEGOBATMAN 0x0087ec38 g_unk0087ec38 ps_3_0 deferredshadowscene_px /Zi /DREAD_DEPTH=readDepthARG /DACCUMULATE=1
// GLOBAL: LEGOBATMAN 0x00887478 g_unk00887478 ps_3_0 deferredshadowscene_px /Zi /DREAD_DEPTH=readDepthARG /DACCUMULATE=1 /DSPOT=1
// GLOBAL: LEGOBATMAN 0x0088d0a8 g_unk0088d0a8 ps_3_0 deferredshadowscene_px /Zi /DREAD_DEPTH=readDepthARG /DACCUMULATE=1 /DPOINT=1
// GLOBAL: LEGOBATMAN 0x0087bd98 g_unk0087bd98 ps_3_0 deferredshadowscene_px /Zi /DREAD_DEPTH=readDepthFloat
// GLOBAL: LEGOBATMAN 0x008841d0 g_unk008841d0 ps_3_0 deferredshadowscene_px /Zi /DREAD_DEPTH=readDepthFloat /DSPOT=1
// GLOBAL: LEGOBATMAN 0x008896a0 g_unk008896a0 ps_3_0 deferredshadowscene_px /Zi /DREAD_DEPTH=readDepthFloat /DPOINT=1
// GLOBAL: LEGOBATMAN 0x0087c4b8 g_unk0087c4b8 ps_3_0 deferredshadowscene_px /Zi /DREAD_DEPTH=readDepthFloat /DACCUMULATE=1
// GLOBAL: LEGOBATMAN 0x00886a58 g_unk00886a58 ps_3_0 deferredshadowscene_px /Zi /DREAD_DEPTH=readDepthFloat /DACCUMULATE=1 /DSPOT=1
// GLOBAL: LEGOBATMAN 0x0088c508 g_unk0088c508 ps_3_0 deferredshadowscene_px /Zi /DREAD_DEPTH=readDepthFloat /DACCUMULATE=1 /DPOINT=1
// GLOBAL: LEGOBATMAN 0x00880df0 g_unk00880df0 ps_3_0 deferredshadowscene_px /Zi /DREAD_DEPTH=readDepthRGB /DREAD_SHADOW=readDepthFloat
// GLOBAL: LEGOBATMAN 0x008854f8 g_unk008854f8 ps_3_0 deferredshadowscene_px /Zi /DREAD_DEPTH=readDepthRGB /DREAD_SHADOW=readDepthFloat /DSPOT=1
// GLOBAL: LEGOBATMAN 0x0088acc8 g_unk0088acc8 ps_3_0 deferredshadowscene_px /Zi /DREAD_DEPTH=readDepthRGB /DREAD_SHADOW=readDepthFloat /DPOINT=1
// GLOBAL: LEGOBATMAN 0x00881610 g_unk00881610 ps_3_0 deferredshadowscene_px /Zi /DREAD_DEPTH=readDepthRGB /DREAD_SHADOW=readDepthFloat /DACCUMULATE=1
// GLOBAL: LEGOBATMAN 0x00887fd0 g_unk00887fd0 ps_3_0 deferredshadowscene_px /Zi /DREAD_DEPTH=readDepthRGB /DREAD_SHADOW=readDepthFloat /DACCUMULATE=1 /DSPOT=1
// GLOBAL: LEGOBATMAN 0x0088dd80 g_unk0088dd80 ps_3_0 deferredshadowscene_px /Zi /DREAD_DEPTH=readDepthRGB /DREAD_SHADOW=readDepthFloat /DACCUMULATE=1 /DPOINT=1
// GLOBAL: LEGOBATMAN 0x00879368 g_unk00879368 ps_3_0 deferredshadowscene_px /Zi /DREAD_DEPTH=readDepthRGB
// GLOBAL: LEGOBATMAN 0x00883790 g_unk00883790 ps_3_0 deferredshadowscene_px /Zi /DREAD_DEPTH=readDepthRGB /DSPOT=1
// GLOBAL: LEGOBATMAN 0x00888af0 g_unk00888af0 ps_3_0 deferredshadowscene_px /Zi /DREAD_DEPTH=readDepthRGB /DPOINT=1
// GLOBAL: LEGOBATMAN 0x00879bd0 g_unk00879bd0 ps_3_0 deferredshadowscene_px /Zi /DREAD_DEPTH=readDepthRGB /DACCUMULATE=1
// GLOBAL: LEGOBATMAN 0x00885ef0 g_unk00885ef0 ps_3_0 deferredshadowscene_px /Zi /DREAD_DEPTH=readDepthRGB /DACCUMULATE=1 /DSPOT=1
// GLOBAL: LEGOBATMAN 0x0088b830 g_unk0088b830 ps_3_0 deferredshadowscene_px /Zi /DREAD_DEPTH=readDepthRGB /DACCUMULATE=1 /DPOINT=1
#line 410
half4 deferredshadowscene_px(Interpolants interpolants) : COLOR {
#if defined(SPOT) || defined(POINT)
#line 420
  float4 coords = interpolants.coords / interpolants.projection_params.y;
#else
  float4 coords = interpolants.coords;
#endif
  float zProj = READ_DEPTH(depth_tex, coords.xy);
  float4 fragPosEye = computeFragmentEye(zProj, coords, interpolants.projection_params);
  if (zProj < 0) zProj = READ_DEPTH(depth_tex, coords.xy);
#ifdef POINT
#line 433
  half3 lightDir = g_ShadowLightDirPos - fragPosEye.xyz;
  half attenuationDistance = length(lightDir);
#endif
  float out_shadowDistance;
  float out_shadowBlurFactor;
#if defined(SPOT) || defined(POINT)
#line 472
  float4 fragPosLightProj = mul(fragPosEye, g_ShadowTransformA);
  fragPosLightProj.xyz /= fragPosLightProj.w;
#line 536
  half out_shadowIntensity = computeShadow(fragPosLightProj, fragPosEye.z, out_shadowDistance, out_shadowBlurFactor) * g_ShadowParams1.x;
#line 540
  half2 temp = fragPosLightProj.xy * float2(2, -2) + float2(-1, 1);
#else
#line 536
  half out_shadowIntensity = computeShadow(fragPosEye, out_shadowDistance, out_shadowBlurFactor) * g_ShadowParams1.x;
#endif
#ifdef SPOT
#line 559
  out_shadowIntensity *= 1 - saturate((fragPosLightProj.w - g_ShadowParams2.y) * g_ShadowParams2.z);
#line 562
  out_shadowIntensity *= 1 - saturate(dot(temp, temp));
#endif
#ifdef POINT
#line 547
  out_shadowIntensity *= (half)(fragPosLightProj.w > g_ShadowParams2.w);
#line 550
  out_shadowIntensity *= (half)(temp.x * temp.x < 1);
  out_shadowIntensity *= (half)(temp.y * temp.y < 1);
#line 554
  out_shadowIntensity *= 1 - saturate((attenuationDistance - g_ShadowParams2.y) * g_ShadowParams2.z);
#endif
#ifdef ACCUMULATE
#line 572
  half4 previousSample = tex2D(previousLuminance_tex, coords.xy);
#line 579
  if (out_shadowIntensity >= previousSample.x)
#line 579
    return half4(out_shadowIntensity, out_shadowDistance, out_shadowBlurFactor, out_shadowBlurFactor);
#line 579
  else
#line 579
    return previousSample;
#else
  return half4(out_shadowIntensity, out_shadowDistance, out_shadowBlurFactor, out_shadowBlurFactor);
#endif
}

#line 660
float3 light_computeLambertAndPhong(float3 fragPosEye, float2 coords, float3 L) {
#line 672
  float4 albedo = tex2D(albedo_tex, coords);

  float4 normalSpecular = tex2D(normal_tex, coords);
  normalSpecular.xy = normalSpecular.xy * 2 - 1;

  float4 stencilValues = tex2D(stencilValues_tex, coords);
#line 681
  float3 N = float3(normalSpecular.xy, -sqrt(1 - normalSpecular.x * normalSpecular.x - normalSpecular.y * normalSpecular.y));
  float3 R = -reflect(L, N);
  float3 I = normalize(-fragPosEye);
#line 689
  float diffuseDot = max(dot(L, N), 0);
  float specularDot = max(dot(I, R), 0);

  float specPower = stencilValues.w * 100;

  float gloss = abs(normalSpecular.z * 40 - 20);

  float3 iDiffuse = albedo.xyz * lightParams1.z * (diffuseDot + lightParams1.y);
  float3 iSpecular = pow(specularDot, specPower) * (gloss * lightParams1.x);

  return (iDiffuse + iSpecular) * lightColor.xyz;
}

// GLOBAL: LEGOBATMAN 0x0087a588 g_unk0087a588 ps_3_0 deferredlight3d_px /Zi /DREAD_DEPTH=readDepthRGB
// GLOBAL: LEGOBATMAN 0x0087b0e8 g_unk0087b0e8 ps_3_0 deferredlight3d_px /Zi /DREAD_DEPTH=readDepthRGB /DSPOT=1
// GLOBAL: LEGOBATMAN 0x0087cd28 g_unk0087cd28 ps_3_0 deferredlight3d_px /Zi /DREAD_DEPTH=readDepthFloat
// GLOBAL: LEGOBATMAN 0x0087d7e0 g_unk0087d7e0 ps_3_0 deferredlight3d_px /Zi /DREAD_DEPTH=readDepthFloat /DSPOT=1
// GLOBAL: LEGOBATMAN 0x0087f5e0 g_unk0087f5e0 ps_3_0 deferredlight3d_px /Zi /DREAD_DEPTH=readDepthARG
// GLOBAL: LEGOBATMAN 0x00880140 g_unk00880140 ps_3_0 deferredlight3d_px /Zi /DREAD_DEPTH=readDepthARG /DSPOT=1
// GLOBAL: LEGOBATMAN 0x00881f80 g_unk00881f80 ps_3_0 deferredlight3d_px /Zi /DREAD_DEPTH=readDepthRGB
// GLOBAL: LEGOBATMAN 0x00882ae0 g_unk00882ae0 ps_3_0 deferredlight3d_px /Zi /DREAD_DEPTH=readDepthRGB /DSPOT=1
#line 706
float4 deferredlight3d_px(Interpolants In) : COLOR {
#line 710
  float4 coords = In.coords / In.projection_params.y;

  float zProj = READ_DEPTH(depth_tex, coords.xy);
  float4 fragPosEye = computeFragmentEye(zProj, coords, In.projection_params);


  float3 L = lightPosRadius.xyz - fragPosEye.xyz;



  half distance = length(L);
  L /= distance;

  float3 light = light_computeLambertAndPhong(fragPosEye.xyz, coords.xy, L);

#line 726
  float inside = -(distance - lightColor.w);
  half attenuation = saturate(1 - inside * -lightPosRadius.w);
#ifdef SPOT
#line 731
  float4 fragPosLight = mul(fragPosEye, spotViewProj);
  fragPosLight.xy /= fragPosLight.w;
#line 736
  attenuation *= saturate((half)(1 - dot(fragPosLight.xy, fragPosLight.xy)));
#endif
#line 740
  return float4(light * attenuation, 1);
}
