// Hair and fur: each strand is a strip along a cubic curve, widened towards
// the camera in the vertex program. FUR takes the colour from the skin below
// it, otherwise the strand has its own at the base and at the tip.

float4x4 viewProj : register(c0);
float4x4 vs_view : register(c12);
float4x4 world : register(c16);
float4 worldCamPos : register(c39);
float4 vs_screenSize : register(c45);
float4 VSParams : register(c200);  // y: how flat it lies, zw: alpha at the base and the tip
float4 VSParams2 : register(c201); // x: alpha per pixel of width

struct StrandIn {
  float4 along : POSITION0; // x: along the curve, y: side
  float4 curve0 : POSITION1;
  float4 curve1 : POSITION2;
  float4 curve2 : POSITION3; // w: width at the base
  float4 curve3 : POSITION4; // w: width at the tip
  float4 normal : POSITION5;
};

struct StrandOut {
  float4 position : POSITION;
  float3 tangent : TEXCOORD0;
  float4 side : TEXCOORD1; // w: height in the world
  float3 eye : TEXCOORD2;
  float3 normal : TEXCOORD3;
  float4 uv : TEXCOORD4; // w: alpha
  float4 surface : TEXCOORD5; // w: distance
  float4 screen : TEXCOORD6;
};

// GLOBAL: LEGOBATMAN 0x008933b0 g_unk008933b0 vs_3_0 strand_vx
StrandOut strand_vx(StrandIn IN) {
  StrandOut OUT;
  float t = IN.along.x;
  float s = 1 - t;
  float3 position = IN.curve0.xyz * (s * s * s) + 3 * IN.curve1.xyz * (s * s * t) +
                    3 * IN.curve2.xyz * (s * t * t) + IN.curve3.xyz * (t * t * t);
  float3 toCamera = worldCamPos.xyz - position;
  OUT.surface.w = length(toCamera);
  toCamera /= OUT.surface.w;
  float4 clip = mul(float4(position, 1), viewProj);
  float2 center = clip.xy / clip.w;
  float width = (IN.curve2.w * s + IN.curve3.w * t) * IN.along.y;
  float3 normal = normalize(IN.normal.xyz);
  float3 facing = normal * VSParams.y + toCamera * (1 - VSParams.y);

  float4 slope = t * t * float4(-3, 9, -9, 3);
  slope = t * float4(6, -12, 6, 0) + slope;
  slope.xy += float2(-3, 3);
  float3 tangent = normalize(IN.curve0.xyz * slope.x + IN.curve1.xyz * slope.y +
                             IN.curve2.xyz * slope.z + IN.curve3.xyz * slope.w);
  float3 side = normalize(cross(facing, tangent));

  float4 edge = mul(float4(position - side * width, 1), viewProj);
  float2 across = (edge.xy / edge.w - center) * vs_screenSize.xy * 0.5;
  float pixels = max(length(across), 0.0001);
  OUT.uv.w = saturate(pixels * VSParams2.x) * lerp(VSParams.z, VSParams.w, t);
  pixels = min(pixels, 1);

  OUT.tangent = mul(tangent, (float3x3)vs_view);
  OUT.side.xyz = mul(side, (float3x3)vs_view);
  // No strand gets thinner than a pixel.
  position -= side * (width * lerp(1 / pixels, 1, VSParams.y));
  OUT.eye = mul(float4(position, 1), vs_view).xyz;
  OUT.normal = mul(IN.normal.xyz, (float3x3)vs_view);
  float4 inWorld = mul(float4(position, 1), world);
  OUT.side.w = inWorld.y;
  OUT.position = mul(inWorld, viewProj);
  OUT.screen = OUT.position;
  OUT.uv.xyz = float3(t, IN.along.y * 2, 1);
  OUT.surface.x = IN.curve0.w;
  OUT.surface.y = IN.curve1.w;
  OUT.surface.z = IN.curve2.w;
  return OUT;
}

float4 sceneAmbientColor : register(c28);
float4 lightColor0 : register(c29);
float4 lightColor1 : register(c30);
float4 lightColor2 : register(c31);
float4 lightPosition0 : register(c32);
float4 lightPosition1 : register(c33);
float4 lightPosition2 : register(c34);
float4 fs_screenSize : register(c45);
float4 fs_projection_params : register(c49);
float4 specLightColor0 : register(c81);
float4 specLightColor1 : register(c82);
float4 specLightColor2 : register(c83);
float4 specLightPosition0 : register(c84);
float4 specLightPosition1 : register(c85);
float4 specLightPosition2 : register(c86);
float3 kBaseColour : register(c202);
float3 kTipColour : register(c203);
float3 kBaseAmbientColour : register(c204);
float3 kTipAmbientColour : register(c205);
float3 kInputSpecularColour : register(c206);
float4 PSParams : register(c211);  // x: shine, y: how soft the sides are
float4 PSParams2 : register(c212); // x: wrap, y: diffuse environment, zw: reflection, its falloff
float4 PSParams3 : register(c213); // xy: depths where it starts to fade, zw: how fast
float4x4 envMtx : register(c214);
float4 PSReflectParams : register(c218); // x: depth below the mirror, yz: power and strength there

#ifdef FUR
sampler2D diffuse_tex : register(s0);
sampler2D normalmap_tex : register(s1);
sampler2D surf_diff_tex : register(s3);
#else
sampler2D base_diff_tex : register(s0);
sampler2D tip_diff_tex : register(s3);
#endif
sampler2D specular_tex : register(s2);
sampler2D surf_spec_tex : register(s4);
sampler2D depth_buffer : register(s5);
samplerCUBE diffenv_tex : register(s6);

struct StrandPixel {
  float4 color : COLOR0;
  float4 normal : COLOR1;
  float4 albedo : COLOR2;
  float4 depth : COLOR3;
};

// GLOBAL: LEGOBATMAN 0x00893be0 g_unk00893be0 ps_3_0 strand_px /DFUR=1
// GLOBAL: LEGOBATMAN 0x00894a68 g_unk00894a68 ps_3_0 strand_px
StrandPixel strand_px(float3 tangent : TEXCOORD0, float4 side : TEXCOORD1, float3 eye : TEXCOORD2,
                      float3 normal : TEXCOORD3, float4 uv : TEXCOORD4, float4 surface : TEXCOORD5,
                      float4 screen : TEXCOORD6) {
  StrandPixel OUT;
  float3 ndc = screen.xyz / screen.w;
  float3 half_ndc = ndc * float3(0.5, 0.5, 1);
  float2 screenUV = float2(half_ndc.x, -half_ndc.y) + 0.5 + fs_screenSize.zw * 0.5;
  OUT.depth = half_ndc.z;
  float2 behind = tex2D(depth_buffer, screenUV).x * 1000 + PSParams3.xy;
  float z = fs_projection_params.x / (1 - ndc.z * fs_projection_params.w);
  float2 fade = float2(z - behind.x, behind.y - z) * PSParams3.zw + 0.001;
  clip(fade);
  float alpha = min(min(fade.x, fade.y), 1);

  OUT.color = float4(1, 1, 1, 0);
  OUT.normal = float4(0, 0, 0, 1);
  OUT.albedo = 0;
  if (alpha > 0.001) {
    eye = normalize(eye);
    normal = normalize(normal);
    float edge = dot(eye, normal);
    float3 facing = float3(dot(normal, lightPosition0.xyz), dot(normal, lightPosition1.xyz),
                           dot(normal, lightPosition2.xyz));
    float3 wrapped = saturate(facing * (0.3 * PSParams2.x) + 1);

    tangent = normalize(tangent);
#ifdef FUR
    float2 strandUV = float2(uv.y * 0.5 + 0.5, 1 - uv.x);
#endif
    OUT.normal = float4(normal.xy * 0.5 + 0.5, 1, 1);
    facing = max(facing, 0);
    float4 skin = float4(surface.x, 1 - surface.y, 0, 0);
#ifdef FUR
    float4 color = tex2Dlod(surf_diff_tex, skin);
    float3 specular = tex2Dlod(surf_spec_tex, skin).xyz;
    float bend = (tex2D(normalmap_tex, strandUV).x - 0.5) * 2;
    clip(color.w - 1.0 / 256);
    tangent = normalize(tangent * sqrt(1 - abs(bend)) + normalize(side.xyz) * bend);
#endif
    float3 along = float3(dot(tangent, lightPosition0.xyz), dot(tangent, lightPosition1.xyz),
                          dot(tangent, lightPosition2.xyz));
    float3 diffuse = saturate(sqrt(1 - along * along)) * wrapped;
    float3 light = lightColor0.xyz * diffuse.x + lightColor1.xyz * diffuse.y + lightColor2.xyz * diffuse.z;
    light += texCUBE(diffenv_tex, mul((float3x3)envMtx, normal)).xyz * PSParams2.y;

#ifdef FUR
    color *= tex2D(diffuse_tex, strandUV);
    specular *= tex2D(specular_tex, strandUV).xyz;
    float4 albedo = color * float4(lerp(kBaseColour, kTipColour, uv.x), 1);
#else
    float4 color = float4(lerp(tex2Dlod(base_diff_tex, skin).xyz,
                               tex2Dlod(tip_diff_tex, skin).xyz, uv.x), 1);
    float3 specular = tex2Dlod(surf_spec_tex, skin).xyz;
    float4 albedo = float4(lerp(kBaseColour, kTipColour, uv.x) * color.xyz, 1);
#endif

    float eyeAlong = dot(eye, tangent);
    float3 reflection = texCUBE(diffenv_tex, mul((float3x3)envMtx, reflect(eye, normal))).xyz * PSParams2.z;
    reflection *= pow(1 - abs(edge), PSParams2.w);
    float3 lit = albedo.xyz * light + reflection;

    along = float3(dot(tangent, specLightPosition0.xyz), dot(tangent, specLightPosition1.xyz),
                   dot(tangent, specLightPosition2.xyz));
    float3 shine = max(saturate(sqrt(1 - along * along)) * sqrt(1 - eyeAlong * eyeAlong) + eyeAlong * along, 0);
    shine = facing * pow(shine, PSParams.x);
    float3 highlight = specLightColor0.xyz * shine.x + specLightColor1.xyz * shine.y + specLightColor2.xyz * shine.z;
#ifndef FUR
    specular *= tex2D(specular_tex, float2(uv.y * 0.5 + 0.5, 1 - uv.x)).xyz * kInputSpecularColour;
#else
    specular *= kInputSpecularColour;
#endif
    lit += specular * highlight;
    lit += color.xyz * lerp(kBaseAmbientColour, kTipAmbientColour, uv.x) * sceneAmbientColor.xyz;

    float mirrored = pow(saturate((PSReflectParams.x + side.w) / PSReflectParams.x), PSReflectParams.y) * PSReflectParams.z;
    lit *= max(side.w >= 0 ? 1 : 0, mirrored);

#ifdef FUR
    float cover = alpha * saturate(albedo.w);
#else
    float cover = alpha * saturate((1 - pow(saturate(abs(uv.y)), PSParams.y)) * uv.w);
#endif
    OUT.color = float4(lit, cover);
    OUT.albedo = float4(albedo.xyz, 1);
  }
  return OUT;
}

struct StrandDepth {
  float4 depth : COLOR0;
  float4 unused1 : COLOR1;
  float4 unused2 : COLOR2;
  float4 unused3 : COLOR3;
};

// Only the depth, for the pass before the shading.
// GLOBAL: LEGOBATMAN 0x00895830 g_unk00895830 ps_3_0 strandDepth_px /DFUR=1
// GLOBAL: LEGOBATMAN 0x00895a20 g_unk00895a20 ps_3_0 strandDepth_px
StrandDepth strandDepth_px(float4 uv : TEXCOORD4, float4 screen : TEXCOORD6) {
  StrandDepth OUT;
#ifdef FUR
  clip(tex2D(diffuse_tex, float2(uv.y * 0.5 + 0.5, 1 - uv.x)).w - 1.0 / 256);
#endif
  OUT.depth = fs_projection_params.x / (1 - screen.z / screen.w * fs_projection_params.w) * 0.001;
  OUT.unused1 = 0;
  OUT.unused2 = 0;
  OUT.unused3 = 0;
  return OUT;
}
