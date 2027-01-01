uniform sampler2D texture;

uniform float splitX;

// Left uniform
uniform vec4 left_helmet;
uniform vec4 left_helmet_detail;
uniform vec4 left_skin;
uniform vec4 left_facemask;
uniform vec4 left_jersey;
uniform vec4 left_sleeve_stripe;
uniform vec4 left_pants;
uniform vec4 left_pants_stripe;
uniform vec4 left_pants_shade;
uniform vec4 left_sock_upper;
uniform vec4 left_sock_lower;
uniform vec4 left_cleats;

// Right uniform
uniform vec4 right_helmet;
uniform vec4 right_helmet_detail;
uniform vec4 right_skin;
uniform vec4 right_facemask;
uniform vec4 right_jersey;
uniform vec4 right_sleeve_stripe;
uniform vec4 right_pants;
uniform vec4 right_pants_stripe;
uniform vec4 right_pants_shade;
uniform vec4 right_sock_upper;
uniform vec4 right_sock_lower;
uniform vec4 right_cleats;

bool matches(vec3 pixel, vec3 key) {
    return distance(pixel, key) < 0.01;
}

void main() {
    vec2 uv = gl_TexCoord[0].xy;

    vec4 sprite = texture2D(texture, uv);

    // Select uniform based on horizontal texture position
    bool isLeft = uv.x < splitX;

    vec3 color = sprite.rgb;

    if (matches(sprite.rgb, vec3(1.0, 0.0, 0.0)))
    color = isLeft ? left_helmet.rgb : right_helmet.rgb;

    else if (matches(sprite.rgb, vec3(128.0 / 255.0, 0.0, 0.0)))
    color = isLeft ? left_helmet_detail.rgb : right_helmet_detail.rgb;

    else if (matches(sprite.rgb, vec3(0.0, 0.0, 1.0)))
    color = isLeft ? left_skin.rgb : right_skin.rgb;

    else if (matches(sprite.rgb, vec3(158.0 / 255.0)))
    color = isLeft ? left_facemask.rgb : right_facemask.rgb;

    else if (matches(sprite.rgb, vec3(128.0 / 255.0, 128.0 / 255.0, 1.0)))
    color = isLeft ? left_jersey.rgb : right_jersey.rgb;

    else if (matches(sprite.rgb, vec3(128.0 / 255.0)))
    color = isLeft ? left_sleeve_stripe.rgb : right_sleeve_stripe.rgb;

    else if (matches(sprite.rgb, vec3(1.0, 0.0, 1.0)))
    color = isLeft ? left_pants.rgb : right_pants.rgb;

    else if (matches(sprite.rgb, vec3(0.0, 0.0, 128.0 / 255.0)))
    color = isLeft ? left_pants_stripe.rgb : right_pants_stripe.rgb;

    else if (matches(sprite.rgb, vec3(128.0 / 255.0, 0.0, 128.0 / 255.0)))
    color = isLeft ? left_pants_shade.rgb : right_pants_shade.rgb;

    else if (matches(sprite.rgb, vec3(0.0, 128.0 / 255.0, 0.0)))
    color = isLeft ? left_sock_upper.rgb : right_sock_upper.rgb;

    else if (matches(sprite.rgb, vec3(0.0, 1.0, 0.0)))
    color = isLeft ? left_sock_lower.rgb : right_sock_lower.rgb;

    else if (matches(sprite.rgb, vec3(1.0, 1.0, 0.0)))
    color = isLeft ? left_cleats.rgb : right_cleats.rgb;

    gl_FragColor = vec4(color, sprite.a);
}
