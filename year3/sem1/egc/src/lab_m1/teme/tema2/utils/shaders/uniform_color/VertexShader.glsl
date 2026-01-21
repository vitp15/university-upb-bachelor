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
uniform vec3 Color;
uniform vec3 DronePosition;
uniform int Fog;

// Output
out vec3 frag_color;
out vec3 frag_normal;
out vec2 frag_texture;
out vec3 frag_position;

void main()
{
    vec3 world_pos = (Model * vec4(v_position,1)).xyz;
    float dist = distance(world_pos, DronePosition);

    frag_color = mix(Color, vec3(1), clamp(dist / 450, 0, 0.8));
    if (Fog == 0) {
		frag_color = Color;
    }
    frag_normal = v_normal;
    frag_texture = v_texture;
    frag_position = v_position;

    gl_Position = Projection * View * Model * vec4(v_position, 1);
}
