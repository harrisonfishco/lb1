// The programs of the material system itself, for particles, the flat things
// drawn on the screen and films: Nu360MtlInit.

float4x4 viewProj : register(c0);
float4x4 view : register(c12);
float4 kTint : register(c40);
float4 fog_params : register(c48);
float4x4 faceOnMtx : register(c80);
float4 faceOnMag : register(c84);
float4x4 viewMtx : register(c85);
float4 faceOnTranslation : register(c89);
float4 g_CaspianMapScaleBias : register(c95);

float4 fog_color : register(c0);

sampler2D diffuse_tex : register(s0);
sampler2D backBuffer_tex : register(s0);
sampler2D stencil_tex : register(s0);
sampler2D distort_tex : register(s1);
sampler2D alphaMap_tex : register(s1);

struct ColoredOut {
  float4 position : POSITION;
  float4 color : COLOR0;
  float4 uv : TEXCOORD0;
};

// GLOBAL: LEGOBATMAN 0x008956a0 g_unk008956a0 vs_1_1 colored_vx /Gpp
ColoredOut colored_vx(float4 position : POSITION, float4 color : COLOR0, float2 uv : TEXCOORD0) {
  ColoredOut OUT;
  OUT.position = mul(position, viewProj);
  OUT.color = color;
  OUT.uv = float4(uv, 1, 1);
  return OUT;
}

// GLOBAL: LEGOBATMAN 0x008957d0 g_unk008957d0 ps_1_1 colored_px /Gpp /LD
float4 colored_px(float4 color : COLOR0, float2 uv : TEXCOORD0) : COLOR {
  return tex2D(diffuse_tex, uv) * color * 2;
}

// GLOBAL: LEGOBATMAN 0x00895880 g_unk00895880 vs_2_0 distort_vx /Gpp
ColoredOut distort_vx(float4 position : POSITION, float4 color : COLOR0, float2 uv : TEXCOORD0) {
  ColoredOut OUT;
  OUT.position = mul(position, viewProj);
  OUT.color = color;
  OUT.uv.xy = OUT.position.xy / OUT.position.w * float2(0.5, -0.5) + 0.5;
  OUT.uv.zw = uv;
  return OUT;
}

// GLOBAL: LEGOBATMAN 0x008959e8 g_unk008959e8 ps_2_0 distort_px /Gpp
float4 distort_px(float4 color : COLOR0, float4 uv : TEXCOORD0) : COLOR {
  float3 distort = tex2D(distort_tex, uv.zw).xyz - float3(0.5, 0.5, 0);
  distort *= float3(0.01, 0.01, 1);
  float4 behind = tex2D(backBuffer_tex, distort.xy + uv.xy) * color;
  behind *= float4(float3(1, 1, 1) * 2, distort.z);
  return float4(behind.xyz, behind.w * 2);
}

// GLOBAL: LEGOBATMAN 0x00895bd8 g_unk00895bd8 vs_1_1 distortSM1_vx /Gpp
ColoredOut distortSM1_vx(float4 position : POSITION, float4 color : COLOR0) {
  ColoredOut OUT;
  OUT.position = mul(position, viewProj);
  OUT.color = color;
  OUT.uv = float4((OUT.position.xy / OUT.position.w + 0.01) * float2(0.5, -0.5) + 0.5, 1, 1);
  return OUT;
}

// GLOBAL: LEGOBATMAN 0x00895d38 g_unk00895d38 ps_1_1 distortSM1_px /Gpp /LD
float4 distortSM1_px(float4 color : COLOR0, float2 uv : TEXCOORD0) : COLOR {
  return float4(tex2D(backBuffer_tex, uv).xyz * color.xyz * 2, 0);
}

struct FaceOnOut {
  float4 position : POSITION;
  float4 color : COLOR0;
  float2 uv : TEXCOORD0;
  float3 fog : TEXCOORD1;
};

// A particle: a square that faces the camera.
// GLOBAL: LEGOBATMAN 0x00895e10 g_unk00895e10 vs_1_1 faceOn_vx /Gpp
FaceOnOut faceOn_vx(float3 position : POSITION, float4 color : COLOR0, float2 uv : TEXCOORD0,
                    float2 corner : TEXCOORD1) {
  FaceOnOut OUT;
  corner = float2(-corner.x, corner.y) * faceOnMag.x;
  float4 center = mul(float4(position, 1), faceOnMtx);
  center.xyz += faceOnTranslation.xyz;
  float4 world = mul(float4(corner, 0, 1), viewMtx);
  world.xyz += center.xyz;
  float4 eye = mul(world, view);
  float distance = length(eye.xyz / eye.w) * fog_params.w;
  OUT.fog.x = 1 / exp(distance * distance);
  OUT.fog.yz = 0;
  OUT.position = mul(world, viewProj);
  OUT.color = float4(color.xyz, color.w * kTint.w) * float4(kTint.xyz, 2);
  OUT.uv = uv * float2(-1, 1);
  return OUT;
}

// GLOBAL: LEGOBATMAN 0x00896238 g_unk00896238 ps_1_1 faceOnSM1_px /Gpp /LD
float4 faceOnSM1_px(float4 color : COLOR0, float2 uv : TEXCOORD0, float3 fog : TEXCOORD1) : COLOR {
  float4 lit = tex2D(diffuse_tex, uv) * color;
  return float4(lerp(fog_color.xyz, lit.xyz, fog.x), lit.w);
}

struct FaceOnPixel {
  float4 color : COLOR0;
  float4 normal : COLOR1;
};

// GLOBAL: LEGOBATMAN 0x00896368 g_unk00896368 ps_2_0 faceOn_px /Gpp
FaceOnPixel faceOn_px(float4 color : COLOR0, float2 uv : TEXCOORD0, float3 fog : TEXCOORD1) {
  FaceOnPixel OUT;
  float4 lit = tex2D(diffuse_tex, uv) * color;
  OUT.color = float4(lerp(fog_color.xyz, lit.xyz, fog.x), lit.w);
  OUT.normal = float4(0.5, 0.5, 0.5, 1);
  return OUT;
}

struct ScreenOut {
  float4 position : POSITION;
  float4 color : COLOR0;
  float2 uv : TEXCOORD0;
};

// GLOBAL: LEGOBATMAN 0x008964d8 g_unk008964d8 vs_1_1 screen_vx /Gpp
ScreenOut screen_vx(float4 position : POSITION, float4 color : COLOR0, float2 uv : TEXCOORD0) {
  ScreenOut OUT;
  OUT.position = position;
  OUT.color = color;
  OUT.uv = uv;
  return OUT;
}

// GLOBAL: LEGOBATMAN 0x00896588 g_unk00896588 ps_1_1 screen_px /Gpp /LD
float4 screen_px(float4 color : COLOR0, float2 uv : TEXCOORD0) : COLOR {
  return tex2D(diffuse_tex, uv) * color;
}

// GLOBAL: LEGOBATMAN 0x00896638 g_unk00896638 ps_1_1 white_px /Gpp /LD
float4 white_px() : COLOR {
  return 1;
}

struct AlphaMappedOut {
  float4 position : POSITION;
  float4 color : COLOR0;
  float2 uv : TEXCOORD0;
  float2 alphaUV : TEXCOORD1;
};

// GLOBAL: LEGOBATMAN 0x00896bc0 g_unk00896bc0 vs_1_1 alphaMapped_vx /Gpp
AlphaMappedOut alphaMapped_vx(float4 position : POSITION, float4 color : COLOR0, float2 uv : TEXCOORD0) {
  AlphaMappedOut OUT;
  OUT.position = position;
  OUT.color = color;
  OUT.uv = uv;
  OUT.alphaUV = (position.xy * float2(0.5, -0.5) + 0.5) * g_CaspianMapScaleBias.xy + g_CaspianMapScaleBias.zw;
  return OUT;
}

// GLOBAL: LEGOBATMAN 0x00896ce8 g_unk00896ce8 ps_1_1 alphaMapped_px /Gpp /LD
float4 alphaMapped_px(float4 color : COLOR0, float2 uv : TEXCOORD0, float2 alphaUV : TEXCOORD1) : COLOR {
  float4 lit = tex2D(diffuse_tex, uv) * color * 2;
  lit.w *= tex2D(alphaMap_tex, alphaUV).w;
  return lit;
}

// Shows the stencil: its top two bits in red and green, the next two in blue
// and the low four in alpha.
// GLOBAL: LEGOBATMAN 0x00896de0 g_unk00896de0 ps_3_0 showStencil_px
float4 showStencil_px(float2 uv : TEXCOORD0) : COLOR {
  half4 color;
  half stencil = tex2D(stencil_tex, uv).z;
  half b0 = stencil >= (128 - 0.001) / 255;
  stencil -= b0 * (128.0 / 255);
  color.x = b0;
  half b1 = stencil >= (64 - 0.001) / 255;
  stencil -= b1 * (64.0 / 255);
  color.y = b1;
  half b2 = stencil >= (32 - 0.001) / 255;
  stencil -= b2 * (32.0 / 255);
  half b3 = stencil >= (16 - 0.001) / 255;
  stencil -= b3 * (16.0 / 255);
  color.z = (b2 * 32 + b3 * 16) / 48;
  color.w = stencil * 17;
  return color;
}
