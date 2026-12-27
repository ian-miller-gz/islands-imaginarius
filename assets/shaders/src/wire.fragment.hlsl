
Texture2D<float4> Blank : register(t0, space2);
SamplerState BlankSampler : register(s0, space2);

static const int MOST = 64;

cbuffer Wire : register(b0, space3) {
  float4 ends[MOST];
  float4 looks[MOST];
  float4 inks[4];
  float4 dim;
  float4 quad[2];
  float count;
  float veiled;
  float texel;
  float spare;
};

float2 corner(int at) {
  float4 pair = quad[at / 2];
  return at % 2 == 0 ? pair.xy : pair.zw;
}

float within(float2 place) {
  float2 across = corner(2) - corner(0), down = corner(3) - corner(1);
  float wound = across.x * down.y - across.y * down.x < 0.0 ? -1.0 : 1.0;
  float part = 1.0;
  for (int one = 0; one < 4; ++one) {
    float2 from = corner(one), way = corner((one + 1) % 4) - from;
    float2 at = place - from;
    float far = (way.x * at.y - way.y * at.x) / max(length(way), 1e-4);
    part = min(part, saturate(far * wound + 0.5));
  }
  return part;
}

float covered(float2 place, float4 two, float halved) {
  float2 way = two.zw - two.xy;
  float run = length(way);
  float2 along = run > 1e-3 ? way / run : float2(1.0, 0.0);
  float reach = run > 1e-3 ? run * 0.5 : halved;
  float2 off = place - (two.xy + two.zw) * 0.5;
  float side = abs(off.x * along.y - off.y * along.x);
  return saturate(halved - side + 0.5) *
         saturate(reach - abs(dot(off, along)) + 0.5);
}

float4 main(float4 position : SV_Position) : SV_Target0 {
  float2 place = position.xy;
  if (veiled > 0.0) return float4(dim.rgb, dim.a * (1.0 - within(place)));
  float4 sum = float4(0.0, 0.0, 0.0, 0.0);
  for (int one = 0; one < int(count); ++one) {
    float4 ink = inks[int(looks[one].y)];
    float part = ink.a * covered(place, ends[one], looks[one].x);
    sum = float4(ink.rgb * part, part) + sum * (1.0 - part);
  }
  if (texel > 0.0) sum *= Blank.Load(int3(0, 0, 0));
  return float4(sum.rgb / max(sum.a, 1e-6), sum.a);
}
