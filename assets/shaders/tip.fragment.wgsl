@group(2u) @binding(0u) var Blank : texture_2d<f32>;

struct S {
  at : vec2<f32>,
  halves : vec2<f32>,
  along : vec2<f32>,
  flat : f32,
  rim : f32,
  square : f32,
  cross : f32,
  hard : f32,
  texel : f32,
  film : vec4<f32>,
  light : vec4<f32>,
  dark : vec4<f32>,
}

@group(3u) @binding(0u) var<uniform> Tip : S;

var<private> v : vec4<f32>;

fn main_inner(v_1 : vec4<f32>) {
  let v_2 = v_1.xy;
  let v_3 = Tip.at;
  let v_4 = (v_2 - v_3);
  var v_5 : vec2<f32>;
  var v_6 : bool;
  switch(0u) {
    default: {
      let v_7 = (Tip.square > 0.0f);
      if (v_7) {
        let v_8 = (abs(v_4) - Tip.halves);
        v_5 = vec2<f32>(max(v_8.x, v_8.y), 1.0f);
        v_6 = v_7;
        break;
      }
      let v_9 = v_4.x;
      let v_10 = Tip.along.x;
      let v_11 = v_4.y;
      let v_12 = Tip.along.y;
      let v_13 = ((v_9 * v_10) - (v_11 * v_12));
      let v_14 = Tip.flat;
      let v_15 = (((v_9 * v_12) + (v_11 * v_10)) * v_14);
      let v_16 = (length(vec2<f32>(v_13, v_15)) + 0.00000099999999747524f);
      let v_17 = (length(vec2<f32>(v_13, (v_15 * v_14))) / v_16);
      v_5 = vec2<f32>((v_16 - Tip.halves.x), max(v_17, 0.00100000004749745131f));
      v_6 = v_7;
    }
  }
  let v_18 = v_6;
  let v_19 = v_5;
  let v_20 = v_19.x;
  let v_21 = v_19.y;
  let v_22 = (v_20 / v_21);
  let v_23 = Tip.film;
  var v_24 : f32;
  switch(0u) {
    default: {
      if ((Tip.hard > 0.0f)) {
        v_24 = clamp((0.5f - v_22), 0.0f, 1.0f);
        break;
      }
      let v_25 = (Tip.rim / v_21);
      let v_26 = min(v_25, 1.0f);
      let v_27 = clamp((((1.0f + v_26) * 0.5f) + (v_20 / (v_21 * max(v_25, 1.0f)))), 0.0f, 1.0f);
      v_24 = ((1.0f - v_27) - ((((v_27 * v_27) * (3.0f - (2.0f * v_27))) - v_27) * v_26));
    }
  }
  let v_28 = (v_23.w * v_24);
  let v_29 = (v_23.xyz * v_28);
  let v_30 = vec4<f32>(v_29.x, v_29.y, v_29.z, v_28);
  let v_31 = Tip.cross;
  var v_32 : bool;
  if (!((v_31 < 1.0f))) {
    v_32 = (Tip.halves.x > 1.5f);
  } else {
    v_32 = true;
  }
  var v_33 : vec4<f32>;
  if (v_32) {
    let v_34 = Tip.dark;
    let v_35 = (v_34.w * clamp((1.0f - abs((v_22 - 0.5f))), 0.0f, 1.0f));
    let v_36 = (v_34.xyz * v_35);
    let v_37 = Tip.light;
    let v_38 = (v_37.w * clamp((1.0f - abs((v_22 + 0.5f))), 0.0f, 1.0f));
    let v_39 = (v_37.xyz * v_38);
    v_33 = (vec4<f32>(v_39.x, v_39.y, v_39.z, v_38) + ((vec4<f32>(v_36.x, v_36.y, v_36.z, v_35) + (v_30 * (1.0f - v_35))) * (1.0f - v_38)));
  } else {
    v_33 = v_30;
  }
  let v_40 = v_33;
  var v_41 : vec4<f32>;
  if ((v_31 > 0.0f)) {
    var v_42 : vec2<f32>;
    if (v_18) {
      v_42 = v_4;
    } else {
      v_42 = ((v_2 - floor(v_3)) - vec2<f32>(0.5f));
    }
    let v_43 = v_42;
    let v_44 = abs(v_43);
    let v_45 = (Tip.halves + vec2<f32>(3.0f));
    let v_46 = v_44.x;
    let v_47 = v_45.x;
    var v_48 : bool;
    if ((v_46 > v_47)) {
      v_48 = (v_46 < (v_47 + 5.0f));
    } else {
      v_48 = false;
    }
    let v_49 = v_48;
    let v_50 = v_44.y;
    let v_51 = v_45.y;
    var v_52 : bool;
    if ((v_50 > v_51)) {
      v_52 = (v_50 < (v_51 + 5.0f));
    } else {
      v_52 = false;
    }
    let v_53 = v_52;
    var v_54 : vec2<f32>;
    if (v_49) {
      let v_55 = v_43.y;
      v_54 = vec2<f32>(clamp((1.0f - abs(v_55)), 0.0f, 1.0f), clamp((1.0f - abs((v_55 - 1.0f))), 0.0f, 1.0f));
    } else {
      v_54 = vec2<f32>();
    }
    let v_56 = v_54;
    var v_57 : vec2<f32>;
    if (v_53) {
      let v_58 = v_43.x;
      v_57 = max(v_56, vec2<f32>(clamp((1.0f - abs(v_58)), 0.0f, 1.0f), clamp((1.0f - abs((v_58 - 1.0f))), 0.0f, 1.0f)));
    } else {
      v_57 = v_56;
    }
    let v_59 = v_57;
    let v_60 = Tip.dark;
    let v_61 = (v_60.w * v_59.y);
    let v_62 = (v_60.xyz * v_61);
    let v_63 = Tip.light;
    let v_64 = (v_63.w * v_59.x);
    let v_65 = (v_63.xyz * v_64);
    v_41 = (vec4<f32>(v_65.x, v_65.y, v_65.z, v_64) + ((vec4<f32>(v_62.x, v_62.y, v_62.z, v_61) + (v_40 * (1.0f - v_61))) * (1.0f - v_64)));
  } else {
    v_41 = v_40;
  }
  let v_66 = v_41;
  var v_67 : vec4<f32>;
  if ((Tip.texel > 0.0f)) {
    v_67 = (v_66 * textureLoad(Blank, vec2<i32>(), 0i));
  } else {
    v_67 = v_66;
  }
  let v_68 = v_67;
  let v_69 = v_68.w;
  let v_70 = max(v_69, 0.00000099999999747524f);
  let v_71 = (v_68.xyz / vec3<f32>(v_70, v_70, v_70));
  v = vec4<f32>(v_71.x, v_71.y, v_71.z, v_69);
}

@fragment
fn main(@builtin(position) v_72 : vec4<f32>) -> @location(0u) vec4<f32> {
  main_inner(v_72);
  return v;
}
