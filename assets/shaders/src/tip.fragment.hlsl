
Texture2D<float4> Blank : register(t0, space2);
SamplerState BlankSampler : register(s0, space2);

cbuffer Tip : register(b0, space3) {
  float2 at;
  float2 halves;
  float2 along;
  float flat;
  float rim;
  float square;
  float cross;
  float hard;
  float texel;
  float4 film;
  float4 light;
  float4 dark;
};

static const float GAP = 3.0, ARM = 5.0, SEEN = 1.5;

float lined(float off) { return saturate(1.0 - abs(off)); }

float2 past(float2 off) {
  if (square > 0.0) {
    float2 gone = abs(off) - halves;
    return float2(max(gone.x, gone.y), 1.0);
  }
  float2 own = float2(
    off.x * along.x - off.y * along.y, off.x * along.y + off.y * along.x);
  float far = length(float2(own.x, own.y * flat)) + 1e-6;
  float steep = length(float2(own.x, own.y * flat * flat)) / far;
  return float2(far - halves.x, max(steep, 1e-3));
}

float laid(float2 edge) {
  if (hard > 0.0) return saturate(0.5 - edge.x / edge.y);
  float thin = rim / edge.y;
  float bent = min(thin, 1.0), wide = max(thin, 1.0);
  float t = saturate((1.0 + bent) * 0.5 + edge.x / (edge.y * wide));
  float curve = t * t * (3.0 - 2.0 * t);
  return 1.0 - t - (curve - t) * bent;
}

float2 armed(float2 off) {
  float2 way = abs(off);
  float2 from = halves + GAP;
  bool across = way.x > from.x && way.x < from.x + ARM;
  bool down = way.y > from.y && way.y < from.y + ARM;
  float2 sum = float2(0.0, 0.0);
  if (across) sum = float2(lined(off.y), lined(off.y - 1.0));
  if (down) sum = max(sum, float2(lined(off.x), lined(off.x - 1.0)));
  return sum;
}

float4 over(float4 below, float4 ink, float part) {
  float share = ink.a * part;
  return float4(ink.rgb * share, share) + below * (1.0 - share);
}

float4 main(float4 position : SV_Position) : SV_Target0 {
  float2 off = position.xy - at;
  float2 edge = past(off);
  float away = edge.x / edge.y;
  float4 sum = over(float4(0.0, 0.0, 0.0, 0.0), film, laid(edge));
  if (cross < 1.0 || halves.x > SEEN) {
    sum = over(sum, dark, lined(away - 0.5));
    sum = over(sum, light, lined(away + 0.5));
  }
  if (cross > 0.0) {
    float2 middle = square > 0.0 ? off : position.xy - floor(at) - 0.5;
    float2 arms = armed(middle);
    sum = over(over(sum, dark, arms.y), light, arms.x);
  }
  if (texel > 0.0) sum *= Blank.Load(int3(0, 0, 0));
  return float4(sum.rgb / max(sum.a, 1e-6), sum.a);
}
