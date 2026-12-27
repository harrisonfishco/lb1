// Films, whose pictures come from the decoder as brightness and two colour
// differences.

float4x4 g_ViewProj : register(c0);
float4x4 g_World : register(c16);

sampler2D tex0 : register(s0);
sampler2D tex1 : register(s1);
sampler2D tex2 : register(s2);

struct MovieOut {
  float4 position : POSITION;
  float2 uv : TEXCOORD0;
  float4 color : COLOR0;
};

// GLOBAL: LEGOBATMAN 0x00896b98 g_unk00896b98 vs_1_1 movieScreen_vx /Gpp
MovieOut movieScreen_vx(float4 position : POSITION, float2 uv : TEXCOORD0, float4 color : COLOR0) {
  MovieOut OUT;
  OUT.position = position;
  OUT.uv = uv;
  OUT.color = color;
  return OUT;
}

// GLOBAL: LEGOBATMAN 0x00896c48 g_unk00896c48 vs_1_1 movieWorld_vx /Gpp
MovieOut movieWorld_vx(float4 position : POSITION, float2 uv : TEXCOORD0, float4 color : COLOR0) {
  MovieOut OUT;
  OUT.position = mul(mul(position, g_World), g_ViewProj);
  OUT.uv = uv;
  OUT.color = color;
  return OUT;
}

// GLOBAL: LEGOBATMAN 0x00896db8 g_unk00896db8 ps_2_0 movie_px /Gpp
float4 movie_px(float2 uv : TEXCOORD0, float4 color : COLOR0) : COLOR {
  float4 yuv = float4(tex2D(tex0, uv).x, tex2D(tex1, uv).x, tex2D(tex2, uv).x, 1);
  float4 rgb;
  rgb.x = dot(float4(1.16412354, 1.59579468, 0, -0.87065506), yuv);
  rgb.y = dot(float4(1.16412354, -0.813476563, -0.391448975, 0.529705048), yuv);
  rgb.z = dot(float4(1.16412354, 0, 2.01782227, -1.08166885), yuv);
  rgb.w = 1;
  return rgb * color * 2;
}

// GLOBAL: LEGOBATMAN 0x00896fd8 g_unk00896fd8 ps_1_1 movieSM1_px /Gpp /LD
float4 movieSM1_px(float2 uv : TEXCOORD0, float4 color : COLOR0) : COLOR {
  return float4(tex2D(tex0, uv).xyz, 1) * color * 2;
}

struct ModulateOut {
  float4 position : POSITION;
  float2 uv0 : TEXCOORD0;
  float2 uv1 : TEXCOORD1;
};

// GLOBAL: LEGOBATMAN 0x008974f0 g_unk008974f0 vs_1_1 modulate_vx /Gpp
ModulateOut modulate_vx(float4 position : POSITION, float2 uv : TEXCOORD0) {
  ModulateOut OUT;
  OUT.position = position;
  OUT.uv0 = uv;
  OUT.uv1 = uv;
  return OUT;
}

// GLOBAL: LEGOBATMAN 0x00897590 g_unk00897590 ps_1_1 modulate_px /Gpp /LD
float4 modulate_px(float2 uv0 : TEXCOORD0, float2 uv1 : TEXCOORD1) : COLOR {
  float4 color = tex2D(tex0, uv0);
  return float4(tex2D(tex1, uv1).xyz * color.xyz * 2, color.w);
}
