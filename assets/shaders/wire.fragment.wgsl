@group(2u) @binding(0u) var Blank : texture_2d<f32>;

struct S {
  ends : array<vec4<f32>, 64u>,
  looks : array<vec4<f32>, 64u>,
  inks : array<vec4<f32>, 4u>,
  dim : vec4<f32>,
  quad : array<vec4<f32>, 2u>,
  count : f32,
  veiled : f32,
  texel : f32,
  spare : f32,
}

@group(3u) @binding(0u) var<uniform> Wire : S;

var<private> v : vec4<f32>;

fn main_inner(v_1 : vec4<f32>) {
  var v_2 : vec4<f32>;
  switch(0u) {
    default: {
      let v_3 = v_1.xy;
      if ((Wire.veiled > 0.0f)) {
        let v_4 = Wire.dim;
        let v_5 = Wire.dim.w;
        let v_6 = Wire.quad[1i];
        let v_7 = Wire.quad[0i];
        let v_8 = (v_6.xy - v_7.xy);
        let v_9 = (v_6.zw - v_7.zw);
        let v_10 = select(1.0f, -1.0f, (((v_8.x * v_9.y) - (v_8.y * v_9.x)) < 0.0f));
        var v_11 : f32;
        {
          var v_12 : f32;
          v_12 = 1.0f;
          var v_13 : i32;
          v_13 = 0i;
          loop {
            var v_14 : f32;
            var v_15 : i32;
            let v_16 = v_13;
            let v_17 = v_12;
            if ((v_16 < 4i)) {
              let v_18 = Wire.quad[(v_16 / 2i)];
              var v_19 : vec2<f32>;
              if (((v_16 % 2i) == 0i)) {
                v_19 = v_18.xy;
              } else {
                v_19 = v_18.zw;
              }
              let v_20 = v_19;
              let v_21 = (v_16 + 1i);
              let v_22 = (v_21 % 4i);
              let v_23 = Wire.quad[(v_22 / 2i)];
              var v_24 : vec2<f32>;
              if (((v_22 % 2i) == 0i)) {
                v_24 = v_23.xy;
              } else {
                v_24 = v_23.zw;
              }
              let v_25 = (v_24 - v_20);
              let v_26 = (v_3 - v_20);
              v_14 = min(v_17, clamp((((((v_25.x * v_26.y) - (v_25.y * v_26.x)) / max(length(v_25), 0.00009999999747378752f)) * v_10) + 0.5f), 0.0f, 1.0f));
              v_15 = v_21;
              continue;
            } else {
              v_11 = v_17;
              break;
            }

            continuing {
              let v_27 = v_15;
              v_12 = v_14;
              v_13 = v_27;
            }
          }
        }
        v_2 = vec4<f32>(v_4.x, v_4.y, v_4.z, (v_5 * (1.0f - v_11)));
        break;
      }
      var v_28 : vec4<f32>;
      {
        var v_29 : vec4<f32>;
        v_29 = vec4<f32>();
        var v_30 : i32;
        v_30 = 0i;
        loop {
          var v_31 : vec4<f32>;
          let v_32 = v_30;
          let v_33 = v_29;
          if ((v_32 < i32(Wire.count))) {
            let v_34 = Wire.inks[i32(Wire.looks[v_32].y)];
            let v_35 = Wire.ends[v_32];
            let v_36 = Wire.looks[v_32].x;
            let v_37 = v_35.zw;
            let v_38 = v_35.xy;
            let v_39 = (v_37 - v_38);
            let v_40 = length(v_39);
            let v_41 = (v_40 > 0.00100000004749745131f);
            var v_42 : vec2<f32>;
            if (v_41) {
              v_42 = (v_39 / vec2<f32>(v_40, v_40));
            } else {
              v_42 = vec2<f32>(1.0f, 0.0f);
            }
            let v_43 = v_42;
            var v_44 : f32;
            if (v_41) {
              v_44 = (v_40 * 0.5f);
            } else {
              v_44 = v_36;
            }
            let v_45 = v_44;
            let v_46 = (v_3 - ((v_38 + v_37) * 0.5f));
            let v_47 = (v_34.w * (clamp(((v_36 - abs(((v_46.x * v_43.y) - (v_46.y * v_43.x)))) + 0.5f), 0.0f, 1.0f) * clamp(((v_45 - abs(dot(v_46, v_43))) + 0.5f), 0.0f, 1.0f)));
            let v_48 = (v_34.xyz * v_47);
            v_31 = (vec4<f32>(v_48.x, v_48.y, v_48.z, v_47) + (v_33 * (1.0f - v_47)));
            continue;
          } else {
            v_28 = v_33;
            break;
          }

          continuing {
            v_29 = v_31;
            v_30 = (v_32 + 1i);
          }
        }
      }
      let v_49 = v_28;
      var v_50 : vec4<f32>;
      if ((Wire.texel > 0.0f)) {
        v_50 = (v_49 * textureLoad(Blank, vec2<i32>(), 0i));
      } else {
        v_50 = v_49;
      }
      let v_51 = v_50;
      let v_52 = v_51.w;
      let v_53 = max(v_52, 0.00000099999999747524f);
      let v_54 = (v_51.xyz / vec3<f32>(v_53, v_53, v_53));
      v_2 = vec4<f32>(v_54.x, v_54.y, v_54.z, v_52);
    }
  }
  v = v_2;
}

@fragment
fn main(@builtin(position) v_55 : vec4<f32>) -> @location(0u) vec4<f32> {
  main_inner(v_55);
  return v;
}
