// The programs every post filter shares: InitPostFilterPrograms.

// Shader model 1 has few constants, so there they start at c0.
#ifdef SM1
#define REGISTER(r, sm1) : register(sm1)
#else
#define REGISTER(r, sm1) : register(r)
#endif

float4x4 viewProj : register(c0);
float4x4 world : register(c16);

float4 guardScaleBias REGISTER(c128, c0);
float4 uniformColor REGISTER(c133, c0);
float4 offsetWeights[13] : register(c160); // xy: offset of the tap, zw: its weight
float4 scaleBias : register(c173);
float2 depth_modifiers : register(c175);

float2 SM1_UVOffsets[4] : register(c0);
float4 SM1_ScaleBias : register(c4);
float4 SM1_Weights : register(c0);

sampler2D diffuse_tex : register(s0);
sampler2D color_tex0 : register(s0);
sampler2D color_tex1 : register(s1);
sampler2D color_tex2 : register(s2);
sampler2D color_tex3 : register(s3);

struct FullscreenOut {
  float4 position : POSITION;
  float2 uv : TEXCOORD0;
};

// GLOBAL: LEGOBATMAN 0x00873120 g_unk00873120 vs_1_1 fullscreen_vx /Gpp
// GLOBAL: LEGOBATMAN 0x008731b8 g_unk008731b8 vs_3_0 fullscreen_vx /Gpp
// GLOBAL: LEGOBATMAN 0x0088f948 g_unk0088f948 vs_2_0 fullscreen_vx /Gpp
FullscreenOut fullscreen_vx(float4 position : POSITION, float2 uv : TEXCOORD0) {
  FullscreenOut OUT;
  OUT.position = position;
  OUT.uv = uv;
  return OUT;
}

// GLOBAL: LEGOBATMAN 0x00873268 g_unk00873268 vs_3_0 transform_vx /Gpp
// GLOBAL: LEGOBATMAN 0x00873458 g_unk00873458 vs_1_1 transform_vx /Gpp
float4 transform_vx(float4 position : POSITION) : POSITION {
  return mul(mul(position, world), viewProj);
}

// GLOBAL: LEGOBATMAN 0x008733b0 g_unk008733b0 ps_3_0 uniformColor_px /Gpp
// GLOBAL: LEGOBATMAN 0x00873598 g_unk00873598 ps_1_1 uniformColor_px /Gpp /LD /DSM1=1
float4 uniformColor_px() : COLOR {
  return uniformColor;
}

// GLOBAL: LEGOBATMAN 0x00873640 g_unk00873640 ps_1_1 copy_px /Gpp /LD
// GLOBAL: LEGOBATMAN 0x00873bf8 g_unk00873bf8 ps_1_1 copy_px /Gpp /LD
float4 copy_px(float2 uv : TEXCOORD0) : COLOR {
  return tex2D(diffuse_tex, uv);
}

struct BlurOut {
  float4 position : POSITION;
  float4 uv[7] : TEXCOORD0; // z: the weight of the tap
};

// GLOBAL: LEGOBATMAN 0x008736f0 g_unk008736f0 vs_1_1 blur_vx /Gpp
BlurOut blur_vx(float4 position : POSITION, float2 uv : TEXCOORD0) {
  BlurOut OUT;
  OUT.position = position;
  for (int i = 0; i < 7; i++) {
    OUT.uv[i].xy = (uv + offsetWeights[i].xy) * scaleBias.xy + scaleBias.zw;
    OUT.uv[i].zw = offsetWeights[i].zw;
  }
  return OUT;
}

// GLOBAL: LEGOBATMAN 0x00873930 g_unk00873930 ps_2_0 blur_px /Gpp
float4 blur_px(float3 uv[7] : TEXCOORD0) : COLOR {
  float4 color = 0;
  for (int i = 0; i < 7; i++)
    color += uv[i].z * tex2D(diffuse_tex, uv[i].xy);
  return color;
}

// GLOBAL: LEGOBATMAN 0x00873b28 g_unk00873b28 vs_1_1 guard_vx /Gpp
// GLOBAL: LEGOBATMAN 0x00873ca8 g_unk00873ca8 vs_1_1 guard_vx /Gpp /DSM1=1
FullscreenOut guard_vx(float4 position : POSITION, float2 uv : TEXCOORD0) {
  FullscreenOut OUT;
  OUT.position = position;
  OUT.uv = uv * guardScaleBias.xy + guardScaleBias.zw;
  return OUT;
}

struct BlurSM1Out {
  float4 position : POSITION;
  float2 uv[4] : TEXCOORD0;
};

// GLOBAL: LEGOBATMAN 0x00873d78 g_unk00873d78 vs_1_1 blurSM1_vx /Gpp
BlurSM1Out blurSM1_vx(float4 position : POSITION, float2 uv : TEXCOORD0) {
  BlurSM1Out OUT;
  OUT.position = position;
  for (int i = 0; i < 4; i++)
    OUT.uv[i] = (uv + SM1_UVOffsets[i]) * SM1_ScaleBias.xy + SM1_ScaleBias.zw;
  return OUT;
}

// GLOBAL: LEGOBATMAN 0x00873ef8 g_unk00873ef8 ps_1_1 blurSM1_px /Gpp /LD
float4 blurSM1_px(float2 uv[4] : TEXCOORD0) : COLOR {
  float4 color = tex2D(color_tex0, uv[0]) * SM1_Weights.x;
  color += tex2D(color_tex1, uv[1]) * SM1_Weights.y;
  color += tex2D(color_tex2, uv[2]) * SM1_Weights.z;
  color += tex2D(color_tex3, uv[3]) * SM1_Weights.w;
  return color;
}

// A depth buffer read as a colour has its 24 bits in three channels.
float decodeDepth(float3 rgb) {
  return dot(floor(rgb * 255 + 0.5), float3(65536, 256, 1) / 16777215);
}

// GLOBAL: LEGOBATMAN 0x00874100 g_unk00874100 ps_3_0 showDepth_px
float4 showDepth_px(float2 uv : TEXCOORD0) : COLOR {
  float3 depth = tex2D(diffuse_tex, uv).xyz;
  return float4((depth - depth_modifiers.x) / (1 - depth_modifiers.x), 1);
}

// GLOBAL: LEGOBATMAN 0x00874260 g_unk00874260 ps_3_0 showDepthRGB_px
float4 showDepthRGB_px(float2 uv : TEXCOORD0) : COLOR {
  float3 depth = decodeDepth(tex2D(diffuse_tex, uv).xyz);
  return float4((depth - depth_modifiers.x) / (1 - depth_modifiers.x), 1);
}
