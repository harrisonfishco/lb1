// NuEdgeAAFilter: softens the pixels that stand out from their neighbours.

float4 g_FilterParams1 : register(c0); // xy: to a corner's tap, z: how much a difference counts
float4 g_FilterParams2 : register(c1); // x: least difference, y: strength

sampler2D fullRes_tex : register(s0);

// GLOBAL: LEGOBATMAN 0x008930b0 g_unk008930b0 ps_3_0 edgeAA_px
half4 edgeAA_px(float2 uv : TEXCOORD0) : COLOR {
  half4 sum = tex2D(fullRes_tex, uv + g_FilterParams1.xy * float2(-1, 1));
  sum += tex2D(fullRes_tex, uv - g_FilterParams1.xy);
  sum += tex2D(fullRes_tex, uv + g_FilterParams1.xy * float2(1, -1));
  sum += tex2D(fullRes_tex, uv + g_FilterParams1.xy);
  half4 color = tex2D(fullRes_tex, uv);
  half3 difference = saturate(abs(color.xyz - (sum.xyz - color.xyz) * 0.333333) * g_FilterParams1.z);
  difference *= difference;
  half edge = (difference.x + difference.y + difference.z) * 0.333333;
  edge *= edge >= g_FilterParams2.x ? 1 : 0;
  return lerp(color, sum * 0.25, edge * g_FilterParams2.y);
}
