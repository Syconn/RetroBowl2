//uniform sampler2D texture;
//uniform vec2 resolution;
//uniform float time;
//uniform float intensity;
//
//void main() {
//    vec2 uv = gl_TexCoord[0].xy;
//    float shift = intensity * dFdx(uv.x);
//
//    vec3 color;
//    color.r = texture2D(texture, uv + vec2(shift, 0.0)).r;
//    color.g = texture2D(texture, uv).g;
//    color.b = texture2D(texture, uv - vec2(shift, 0.0)).b;
//
//    // Horizontal scanlines
//    float scanline = 0.94 + 0.06 * sin(uv.y * resolution.y * 3.14159);
//    color *= scanline;
//
//    // Darken screen corners
//    vec2 centered = uv - vec2(0.5);
//    float vignette = 1.0 - dot(centered, centered) * 0.65;
//    color *= vignette;
//
//    // Slight retro brightness flicker
//    float flicker = 0.97 + 0.03 * sin(time * 8.0);
//    color *= mix(1.0, flicker, intensity);
//    gl_FragColor = vec4(color, 1.0);
//}


uniform sampler2D texture;
uniform vec2 resolution;
uniform float time;
uniform float intensity;

void main()
{
    vec2 uv = gl_TexCoord[0].xy;

    // Subtle RGB separation
    float shift = 0.0015 * intensity;

    vec3 color;
    color.r = texture2D(texture, uv + vec2(shift, 0.0)).r;
    color.g = texture2D(texture, uv).g;
    color.b = texture2D(texture, uv - vec2(shift, 0.0)).b;

    // Horizontal scanlines
    float scanline = 0.94 + 0.06 *
    sin(uv.y * resolution.y * 3.14159);

    color *= scanline;

    // Darken screen corners
    vec2 centered = uv - vec2(0.5);
    float vignette = 1.0 -
    dot(centered, centered) * 0.65;

    color *= vignette;

    // Slight retro brightness flicker
    color *= 1.0 + 0.015 * sin(time * 8.0) * intensity;

    gl_FragColor = vec4(color, 1.0);
}
