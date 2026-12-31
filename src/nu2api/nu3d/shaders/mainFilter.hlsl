// Bloom and depth of field: NuMainFilter.

// Shader model 1 has few constants, so there they start at c0.
#ifdef SM1
#define REGISTER(r, sm1) : register(sm1)
#else
#define REGISTER(r, sm1) : register(r)
#endif

float4x4 view : register(c12);
float4 projection_params : register(c49);
float4 frustum_params : register(c50);

float2 dofParams : register(c128);
float4 bloomFactors REGISTER(c130, c0);
float4 CoCParams : register(c131);
float4x4 motion_mtx : register(c132);
float4 bloomRadian_params REGISTER(c136, c1);
float4 bloomRadian_params2 REGISTER(c137, c2);
float4 bloomRadian_params3 REGISTER(c138, c3);
float threshold : register(c174);

sampler2D fullColor_tex : register(s0);
sampler2D diffuse_tex : register(s0);
sampler2D CoC_tex : register(s1);
sampler2D depth_tex : register(s2);
sampler2D blur_tex : register(s3);
sampler2D mipColor_tex : register(s4);
#ifdef STENCIL_TO_ALPHA
sampler2D stencilValues_tex : register(s1);
#else
sampler2D stencilValues_tex : register(s5);
#endif

struct FilterOut {
  float4 position : POSITION;
  float2 uv : TEXCOORD0;
#ifdef SM1
  float2 uv3 : TEXCOORD3; // where blur_tex is read, as ps_1_1 ties the two
#endif
#if DOF
  float2 dof : TEXCOORD1;
#endif
#if BLOOM
  float4 bloom : TEXCOORD2;
#endif
};

// The direction from the camera of what is at a point of the screen.
float3 eyeDirection(float2 position) {
  float2 screen = position * 0.5 + 0.5;
  return normalize(float3(screen * frustum_params.yw + frustum_params.xz, projection_params.x));
}

// The bloom grows with the height of the view...
float bloomHeight(float up) {
  float height = saturate((up * 0.5 + 0.5 - bloomRadian_params.z) * bloomRadian_params.w);
  return height * bloomRadian_params.y + bloomRadian_params.x;
}

// ...and around a light.
float bloomLight(float3 direction) {
  float angle = acos(saturate(dot(direction, bloomRadian_params3.xyz)));
  float distance = saturate((angle - bloomRadian_params2.z) * bloomRadian_params2.w);
  return (1 - pow(distance, bloomRadian_params3.w)) * bloomRadian_params2.y;
}

// GLOBAL: LEGOBATMAN 0x008742a8 g_unk008742a8 vs_1_1 filter_vx /Gpp /DBLOOM=1
// GLOBAL: LEGOBATMAN 0x00874840 g_unk00874840 vs_1_1 filter_vx /Gpp /DBLOOM=2
// GLOBAL: LEGOBATMAN 0x00874fa8 g_unk00874fa8 vs_1_1 filter_vx /Gpp /DBLOOM=1 /DSM1=1
// GLOBAL: LEGOBATMAN 0x00875470 g_unk00875470 vs_1_1 filter_vx /Gpp /DBLOOM=2 /DSM1=1
// GLOBAL: LEGOBATMAN 0x008772d8 g_unk008772d8 vs_3_0 filter_vx /Gpp /DDOF=1
// GLOBAL: LEGOBATMAN 0x008773d0 g_unk008773d0 vs_3_0 filter_vx /Gpp /DDOF=1 /DBLOOM=1
// GLOBAL: LEGOBATMAN 0x008776a0 g_unk008776a0 vs_3_0 filter_vx /Gpp /DDOF=1 /DBLOOM=2
FilterOut filter_vx(float4 position : POSITION, float2 uv : TEXCOORD0) {
  FilterOut OUT;
  OUT.position = position;
  OUT.uv = uv;
#ifdef SM1
  OUT.uv3 = uv;
#endif
#if DOF
  OUT.dof = dofParams;
#endif
#if BLOOM
  float3 eye = eyeDirection(position.xy);
#if BLOOM == 1
  float bloom = bloomHeight(dot(view[1].xyz, eye));
  OUT.bloom = float4(bloom * bloomFactors.x, bloomFactors.yz, bloom);
#else
  float3 direction = mul((float3x3)view, eye);
  float bloom = bloomHeight(direction.y) + bloomLight(direction);
  OUT.bloom = float4(bloom * bloomFactors.x, bloomFactors.yzw);
#endif
#endif
  return OUT;
}

// What glows by itself, in the blur's alpha or the stencil, glows the more.
float3 bloomed(float3 color, float2 uv, float2 bloom) {
  float4 stencil = tex2D(stencilValues_tex, uv);
  float4 blur = tex2D(blur_tex, uv);
  float glow = 1 - pow(1 - max(stencil.z, blur.w), 10);
  return color + blur.xyz * (glow * bloom.y + bloom.x);
}

// GLOBAL: LEGOBATMAN 0x00874548 g_unk00874548 ps_2_0 bloom_px /Gpp
float4 bloom_px(float2 uv : TEXCOORD0, float2 bloom : TEXCOORD2) : COLOR {
  float4 color = tex2D(fullColor_tex, uv);
  color.xyz = bloomed(color.xyz, uv, bloom);
  return color;
}

// GLOBAL: LEGOBATMAN 0x00874720 g_unk00874720 ps_2_0 bloomOnly_px /Gpp
float4 bloomOnly_px(float2 uv : TEXCOORD0, float2 bloom : TEXCOORD2) : COLOR {
  float4 blur = tex2D(blur_tex, uv);
  return float4(blur.xyz * (bloom.y * blur.w + bloom.x), 1);
}

// GLOBAL: LEGOBATMAN 0x00875258 g_unk00875258 ps_1_1 bloomSM1_px /Gpp /LD
float4 bloomSM1_px(float2 uv : TEXCOORD0, float3 bloom : TEXCOORD2, float2 uv3 : TEXCOORD3) : COLOR {
  float4 color = tex2D(fullColor_tex, uv);
  color.xyz += tex2D(blur_tex, uv3).xyz * bloom.x;
  return color;
}

// GLOBAL: LEGOBATMAN 0x00875380 g_unk00875380 ps_1_1 bloomOnlySM1_px /Gpp /LD
float4 bloomOnlySM1_px(float3 bloom : TEXCOORD2, float2 uv3 : TEXCOORD3) : COLOR {
  return float4(tex2D(blur_tex, uv3).xyz * bloom.x, 1);
}

struct ThresholdOut {
  float4 position : POSITION;
  float4 uv : TEXCOORD0; // zw: where the bloom starts and is full
};

// GLOBAL: LEGOBATMAN 0x00874c58 g_unk00874c58 vs_2_0 threshold_vx /Gpp
ThresholdOut threshold_vx(float4 position : POSITION, float2 uv : TEXCOORD0) {
  ThresholdOut OUT;
  OUT.position = position;
  OUT.uv = float4(uv, threshold * threshold, threshold);
  return OUT;
}

// GLOBAL: LEGOBATMAN 0x00874d38 g_unk00874d38 ps_2_0 threshold_px /Gpp
float4 threshold_px(float4 uv : TEXCOORD0) : COLOR {
  float4 color = tex2D(diffuse_tex, uv.xy);
  float luminance = dot(color.xyz, float3(0.3, 0.59, 0.11));
  float bright = saturate((luminance - uv.z) / (uv.w - uv.z));
  return color * float4(bright.xxx, 1);
}

// GLOBAL: LEGOBATMAN 0x00874e90 g_unk00874e90 ps_2_0 stencilToAlpha_px /Gpp /DSTENCIL_TO_ALPHA=1
float4 stencilToAlpha_px(float2 uv : TEXCOORD0) : COLOR {
  float4 color = tex2D(diffuse_tex, uv);
  color.w = tex2D(stencilValues_tex, uv).z;
  return color;
}

struct CoCOut {
  float4 position : POSITION;
  float2 uv : TEXCOORD0;
  float4 params : TEXCOORD1;
};

// GLOBAL: LEGOBATMAN 0x00875890 g_unk00875890 vs_3_0 CoC_vx /Gpp
CoCOut CoC_vx(float4 position : POSITION, float2 uv : TEXCOORD0) {
  CoCOut OUT;
  OUT.position = position;
  OUT.uv = uv;
  OUT.params = CoCParams;
  return OUT;
}

// A depth buffer read as a colour has its 24 bits in three channels.
float readDepth(float2 uv) {
#ifdef DEPTH_CHANNELS
  float3 rgb = tex2D(depth_tex, uv).DEPTH_CHANNELS;
  return dot(floor(rgb * 255 + 0.5), float3(65536, 256, 1) / 16777215);
#else
  return tex2D(depth_tex, uv).x;
#endif
}

// The circle of confusion: zw have how far out of focus a point is, with FAR
// only beyond the focus, and xy how far it moved since the last frame.
// GLOBAL: LEGOBATMAN 0x00875988 g_unk00875988 ps_3_0 CoC_px /Gpp /DDEPTH_CHANNELS=xyz
// GLOBAL: LEGOBATMAN 0x00875df0 g_unk00875df0 ps_3_0 CoC_px /Gpp /DDEPTH_CHANNELS=xyz /DFAR=1
// GLOBAL: LEGOBATMAN 0x00876258 g_unk00876258 ps_3_0 CoC_px /Gpp
// GLOBAL: LEGOBATMAN 0x00876630 g_unk00876630 ps_3_0 CoC_px /Gpp /DFAR=1
// GLOBAL: LEGOBATMAN 0x00876a08 g_unk00876a08 ps_3_0 CoC_px /Gpp /DDEPTH_CHANNELS=wxy
// GLOBAL: LEGOBATMAN 0x00876e70 g_unk00876e70 ps_3_0 CoC_px /Gpp /DDEPTH_CHANNELS=wxy /DFAR=1
// GLOBAL: LEGOBATMAN 0x00875b48 g_unk00875b48 ps_3_0 CoC_px /Gpp /DDEPTH_CHANNELS=xyz /DMOTION=1
// GLOBAL: LEGOBATMAN 0x00875fb0 g_unk00875fb0 ps_3_0 CoC_px /Gpp /DDEPTH_CHANNELS=xyz /DMOTION=1 /DFAR=1
// GLOBAL: LEGOBATMAN 0x008763d8 g_unk008763d8 ps_3_0 CoC_px /Gpp /DMOTION=1
// GLOBAL: LEGOBATMAN 0x008767b0 g_unk008767b0 ps_3_0 CoC_px /Gpp /DMOTION=1 /DFAR=1
// GLOBAL: LEGOBATMAN 0x00876bc8 g_unk00876bc8 ps_3_0 CoC_px /Gpp /DDEPTH_CHANNELS=wxy /DMOTION=1
// GLOBAL: LEGOBATMAN 0x00877030 g_unk00877030 ps_3_0 CoC_px /Gpp /DDEPTH_CHANNELS=wxy /DMOTION=1 /DFAR=1
float4 CoC_px(float2 uv : TEXCOORD0
#ifndef MOTION
              , float4 CoCParams : TEXCOORD1
#endif
              ) : COLOR {
  float depth = readDepth(uv);
  float focus = CoCParams.x * depth + CoCParams.y;
#ifdef FAR
  float blur = saturate((focus - 1) / CoCParams.z);
#else
  float blur = saturate((abs(focus) - 1) / CoCParams.z);
#endif
  float4 color = 0;
  color.w = sqrt(blur);
#ifdef MOTION
  float4 last = mul(float4(uv, depth, 1), motion_mtx);
  color.xy = (uv - last.xy / last.w + 0.2) * 2.5;
#endif
  color.z = 1 - (focus / 16 + 0.5);
  return color;
}

// GLOBAL: LEGOBATMAN 0x00877a98 g_unk00877a98 ps_3_0 dof_px /Gpp
// GLOBAL: LEGOBATMAN 0x00877fc8 g_unk00877fc8 ps_3_0 dof_px /Gpp
// GLOBAL: LEGOBATMAN 0x008784f8 g_unk008784f8 ps_3_0 dof_px /Gpp
// GLOBAL: LEGOBATMAN 0x00877cc0 g_unk00877cc0 ps_3_0 dof_px /Gpp /DBLOOM=1
// GLOBAL: LEGOBATMAN 0x008781f0 g_unk008781f0 ps_3_0 dof_px /Gpp /DBLOOM=1
// GLOBAL: LEGOBATMAN 0x00878720 g_unk00878720 ps_3_0 dof_px /Gpp /DBLOOM=1
float4 dof_px(float2 uv : TEXCOORD0, float2 dof : TEXCOORD1
#if BLOOM
              , float2 bloom : TEXCOORD2
#endif
              ) : COLOR {
  float4 blurred = tex2Dlod(CoC_tex, float4(uv, 0, dof.y));
  float4 sharp = tex2Dlod(CoC_tex, float4(uv, 0, 0));
  float mip = (blurred.z - sharp.z >= 0 ? blurred.w : sharp.w) * dof.x;
  float3 far = tex2Dlod(mipColor_tex, float4(uv, 0, mip - 1)).xyz;
  float3 color = lerp(tex2D(fullColor_tex, uv).xyz, far, saturate(mip));
#if BLOOM
  color = bloomed(color, uv, bloom);
#endif
  return float4(color, 1);
}

// GLOBAL: LEGOBATMAN 0x00878a28 g_unk00878a28 ps_2_0 stencilBlur_px /Gpp
float4 stencilBlur_px(float2 uv[7] : TEXCOORD0) : COLOR {
  float4 color = tex2D(diffuse_tex, uv[0]);
  float4 blur = color * float4(1, 1, 1.0 / 7, 1.0 / 7);
  for (int i = 1; i < 7; i++)
    blur.zw += tex2D(diffuse_tex, uv[i]).zw / 7;
  blur.zw = max(color.zw, blur.zw);
  return blur;
}
