@group(2u) @binding(0u) var Chosen : texture_2d<f32>;

struct S {
  corner : vec2<f32>,
  scale : f32,
  phase : f32,
  by : vec2<f32>,
  size : vec2<f32>,
  dark : vec4<f32>,
  light : vec4<f32>,
}

@group(3u) @binding(0u) var<uniform> Ants : S;

var<private> v : vec4<f32>;

fn main_inner(v_1 : vec4<f32>) {
  var v_2 : vec4<f32>;
  switch(0u) {
    default: {
      let v_3 = floor((v_1.xy - Ants.corner));
      var v_4 : bool;
      var v_5 : vec2<f32>;
      switch(0u) {
        default: {
          let v_6 = Ants.scale;
          let v_7 = vec2<f32>(v_6, v_6);
          let v_8 = vec2<i32>(floor(((v_3 / v_7) + vec2<f32>(0.00999999977648258209f))));
          let v_9 = clamp((vec2<i32>(floor((((v_3 + vec2<f32>(1.0f)) / v_7) + vec2<f32>(0.00999999977648258209f)))) - v_8), vec2<i32>(1i), vec2<i32>(32i));
          var v_10 : bool;
          var v_11 : bool;
          {
            var v_12 : i32;
            v_12 = 0i;
            loop {
              let v_13 = v_12;
              if ((v_13 < v_9.y)) {
                let v_14 = ((v_8 - vec2<i32>(Ants.by)) + vec2<i32>(0i, v_13));
                let v_15 = v_9.x;
                let v_16 = v_14.x;
                let v_17 = (v_16 >> bitcast<u32>(5i));
                let v_18 = (v_16 & 31i);
                let v_19 = v_14.y;
                var v_20 : u32;
                switch(0u) {
                  default: {
                    var v_21 : bool;
                    if (!(any((vec2<i32>(v_17, v_19) < vec2<i32>())))) {
                      v_21 = ((v_17 * 32i) >= i32(Ants.size.x));
                    } else {
                      v_21 = true;
                    }
                    var v_22 : bool;
                    if (!(v_21)) {
                      v_22 = (v_19 >= i32(Ants.size.y));
                    } else {
                      v_22 = true;
                    }
                    if (v_22) {
                      v_20 = 0u;
                      break;
                    }
                    let v_23 = vec4<u32>(round((textureLoad(Chosen, vec3<i32>(v_17, v_19, 0i).xy, 0i) * 255.0f)));
                    v_20 = (((v_23.x | (v_23.y << 8u)) | (v_23.z << 16u)) | (v_23.w << 24u));
                  }
                }
                let v_24 = (v_20 >> (bitcast<u32>(v_18) & 31u));
                var v_25 : u32;
                if (((v_18 + v_15) > 32i)) {
                  let v_26 = (v_17 + 1i);
                  var v_27 : u32;
                  switch(0u) {
                    default: {
                      var v_28 : bool;
                      if (!(any((vec2<i32>(v_26, v_19) < vec2<i32>())))) {
                        v_28 = ((v_26 * 32i) >= i32(Ants.size.x));
                      } else {
                        v_28 = true;
                      }
                      var v_29 : bool;
                      if (!(v_28)) {
                        v_29 = (v_19 >= i32(Ants.size.y));
                      } else {
                        v_29 = true;
                      }
                      if (v_29) {
                        v_27 = 0u;
                        break;
                      }
                      let v_30 = vec4<u32>(round((textureLoad(Chosen, vec3<i32>(v_26, v_19, 0i).xy, 0i) * 255.0f)));
                      v_27 = (((v_30.x | (v_30.y << 8u)) | (v_30.z << 16u)) | (v_30.w << 24u));
                    }
                  }
                  v_25 = (v_24 | (v_27 << (bitcast<u32>((32i - v_18)) & 31u)));
                } else {
                  v_25 = v_24;
                }
                let v_31 = v_25;
                var v_32 : u32;
                if ((v_15 < 32i)) {
                  v_32 = ((1u << (bitcast<u32>(v_15) & 31u)) - 1u);
                } else {
                  v_32 = 4294967295u;
                }
                if (((v_31 & v_32) != 0u)) {
                  v_10 = true;
                  v_11 = true;
                  break;
                }
                continue;
              } else {
                v_10 = false;
                v_11 = false;
                break;
              }

              continuing {
                v_12 = (v_13 + 1i);
              }
            }
          }
          let v_33 = v_11;
          let v_34 = v_10;
          if (v_33) {
            v_4 = v_34;
            v_5 = v_7;
            break;
          }
          v_4 = false;
          v_5 = v_7;
        }
      }
      let v_35 = v_5;
      let v_36 = v_4;
      var v_37 : bool;
      switch(0u) {
        default: {
          let v_38 = vec2<i32>(floor((((v_3 - vec2<f32>(1.0f, 0.0f)) / v_35) + vec2<f32>(0.00999999977648258209f))));
          let v_39 = clamp((vec2<i32>(floor((((v_3 + vec2<f32>(0.0f, 1.0f)) / v_35) + vec2<f32>(0.00999999977648258209f)))) - v_38), vec2<i32>(1i), vec2<i32>(32i));
          var v_40 : bool;
          var v_41 : bool;
          {
            var v_42 : i32;
            v_42 = 0i;
            loop {
              let v_43 = v_42;
              if ((v_43 < v_39.y)) {
                let v_44 = ((v_38 - vec2<i32>(Ants.by)) + vec2<i32>(0i, v_43));
                let v_45 = v_39.x;
                let v_46 = v_44.x;
                let v_47 = (v_46 >> bitcast<u32>(5i));
                let v_48 = (v_46 & 31i);
                let v_49 = v_44.y;
                var v_50 : u32;
                switch(0u) {
                  default: {
                    var v_51 : bool;
                    if (!(any((vec2<i32>(v_47, v_49) < vec2<i32>())))) {
                      v_51 = ((v_47 * 32i) >= i32(Ants.size.x));
                    } else {
                      v_51 = true;
                    }
                    var v_52 : bool;
                    if (!(v_51)) {
                      v_52 = (v_49 >= i32(Ants.size.y));
                    } else {
                      v_52 = true;
                    }
                    if (v_52) {
                      v_50 = 0u;
                      break;
                    }
                    let v_53 = vec4<u32>(round((textureLoad(Chosen, vec3<i32>(v_47, v_49, 0i).xy, 0i) * 255.0f)));
                    v_50 = (((v_53.x | (v_53.y << 8u)) | (v_53.z << 16u)) | (v_53.w << 24u));
                  }
                }
                let v_54 = (v_50 >> (bitcast<u32>(v_48) & 31u));
                var v_55 : u32;
                if (((v_48 + v_45) > 32i)) {
                  let v_56 = (v_47 + 1i);
                  var v_57 : u32;
                  switch(0u) {
                    default: {
                      var v_58 : bool;
                      if (!(any((vec2<i32>(v_56, v_49) < vec2<i32>())))) {
                        v_58 = ((v_56 * 32i) >= i32(Ants.size.x));
                      } else {
                        v_58 = true;
                      }
                      var v_59 : bool;
                      if (!(v_58)) {
                        v_59 = (v_49 >= i32(Ants.size.y));
                      } else {
                        v_59 = true;
                      }
                      if (v_59) {
                        v_57 = 0u;
                        break;
                      }
                      let v_60 = vec4<u32>(round((textureLoad(Chosen, vec3<i32>(v_56, v_49, 0i).xy, 0i) * 255.0f)));
                      v_57 = (((v_60.x | (v_60.y << 8u)) | (v_60.z << 16u)) | (v_60.w << 24u));
                    }
                  }
                  v_55 = (v_54 | (v_57 << (bitcast<u32>((32i - v_48)) & 31u)));
                } else {
                  v_55 = v_54;
                }
                let v_61 = v_55;
                var v_62 : u32;
                if ((v_45 < 32i)) {
                  v_62 = ((1u << (bitcast<u32>(v_45) & 31u)) - 1u);
                } else {
                  v_62 = 4294967295u;
                }
                if (((v_61 & v_62) != 0u)) {
                  v_40 = true;
                  v_41 = true;
                  break;
                }
                continue;
              } else {
                v_40 = false;
                v_41 = false;
                break;
              }

              continuing {
                v_42 = (v_43 + 1i);
              }
            }
          }
          let v_63 = v_41;
          let v_64 = v_40;
          if (v_63) {
            v_37 = v_64;
            break;
          }
          v_37 = false;
        }
      }
      let v_65 = v_37;
      var v_66 : bool;
      switch(0u) {
        default: {
          let v_67 = vec2<i32>(floor((((v_3 - vec2<f32>(0.0f, 1.0f)) / v_35) + vec2<f32>(0.00999999977648258209f))));
          let v_68 = clamp((vec2<i32>(floor((((v_3 + vec2<f32>(1.0f, 0.0f)) / v_35) + vec2<f32>(0.00999999977648258209f)))) - v_67), vec2<i32>(1i), vec2<i32>(32i));
          var v_69 : bool;
          var v_70 : bool;
          {
            var v_71 : i32;
            v_71 = 0i;
            loop {
              let v_72 = v_71;
              if ((v_72 < v_68.y)) {
                let v_73 = ((v_67 - vec2<i32>(Ants.by)) + vec2<i32>(0i, v_72));
                let v_74 = v_68.x;
                let v_75 = v_73.x;
                let v_76 = (v_75 >> bitcast<u32>(5i));
                let v_77 = (v_75 & 31i);
                let v_78 = v_73.y;
                var v_79 : u32;
                switch(0u) {
                  default: {
                    var v_80 : bool;
                    if (!(any((vec2<i32>(v_76, v_78) < vec2<i32>())))) {
                      v_80 = ((v_76 * 32i) >= i32(Ants.size.x));
                    } else {
                      v_80 = true;
                    }
                    var v_81 : bool;
                    if (!(v_80)) {
                      v_81 = (v_78 >= i32(Ants.size.y));
                    } else {
                      v_81 = true;
                    }
                    if (v_81) {
                      v_79 = 0u;
                      break;
                    }
                    let v_82 = vec4<u32>(round((textureLoad(Chosen, vec3<i32>(v_76, v_78, 0i).xy, 0i) * 255.0f)));
                    v_79 = (((v_82.x | (v_82.y << 8u)) | (v_82.z << 16u)) | (v_82.w << 24u));
                  }
                }
                let v_83 = (v_79 >> (bitcast<u32>(v_77) & 31u));
                var v_84 : u32;
                if (((v_77 + v_74) > 32i)) {
                  let v_85 = (v_76 + 1i);
                  var v_86 : u32;
                  switch(0u) {
                    default: {
                      var v_87 : bool;
                      if (!(any((vec2<i32>(v_85, v_78) < vec2<i32>())))) {
                        v_87 = ((v_85 * 32i) >= i32(Ants.size.x));
                      } else {
                        v_87 = true;
                      }
                      var v_88 : bool;
                      if (!(v_87)) {
                        v_88 = (v_78 >= i32(Ants.size.y));
                      } else {
                        v_88 = true;
                      }
                      if (v_88) {
                        v_86 = 0u;
                        break;
                      }
                      let v_89 = vec4<u32>(round((textureLoad(Chosen, vec3<i32>(v_85, v_78, 0i).xy, 0i) * 255.0f)));
                      v_86 = (((v_89.x | (v_89.y << 8u)) | (v_89.z << 16u)) | (v_89.w << 24u));
                    }
                  }
                  v_84 = (v_83 | (v_86 << (bitcast<u32>((32i - v_77)) & 31u)));
                } else {
                  v_84 = v_83;
                }
                let v_90 = v_84;
                var v_91 : u32;
                if ((v_74 < 32i)) {
                  v_91 = ((1u << (bitcast<u32>(v_74) & 31u)) - 1u);
                } else {
                  v_91 = 4294967295u;
                }
                if (((v_90 & v_91) != 0u)) {
                  v_69 = true;
                  v_70 = true;
                  break;
                }
                continue;
              } else {
                v_69 = false;
                v_70 = false;
                break;
              }

              continuing {
                v_71 = (v_72 + 1i);
              }
            }
          }
          let v_92 = v_70;
          let v_93 = v_69;
          if (v_92) {
            v_66 = v_93;
            break;
          }
          v_66 = false;
        }
      }
      let v_94 = v_66;
      var v_95 : bool;
      if ((v_36 == v_65)) {
        v_95 = (v_36 == v_94);
      } else {
        v_95 = false;
      }
      if (v_95) {
        v_2 = vec4<f32>();
        break;
      }
      let v_96 = ((floor(v_1.x) + floor(v_1.y)) + Ants.phase);
      var v_97 : vec4<f32>;
      if (((v_96 - (8.0f * floor((v_96 * 0.125f)))) < 4.0f)) {
        v_97 = Ants.dark;
      } else {
        v_97 = Ants.light;
      }
      v_2 = v_97;
    }
  }
  v = v_2;
}

@fragment
fn main(@builtin(position) v_98 : vec4<f32>) -> @location(0u) vec4<f32> {
  main_inner(v_98);
  return v;
}
