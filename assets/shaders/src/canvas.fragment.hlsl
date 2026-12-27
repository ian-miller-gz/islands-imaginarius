
Texture2D<float4> Picture : register(t0, space2);
SamplerState PictureSampler : register(s0, space2);

cbuffer Canvas : register(b0, space3) {
  float2 corner;
  float scale;
  float square;
  float4 checker;
  float2 size;
  float level;
  float flags;
  float4 grid;
  float2 strengths;
  float2 spare;
  float4 light;
  float4 dark;
  float4 lie;
};

static const uint CHECKERED = 1u;
static const uint PIXELLED = 2u;
static const uint CELLED = 4u;
static const float3 LIGHTNESS = float3(0.2126, 0.7152, 0.0722);

bool flagged(uint flag) { return (uint(flags) & flag) != 0u; }

static const float LEAST = 0.001;
static const int MOST = 6;

void added(inout float4 sum, float4 texel, float by) {
  sum += float4(texel.rgb * texel.a, texel.a) * by;
}

float4 meant(float4 sum, float whole) {
  return float4(sum.rgb / max(sum.a, 1e-6), sum.a / whole);
}

float4 boxed(float2 low, float2 high) {
  int2 first = int2(floor(low + LEAST));
  int2 last = min(int2(ceil(high - LEAST)), first + MOST);
  float4 sum = float4(0, 0, 0, 0);
  float whole = 0.0;
  for (int y = first.y; y < last.y; ++y)
    for (int x = first.x; x < last.x; ++x) {
      float2 texel = float2(x, y);
      float2 part = min(texel + 1.0, high) - max(texel, low);
      float by = max(part.x, LEAST) * max(part.y, LEAST);
      added(sum, Picture.Load(int3(x, y, 0)), by);
      whole += by;
    }
  return whole <= 0.0 ? sum : meant(sum, whole);
}

float4 smoothed(float2 at, float2 sides) {
  float2 from = floor(at - 0.5), part = at - 0.5 - from;
  float4 sum = float4(0, 0, 0, 0);
  for (int y = 0; y < 2; ++y)
    for (int x = 0; x < 2; ++x) {
      float2 texel = clamp(from + float2(x, y), 0.0, sides - 1.0);
      float2 by = lerp(1.0 - part, part, float2(x, y));
      added(sum, Picture.Load(int3(int2(texel), 0)), by.x * by.y);
    }
  return meant(sum, 1.0);
}

float4 drawn(float2 place) {
  if (any(place < 0.0) || any(place >= size * scale)) return float4(0, 0, 0, 0);
  float span = float(1u << uint(level));
  float2 sides = ceil(size / span);
  float texel = scale * span;
  if (level > 0.0 && texel > 1.0 + LEAST) return smoothed(place / texel, sides);
  return boxed(max((place - 0.5) / texel, 0.0),
               min((place + 0.5) / texel, sides));
}

float3 ground(float2 place) {
  float2 cell = floor(place / square);
  float odd = cell.x + cell.y - 2.0 * floor((cell.x + cell.y) * 0.5);
  return odd > 0.5 ? dark.rgb : light.rgb;
}

bool ruled(float2 place, float2 cell, float2 first) {
  bool2 other = floor((place - first) / cell) !=
                floor((place - 1.0 - first) / cell);
  return any(and(other, place >= 1.0));
}

float strength(float2 place) {
  if (any(place < 0.0) || any(place >= size * scale)) return 0.0;
  if (flagged(CELLED) && ruled(place, grid.xy, grid.zw)) return strengths.y;
  if (flagged(PIXELLED) && ruled(place, float2(scale, scale), float2(0, 0)))
    return strengths.x;
  return 0.0;
}

float3 lined(float3 colour, float2 place) {
  float ink = dot(colour, LIGHTNESS) < 0.5 ? 1.0 : 0.0;
  return lerp(colour, float3(ink, ink, ink), strength(place));
}

float4 main(float4 position : SV_Position) : SV_Target0 {
  float2 seen = position.xy - corner;
  float2 place = float2(lie.x * seen.x - lie.y * seen.y,
                        lie.y * seen.x + lie.x * seen.y) + lie.zw;
  float4 colour = drawn(place);
  float2 within = place + corner - checker.xy;
  bool beneath = flagged(CHECKERED) && all(within >= 0.0) &&
                 all(within < checker.zw);
  if (!beneath) return colour;
  return float4(lined(lerp(ground(place), colour.rgb, colour.a), place), 1.0);
}
