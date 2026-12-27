@group(2u) @binding(0u) var Picture : texture_2d<f32>;

struct S {
  corner : vec2<f32>,
  scale : f32,
  square : f32,
  checker : vec4<f32>,
  size : vec2<f32>,
  level : f32,
  flags : f32,
  grid : vec4<f32>,
  strengths : vec2<f32>,
  spare : vec2<f32>,
  light : vec4<f32>,
  dark : vec4<f32>,
  lie : vec4<f32>,
}

@group(3u) @binding(0u) var<uniform> Canvas : S;

var<private> v : vec4<f32>;

fn main_inner(v_1 : vec4<f32>) {
  var v_2 : vec4<f32>;
  switch(0u) {
    default: {
      let v_3 = Canvas.corner;
      let v_4 = (v_1.xy - v_3);
      let v_5 = Canvas.lie.x;
      let v_6 = v_4.x;
      let v_7 = Canvas.lie.y;
      let v_8 = v_4.y;
      let v_9 = (vec2<f32>(((v_5 * v_6) - (v_7 * v_8)), ((v_7 * v_6) + (v_5 * v_8))) + Canvas.lie.zw);
      var v_10 : vec4<f32>;
      var v_11 : bool;
      switch(0u) {
        default: {
          let v_12 = !(any((v_9 < vec2<f32>())));
          var v_13 : bool;
          if (v_12) {
            v_13 = any((v_9 >= (Canvas.size * Canvas.scale)));
          } else {
            v_13 = true;
          }
          if (v_13) {
            v_10 = vec4<f32>();
            v_11 = v_12;
            break;
          }
          let v_14 = Canvas.level;
          let v_15 = f32((1u << (u32(v_14) & 31u)));
          let v_16 = ceil((Canvas.size / vec2<f32>(v_15, v_15)));
          let v_17 = (Canvas.scale * v_15);
          var v_18 : bool;
          if ((v_14 > 0.0f)) {
            v_18 = (v_17 > 1.00100004673004150391f);
          } else {
            v_18 = false;
          }
          if (v_18) {
            let v_19 = ((v_9 / vec2<f32>(v_17, v_17)) - vec2<f32>(0.5f));
            let v_20 = floor(v_19);
            let v_21 = (v_19 - v_20);
            var v_22 : vec4<f32>;
            {
              var v_23 : vec4<f32>;
              v_23 = vec4<f32>();
              var v_24 : i32;
              v_24 = 0i;
              loop {
                var v_25 : vec4<f32>;
                let v_26 = v_24;
                let v_27 = v_23;
                if ((v_26 < 2i)) {
                  var v_28 : vec4<f32>;
                  {
                    var v_29 : vec4<f32>;
                    v_29 = v_27;
                    var v_30 : i32;
                    v_30 = 0i;
                    loop {
                      let v_31 = v_30;
                      let v_32 = v_29;
                      if ((v_31 < 2i)) {
                        continue;
                      } else {
                        v_28 = v_32;
                        break;
                      }

                      continuing {
                        let v_33 = vec2<f32>(f32(v_31), f32(v_26));
                        let v_34 = clamp((v_20 + v_33), vec2<f32>(), (v_16 - vec2<f32>(1.0f)));
                        let v_35 = mix((vec2<f32>(1.0f) - v_21), v_21, v_33);
                        let v_36 = vec2<i32>(v_34);
                        let v_37 = textureLoad(Picture, vec3<i32>(v_36.x, v_36.y, 0i).xy, 0i);
                        let v_38 = v_37.w;
                        let v_39 = (v_37.xyz * v_38);
                        v_29 = (v_32 + (vec4<f32>(v_39.x, v_39.y, v_39.z, v_38) * (v_35.x * v_35.y)));
                        v_30 = (v_31 + 1i);
                      }
                    }
                  }
                  v_25 = v_28;
                  continue;
                } else {
                  v_22 = v_27;
                  break;
                }

                continuing {
                  v_23 = v_25;
                  v_24 = (v_26 + 1i);
                }
              }
            }
            let v_40 = v_22;
            let v_41 = v_40.w;
            let v_42 = max(v_41, 0.00000099999999747524f);
            let v_43 = (v_40.xyz / vec3<f32>(v_42, v_42, v_42));
            v_10 = vec4<f32>(v_43.x, v_43.y, v_43.z, v_41);
            v_11 = v_12;
            break;
          }
          let v_44 = vec2<f32>(v_17, v_17);
          let v_45 = max(((v_9 - vec2<f32>(0.5f)) / v_44), vec2<f32>());
          let v_46 = min(((v_9 + vec2<f32>(0.5f)) / v_44), v_16);
          let v_47 = vec2<i32>(floor((v_45 + vec2<f32>(0.00100000004749745131f))));
          let v_48 = min(vec2<i32>(ceil((v_46 - vec2<f32>(0.00100000004749745131f)))), (v_47 + vec2<i32>(6i)));
          var v_49 : f32;
          var v_50 : vec4<f32>;
          {
            var v_51 : vec4<f32>;
            v_51 = vec4<f32>();
            var v_52 : f32;
            v_52 = 0.0f;
            var v_53 : i32;
            v_53 = v_47.y;
            loop {
              var v_54 : vec4<f32>;
              var v_55 : f32;
              let v_56 = v_53;
              let v_57 = v_52;
              let v_58 = v_51;
              if ((v_56 < v_48.y)) {
                var v_59 : vec4<f32>;
                var v_60 : f32;
                {
                  var v_61 : f32;
                  v_61 = v_57;
                  var v_62 : vec4<f32>;
                  v_62 = v_58;
                  var v_63 : i32;
                  v_63 = v_47.x;
                  loop {
                    let v_64 = v_63;
                    let v_65 = v_62;
                    let v_66 = v_61;
                    if ((v_64 < v_48.x)) {
                      continue;
                    } else {
                      v_59 = v_65;
                      v_60 = v_66;
                      break;
                    }

                    continuing {
                      let v_67 = vec2<f32>(f32(v_64), f32(v_56));
                      let v_68 = (min((v_67 + vec2<f32>(1.0f)), v_46) - max(v_67, v_45));
                      let v_69 = (max(v_68.x, 0.00100000004749745131f) * max(v_68.y, 0.00100000004749745131f));
                      let v_70 = textureLoad(Picture, vec3<i32>(v_64, v_56, 0i).xy, 0i);
                      let v_71 = v_70.w;
                      let v_72 = (v_70.xyz * v_71);
                      v_61 = (v_66 + v_69);
                      v_62 = (v_65 + (vec4<f32>(v_72.x, v_72.y, v_72.z, v_71) * v_69));
                      v_63 = (v_64 + 1i);
                    }
                  }
                }
                let v_73 = v_60;
                v_54 = v_59;
                v_55 = v_73;
                continue;
              } else {
                v_49 = v_57;
                v_50 = v_58;
                break;
              }

              continuing {
                let v_74 = v_55;
                v_51 = v_54;
                v_52 = v_74;
                v_53 = (v_56 + 1i);
              }
            }
          }
          let v_75 = v_50;
          let v_76 = v_49;
          var v_77 : vec4<f32>;
          if ((v_76 <= 0.0f)) {
            v_77 = v_75;
          } else {
            let v_78 = v_75.w;
            let v_79 = max(v_78, 0.00000099999999747524f);
            let v_80 = (v_75.xyz / vec3<f32>(v_79, v_79, v_79));
            v_77 = vec4<f32>(v_80.x, v_80.y, v_80.z, (v_78 / v_76));
          }
          v_10 = v_77;
          v_11 = v_12;
        }
      }
      let v_81 = v_11;
      let v_82 = v_10;
      let v_83 = Canvas.checker;
      let v_84 = ((v_9 + v_3) - v_83.xy);
      let v_85 = u32(Canvas.flags);
      var v_86 : bool;
      if (((v_85 & 1u) != 0u)) {
        v_86 = all((v_84 >= vec2<f32>()));
      } else {
        v_86 = false;
      }
      var v_87 : bool;
      if (v_86) {
        v_87 = all((v_84 < v_83.zw));
      } else {
        v_87 = false;
      }
      if (!(v_87)) {
        v_2 = v_82;
        break;
      }
      let v_88 = Canvas.square;
      let v_89 = floor((v_9 / vec2<f32>(v_88, v_88)));
      let v_90 = (v_89.x + v_89.y);
      var v_91 : vec3<f32>;
      if (((v_90 - (2.0f * floor((v_90 * 0.5f)))) > 0.5f)) {
        v_91 = Canvas.dark.xyz;
      } else {
        v_91 = Canvas.light.xyz;
      }
      let v_92 = v_82.w;
      let v_93 = mix(v_91, v_82.xyz, vec3<f32>(v_92, v_92, v_92));
      let v_94 = select(0.0f, 1.0f, (dot(v_93, vec3<f32>(0.21259999275207519531f, 0.71520000696182250977f, 0.07220000028610229492f)) < 0.5f));
      var v_95 : f32;
      switch(0u) {
        default: {
          var v_96 : bool;
          if (v_81) {
            v_96 = any((v_9 >= (Canvas.size * Canvas.scale)));
          } else {
            v_96 = true;
          }
          if (v_96) {
            v_95 = 0.0f;
            break;
          }
          var v_97 : bool;
          if (((v_85 & 4u) != 0u)) {
            let v_98 = Canvas.grid;
            let v_99 = v_98.xy;
            let v_100 = v_98.zw;
            v_97 = any(((floor(((v_9 - v_100) / v_99)) != floor((((v_9 - vec2<f32>(1.0f)) - v_100) / v_99))) & (v_9 >= vec2<f32>(1.0f))));
          } else {
            v_97 = false;
          }
          if (v_97) {
            v_95 = Canvas.strengths.y;
            break;
          }
          var v_101 : bool;
          if (((v_85 & 2u) != 0u)) {
            let v_102 = Canvas.scale;
            let v_103 = vec2<f32>(v_102, v_102);
            v_101 = any(((floor((v_9 / v_103)) != floor(((v_9 - vec2<f32>(1.0f)) / v_103))) & (v_9 >= vec2<f32>(1.0f))));
          } else {
            v_101 = false;
          }
          if (v_101) {
            v_95 = Canvas.strengths.x;
            break;
          }
          v_95 = 0.0f;
        }
      }
      let v_104 = v_95;
      let v_105 = mix(v_93, vec3<f32>(v_94, v_94, v_94), vec3<f32>(v_104, v_104, v_104));
      v_2 = vec4<f32>(v_105.x, v_105.y, v_105.z, 1.0f);
    }
  }
  v = v_2;
}

@fragment
fn main(@builtin(position) v_106 : vec4<f32>) -> @location(0u) vec4<f32> {
  main_inner(v_106);
  return v;
}
