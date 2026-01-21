#version 330

// Input
layout(location = 0) in vec3 v_position;
layout(location = 1) in vec3 v_normal;
layout(location = 2) in vec2 v_texture;
layout(location = 3) in vec3 v_color;


// Uniform properties
uniform mat4 Model;
uniform mat4 View;
uniform mat4 Projection;
uniform vec3 DronePosition;
uniform int ColorVariation;

// Output
out vec3 frag_color;
out vec3 frag_normal;
out vec2 frag_texture;
out vec3 frag_position;

// 2D Random
float random (in vec2 st) {
    return fract(sin(dot(st.xy,
                         vec2(0.180,0.120)))
                 * 43757.545);
}

// 2D Noise based on Morgan McGuire @morgan3d
// https://www.shadertoy.com/view/4dS3Wd
float noiseFunc (in vec2 st) {
    vec2 i = floor(st);
    vec2 f = fract(st);

    // Four corners in 2D of a tile
    float a = random(i);
    float b = random(i + vec2(1.0, 0.0));
    float c = random(i + vec2(0.0, 1.0));
    float d = random(i + vec2(1.0, 1.0));

    // Smooth Interpolation

    // Cubic Hermine Curve.  Same as SmoothStep()
    vec2 u = f*f*(3.0-2.0*f);
    // u = smoothstep(0.,1.,f);

    // Mix 4 coorners percentages
    return mix(a, b, u.x) +
            (c - a)* u.y * (1.0 - u.x) +
            (d - b) * u.x * u.y;
}

void main()
{
	float noise = noiseFunc(v_position.xz * 0.23);
    float noiseColor = 0;
    if (noise <= 0.6) {
		noiseColor = 0.15 + 0.15 * noise / 0.6;
	} else {
        noiseColor = 0.3 + 0.3 * (noise - 0.6) / 0.4;
    }

    vec3 terrainColor = vec3(0.302, noiseColor, 0.031);
    // from + (to - from) * noice[0..1]
    vec3 newPos = vec3(v_position.x, 0 + 1 * noise, v_position.z);
    vec3 world_pos = (Model * vec4(newPos,1)).xyz;

    frag_color = mix(terrainColor, vec3(0.137, 0.584, 0.6), clamp((DronePosition.y - world_pos.y) / 150.0, 0, 0.8));
    if (ColorVariation == 0) {
        frag_color = terrainColor;
	}
    frag_normal = v_normal;
    frag_texture = v_texture;
    frag_position = v_position;

    gl_Position = Projection * View * Model * vec4(newPos, 1);
}
