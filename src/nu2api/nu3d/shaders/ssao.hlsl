// NuSSAOFilter: how much of the light from all around reaches each pixel, by
// horizon based ambient occlusion as in NVIDIA's sample. DEPTH says where the
// depth is kept: a colour's xyz, a colour's wxy or, by default, a real depth's x.

#define NUM_DIRECTIONS 8
#define NUM_STEPS 8
#define PI 3.14159265

float4 projection_params : register(c49);
float4 g_Params : register(c110);     // x: radius, y: falloff, z: strength
float4 g_Params2 : register(c111);    // x: least angle, z: radius squared, w: its inverse
float4 g_Params3 : register(c112);    // x: where it starts to fade, y: farthest depth, z: 1 / length of the fade
float4 g_FocalLen : register(c113);   // zw: inverse
float4 g_Resolution : register(c114); // zw: inverse
float4 g_Dirs[32] : register(c115);

sampler2D normal_tex : register(s1);
sampler2D depth_tex : register(s2);

struct Screen {
  float4 position : POSITION;
  float2 uv : TEXCOORD0;
  float2 eye : TEXCOORD1;
};

// GLOBAL: LEGOBATMAN 0x0088f988 g_unk0088f988 vs_3_0 ssao_vx
Screen ssao_vx(float4 position : POSITION, float2 uv : TEXCOORD0) {
  Screen OUT;
  OUT.position = position;
  OUT.uv = uv;
  OUT.eye = position.xy / g_FocalLen.xy;
  return OUT;
}

float readDepth(float2 uv) {
#ifdef DEPTH
  float depth = dot(floor(tex2Dlod(depth_tex, float4(uv, 0, 0)).DEPTH * 255 + 0.5),
                    float3(65536, 256, 1) / 16777215);
#else
  float depth = tex2D(depth_tex, uv).x;
#endif
  return projection_params.x / (1 - depth * projection_params.w);
}

float3 eyePosition(float2 uv) {
  float z = readDepth(uv);
  uv = uv * 2 * float2(1, -1) - float2(1, -1);
  return float3(uv * g_FocalLen.zw * z, z);
}

// Pulls what is in front of the pixel's own plane onto it.
float3 tangentPosition(float2 uv, float4 plane) {
  float3 position = eyePosition(uv);
  float facing = dot(plane.xyz, position);
  if (facing < 0)
    position *= plane.w / facing;
  return position;
}

float3 smaller(float3 a, float3 b) {
  return dot(a, a) < dot(b, b) ? a : b;
}

float tanToSin(float x) {
  return x * rsqrt(x * x + 1);
}

// GLOBAL: LEGOBATMAN 0x0088fa98 g_unk0088fa98 ps_3_0 ssao_px /Gfp /DDEPTH=wxy
// GLOBAL: LEGOBATMAN 0x00890b58 g_unk00890b58 ps_3_0 ssao_px /Gfp
// GLOBAL: LEGOBATMAN 0x00891a38 g_unk00891a38 ps_3_0 ssao_px /Gfp /DDEPTH=xyz
float4 ssao_px(float2 uv : TEXCOORD0) : COLOR {
  float3 normal = tex2Dlod(normal_tex, float4(uv, 0, 0)).xyz;
  clip(0.1 - normal.z);
  float3 position = eyePosition(uv);
  clip(g_Params3.y - position.z);

  float2 stepSize = 0.5 * g_Params.x * g_FocalLen.xy / position.z / (NUM_STEPS + 1);

  normal.xy = normal.xy * float2(1, 1) * 2 - float2(1, 1);
  normal.z = -sqrt(1 - dot(normal.xy, normal.xy));
  float4 plane = float4(normal, dot(position, normal));

  float3 right = tangentPosition(uv + float2(g_Resolution.z, 0), plane);
  float3 left = tangentPosition(uv + float2(-g_Resolution.z, 0), plane);
  float3 top = tangentPosition(uv + float2(0, g_Resolution.w), plane);
  float3 bottom = tangentPosition(uv + float2(0, -g_Resolution.w), plane);
  float3 dPdu = smaller(right - position, position - left);
  float3 dPdv = smaller(top - position, position - bottom) * (g_Resolution.y * g_Resolution.z);

  float occlusion = 0;
  for (int d = 0; d < NUM_DIRECTIONS; d++) {
    float2 delta = floor(stepSize * g_Dirs[d].xy * g_Resolution.xy + 0.5);
    float2 deltaUV = delta * g_Resolution.zw;
    float3 tangent = deltaUV.x * dPdu + deltaUV.y * dPdv;
    float angle = atan(-tangent.z * rsqrt(dot(tangent.xy, tangent.xy)));
    float2 at = uv;
    float tanHorizon = tan(min(PI / 2, angle + g_Params2.x));
    float sinHorizon = tanToSin(tanHorizon);
    float sum = 0;
    for (int s = 0; s < NUM_STEPS; s++) {
      at += delta * g_Resolution.zw;
      float3 other = eyePosition(at);
      float distance2 = dot(other - position, other - position);
      if (distance2 < g_Params2.z) {
        float tanOther = (position.z - other.z) * rsqrt(dot(other.xy - position.xy, other.xy - position.xy));
        if (tanOther > tanHorizon) {
          float sinOther = tanToSin(tanOther);
          sum += saturate(1 - g_Params.y * (distance2 * g_Params2.w)) * (sinOther - sinHorizon);
          tanHorizon = tanOther;
          sinHorizon = sinOther;
        }
      }
    }
    occlusion += sum;
  }

  float fade = 1 - saturate((position.z - g_Params3.x) * g_Params3.z);
  return float4(0, 0, 0, occlusion * fade * g_Params.z / NUM_DIRECTIONS);
}

sampler2D color_tex : register(s0);

// Lays a picture's red over the scene as darkness.
// GLOBAL: LEGOBATMAN 0x00892af8 g_unk00892af8 ps_3_0 ssaoBlend_px /Gfp
float4 ssaoBlend_px(float2 uv : TEXCOORD0) : COLOR {
  return float4(0, 0, 0, tex2D(color_tex, uv).x);
}
