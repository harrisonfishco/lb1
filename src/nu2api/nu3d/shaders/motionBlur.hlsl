// Motion blur: by mixing the last frames in, and at speed by smearing the
// screen away from its middle.

// Shader model 1 has few constants, so there they start at c0.
#ifdef SM1
float2 motionFactors : register(c0);
float4 motionVector : register(c1);
#else
float2 motionFactors : register(c128);
float3 motionVector : register(c129); // xy: along the screen, z: out of it
#endif
float4 motionAccumParams : register(c138);

sampler2D color_tex : register(s0);
sampler2D accum_tex : register(s1);
sampler2D small_tex_pc0 : register(s0);
sampler2D small_tex_pc1 : register(s1);
sampler2D small_tex_pc2 : register(s2);
sampler2D small_tex_pc3 : register(s3);

// GLOBAL: LEGOBATMAN 0x0088ea10 g_unk0088ea10 ps_3_0 accumulate_px /Gpp
float4 accumulate_px(float2 uv : TEXCOORD0) : COLOR {
  return lerp(tex2D(accum_tex, uv), tex2D(color_tex, uv), motionAccumParams.x);
}

// How far to smear at a point: nothing in the middle.
float2 smearAt(float2 uv, float inner) {
  float2 direction = uv - 0.5;
  direction *= smoothstep(inner, 0.5, length(direction));
  return direction * motionVector.z - motionVector.xy;
}

struct SmearOut {
  float4 position : POSITION;
  float3 uv : TEXCOORD0; // z: how much of the smear shows
  float4 taps[3] : TEXCOORD1;
};

// GLOBAL: LEGOBATMAN 0x0088eb60 g_unk0088eb60 vs_2_0 smear_vx /Gpp
SmearOut smear_vx(float4 position : POSITION, float2 uv : TEXCOORD0) {
  SmearOut OUT;
  float2 smear = smearAt(uv, 0.03);
  OUT.position = position;
  OUT.uv.xy = uv;
  OUT.taps[0].xy = uv + smear;
  OUT.taps[0].zw = uv + smear * 2;
  OUT.taps[1].xy = uv + smear * 3;
  OUT.taps[1].zw = uv + smear * 4;
  OUT.taps[2].xy = uv + smear * 5;
  OUT.taps[2].zw = uv + smear * 6;
  OUT.uv.z = saturate(dot(smear, smear) * motionFactors.y);
  return OUT;
}

// GLOBAL: LEGOBATMAN 0x0088ee20 g_unk0088ee20 ps_2_0 smear_px /Gpp
float4 smear_px(float3 uv : TEXCOORD0, float4 taps[3] : TEXCOORD1) : COLOR {
  float3 color = tex2D(small_tex_pc0, taps[0].xy).xyz;
  color += tex2D(small_tex_pc0, taps[0].zw).xyz;
  color += tex2D(small_tex_pc0, taps[1].xy).xyz;
  color += tex2D(small_tex_pc0, taps[1].zw).xyz;
  color += tex2D(small_tex_pc0, taps[2].xy).xyz;
  color += tex2D(small_tex_pc0, taps[2].zw).xyz;
  return float4(color / 6, uv.z);
}

struct SmearSM1Out {
  float4 position : POSITION;
  float4 color : COLOR0; // how much of the smear shows
  float2 uv[4] : TEXCOORD0;
};

// GLOBAL: LEGOBATMAN 0x0088f030 g_unk0088f030 vs_1_1 smearSM1_vx /Gpp /DSM1=1
SmearSM1Out smearSM1_vx(float4 position : POSITION, float2 uv : TEXCOORD0) {
  SmearSM1Out OUT;
  float2 smear = smearAt(uv, 0.1);
  OUT.position = position;
  OUT.uv[0] = uv + smear;
  OUT.uv[1] = uv + smear * 2;
  OUT.uv[2] = uv + smear * 3;
  OUT.uv[3] = uv + smear * 4;
  OUT.color = saturate(dot(smear, smear) * motionFactors.y);
  return OUT;
}

// GLOBAL: LEGOBATMAN 0x0088f2e8 g_unk0088f2e8 ps_1_1 smearSM1_px /Gpp /LD
float4 smearSM1_px(float4 color : COLOR0, float2 uv[4] : TEXCOORD0) : COLOR {
  float3 smeared = tex2D(small_tex_pc0, uv[0]).xyz * 0.25;
  smeared += tex2D(small_tex_pc1, uv[1]).xyz * 0.25;
  smeared += tex2D(small_tex_pc2, uv[2]).xyz * 0.25;
  smeared += tex2D(small_tex_pc3, uv[3]).xyz * 0.25;
  return float4(smeared, color.w);
}
