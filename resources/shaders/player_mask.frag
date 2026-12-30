
uniform sampler2D texture;

uniform vec4 helmet;
uniform vec4 helmet_detail;
uniform vec4 skin;
uniform vec4 facemask;
uniform vec4 jersey;
uniform vec4 sleeve_stripe;
uniform vec4 pants;
uniform vec4 pants_stripe;
uniform vec4 pants_shade;
uniform vec4 sock_upper;
uniform vec4 sock_lower;
uniform vec4 cleats;

bool matches(vec3 pixel, vec3 key) {
    return distance(pixel, key) < 0.01;
}

void main() {
    vec2 uv = gl_TexCoord[0].xy;

    vec4 sprite = texture2D(texture, uv);
    vec3 color = sprite.rgb;

    if (matches(sprite.rgb, vec3(1.0, 0.0, 0.0)))
    color = helmet.rgb;
    else if (matches(sprite.rgb, vec3(128.0 / 255.0, 0.0, 0.0)))
    color = helmet_detail.rgb;
    else if (matches(sprite.rgb, vec3(0.0, 0.0, 1.0)))
    color = skin.rgb;
    else if (matches(sprite.rgb, vec3(158.0 / 255.0)))
    color = facemask.rgb;
    else if (matches(sprite.rgb, vec3(128.0 / 255.0, 128.0 / 255.0, 1.0)))
    color = jersey.rgb;
    else if (matches(sprite.rgb, vec3(128.0 / 255.0)))
    color = sleeve_stripe.rgb;
    else if (matches(sprite.rgb, vec3(1.0, 0.0, 1.0)))
    color = pants.rgb;
    else if (matches(sprite.rgb, vec3(0.0, 0.0, 128.0 / 255.0)))
    color = pants_stripe.rgb;
    else if (matches(sprite.rgb, vec3(128.0 / 255.0, 0.0, 128.0 / 255.0)))
    color = pants_shade.rgb;
    else if (matches(sprite.rgb, vec3(0.0, 128.0 / 255.0, 0.0)))
    color = sock_upper.rgb;
    else if (matches(sprite.rgb, vec3(0.0, 1.0, 0.0)))
    color = sock_lower.rgb;
    else if (matches(sprite.rgb, vec3(1.0, 1.0, 0.0)))
    color = cleats.rgb;

    gl_FragColor = vec4(color, sprite.a);
}