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

// GLOBAL: LEGOBATMAN 0x00874418 g_unk00874418 vs_1_1 filter_vx /Gpp /DBLOOM=1
// GLOBAL: LEGOBATMAN 0x008749b0 g_unk008749b0 vs_1_1 filter_vx /Gpp /DBLOOM=2
// GLOBAL: LEGOBATMAN 0x00875118 g_unk00875118 vs_1_1 filter_vx /Gpp /DBLOOM=1 /DSM1=1
// GLOBAL: LEGOBATMAN 0x008755e0 g_unk008755e0 vs_1_1 filter_vx /Gpp /DBLOOM=2 /DSM1=1
// GLOBAL: LEGOBATMAN 0x00877448 g_unk00877448 vs_3_0 filter_vx /Gpp /DDOF=1
// GLOBAL: LEGOBATMAN 0x00877540 g_unk00877540 vs_3_0 filter_vx /Gpp /DDOF=1 /DBLOOM=1
// GLOBAL: LEGOBATMAN 0x00877810 g_unk00877810 vs_3_0 filter_vx /Gpp /DDOF=1 /DBLOOM=2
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

// GLOBAL: LEGOBATMAN 0x008746b8 g_unk008746b8 ps_2_0 bloom_px /Gpp
float4 bloom_px(float2 uv : TEXCOORD0, float2 bloom : TEXCOORD2) : COLOR {
  float4 color = tex2D(fullColor_tex, uv);
  color.xyz = bloomed(color.xyz, uv, bloom);
  return color;
}

// GLOBAL: LEGOBATMAN 0x00874890 g_unk00874890 ps_2_0 bloomOnly_px /Gpp
float4 bloomOnly_px(float2 uv : TEXCOORD0, float2 bloom : TEXCOORD2) : COLOR {
  float4 blur = tex2D(blur_tex, uv);
  return float4(blur.xyz * (bloom.y * blur.w + bloom.x), 1);
}

// GLOBAL: LEGOBATMAN 0x008753c8 g_unk008753c8 ps_1_1 bloomSM1_px /Gpp /LD
float4 bloomSM1_px(float2 uv : TEXCOORD0, float3 bloom : TEXCOORD2, float2 uv3 : TEXCOORD3) : COLOR {
  float4 color = tex2D(fullColor_tex, uv);
  color.xyz += tex2D(blur_tex, uv3).xyz * bloom.x;
  return color;
}

// GLOBAL: LEGOBATMAN 0x008754f0 g_unk008754f0 ps_1_1 bloomOnlySM1_px /Gpp /LD
float4 bloomOnlySM1_px(float3 bloom : TEXCOORD2, float2 uv3 : TEXCOORD3) : COLOR {
  return float4(tex2D(blur_tex, uv3).xyz * bloom.x, 1);
}

struct ThresholdOut {
  float4 position : POSITION;
  float4 uv : TEXCOORD0; // zw: where the bloom starts and is full
};

// GLOBAL: LEGOBATMAN 0x00874dc8 g_unk00874dc8 vs_2_0 threshold_vx /Gpp
ThresholdOut threshold_vx(float4 position : POSITION, float2 uv : TEXCOORD0) {
  ThresholdOut OUT;
  OUT.position = position;
  OUT.uv = float4(uv, threshold * threshold, threshold);
  return OUT;
}

// GLOBAL: LEGOBATMAN 0x00874ea8 g_unk00874ea8 ps_2_0 threshold_px /Gpp
float4 threshold_px(float4 uv : TEXCOORD0) : COLOR {
  float4 color = tex2D(diffuse_tex, uv.xy);
  float luminance = dot(color.xyz, float3(0.3, 0.59, 0.11));
  float bright = saturate((luminance - uv.z) / (uv.w - uv.z));
  return color * float4(bright.xxx, 1);
}

// GLOBAL: LEGOBATMAN 0x00875000 g_unk00875000 ps_2_0 stencilToAlpha_px /Gpp /DSTENCIL_TO_ALPHA=1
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

// GLOBAL: LEGOBATMAN 0x00875a00 g_unk00875a00 vs_3_0 CoC_vx /Gpp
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
// GLOBAL: LEGOBATMAN 0x00875af8 g_unk00875af8 ps_3_0 CoC_px /Gpp /DDEPTH_CHANNELS=xyz
// GLOBAL: LEGOBATMAN 0x00875f60 g_unk00875f60 ps_3_0 CoC_px /Gpp /DDEPTH_CHANNELS=xyz /DFAR=1
// GLOBAL: LEGOBATMAN 0x008763c8 g_unk008763c8 ps_3_0 CoC_px /Gpp
// GLOBAL: LEGOBATMAN 0x008767a0 g_unk008767a0 ps_3_0 CoC_px /Gpp /DFAR=1
// GLOBAL: LEGOBATMAN 0x00876b78 g_unk00876b78 ps_3_0 CoC_px /Gpp /DDEPTH_CHANNELS=wxy
// GLOBAL: LEGOBATMAN 0x00876fe0 g_unk00876fe0 ps_3_0 CoC_px /Gpp /DDEPTH_CHANNELS=wxy /DFAR=1
// GLOBAL: LEGOBATMAN 0x00875cb8 g_unk00875cb8 ps_3_0 CoC_px /Gpp /DDEPTH_CHANNELS=xyz /DMOTION=1
// GLOBAL: LEGOBATMAN 0x00876120 g_unk00876120 ps_3_0 CoC_px /Gpp /DDEPTH_CHANNELS=xyz /DMOTION=1 /DFAR=1
// GLOBAL: LEGOBATMAN 0x00876548 g_unk00876548 ps_3_0 CoC_px /Gpp /DMOTION=1
// GLOBAL: LEGOBATMAN 0x00876920 g_unk00876920 ps_3_0 CoC_px /Gpp /DMOTION=1 /DFAR=1
// GLOBAL: LEGOBATMAN 0x00876d38 g_unk00876d38 ps_3_0 CoC_px /Gpp /DDEPTH_CHANNELS=wxy /DMOTION=1
// GLOBAL: LEGOBATMAN 0x008771a0 g_unk008771a0 ps_3_0 CoC_px /Gpp /DDEPTH_CHANNELS=wxy /DMOTION=1 /DFAR=1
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

// GLOBAL: LEGOBATMAN 0x00877c08 g_unk00877c08 ps_3_0 dof_px /Gpp
// GLOBAL: LEGOBATMAN 0x00878138 g_unk00878138 ps_3_0 dof_px /Gpp
// GLOBAL: LEGOBATMAN 0x00878668 g_unk00878668 ps_3_0 dof_px /Gpp
// GLOBAL: LEGOBATMAN 0x00877e30 g_unk00877e30 ps_3_0 dof_px /Gpp /DBLOOM=1
// GLOBAL: LEGOBATMAN 0x00878360 g_unk00878360 ps_3_0 dof_px /Gpp /DBLOOM=1
// GLOBAL: LEGOBATMAN 0x00878890 g_unk00878890 ps_3_0 dof_px /Gpp /DBLOOM=1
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

// GLOBAL: LEGOBATMAN 0x00878b98 g_unk00878b98 ps_2_0 stencilBlur_px /Gpp
float4 stencilBlur_px(float2 uv[7] : TEXCOORD0) : COLOR {
  float4 color = tex2D(diffuse_tex, uv[0]);
  float4 blur = color * float4(1, 1, 1.0 / 7, 1.0 / 7);
  for (int i = 1; i < 7; i++)
    blur.zw += tex2D(diffuse_tex, uv[i]).zw / 7;
  blur.zw = max(color.zw, blur.zw);
  return blur;
}
