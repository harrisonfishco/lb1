// The colour controls: NuProcessColourFilter.

// Shader model 1 has few constants, so there they start at c0.
#ifdef SM1
#define REGISTER(r, sm1) : register(sm1)
#else
#define REGISTER(r, sm1) : register(r)
#endif

float4 bcsg REGISTER(c30, c0); // brightness, contrast, saturation, gamma
float4 cmy : register(c31);

sampler2D color_tex : register(s0);

static const float3 LUMINANCE = float3(0.3, 0.59, 0.11);

// Not in the build: the original adds up the three lerps as they stand, but the
// compiler merges their constants here and needs one instruction more.
// STUB: LEGOBATMAN 0x0088f9e0 g_unk0088f9e0 ps_2_0 processColour_px /Gpp
float4 processColour_px(float2 uv : TEXCOORD0) : COLOR {
  float4 color = tex2D(color_tex, uv);
  float3 tint = lerp(float3(-0.5, 0.5, 0.5), float3(0.5, -0.5, -0.5), cmy.x);
  tint += lerp(float3(0.5, -0.5, 0.5), float3(-0.5, 0.5, -0.5), cmy.y);
  tint += lerp(float3(0.5, 0.5, -0.5), float3(-0.5, -0.5, 0.5), cmy.z);
  float luminance = dot(LUMINANCE, color.xyz);
  color.xyz = luminance - bcsg.z * (luminance - color.xyz);
  color.xyz *= (0.5 - abs(color.xyz - 0.5)) * tint + 1;
  color.xyz = bcsg.y * (color.xyz - 0.5) + (bcsg.x + 0.5);
  return saturate(color);
}

struct FullscreenOut {
  float4 position : POSITION;
  float2 uv : TEXCOORD0;
};

// GLOBAL: LEGOBATMAN 0x0088fc60 g_unk0088fc60 vs_1_1 processColourSM1_vx /Gpp
FullscreenOut processColourSM1_vx(float4 position : POSITION) {
  FullscreenOut OUT;
  OUT.position = position;
  OUT.uv = position.xy * 0.5 + 0.5;
  OUT.uv.y = 1 - OUT.uv.y;
  return OUT;
}

// GLOBAL: LEGOBATMAN 0x0088fd08 g_unk0088fd08 ps_1_1 processColourSM1_px /Gpp /LD /DSM1=1
float4 processColourSM1_px(float2 uv : TEXCOORD0) : COLOR {
  float4 color = tex2D(color_tex, uv);
  float luminance = dot(LUMINANCE, color.xyz);
  color.xyz = luminance - bcsg.z * (luminance - color.xyz);
  return color;
}
