#version 330

// Input
in vec2 texcoord;

// Uniform properties
uniform sampler2D texture_1;
uniform sampler2D texture_2;
// TODO(student): Declare various other uniforms
uniform int mix_int;

// Output
layout(location = 0) out vec4 out_color;


void main()
{
    // TODO(student): Calculate the out_color using the texture2D() function.
    vec4 color1 = texture2D(texture_1, texcoord);
    vec4 color2 = texture2D(texture_2, texcoord);
    if ((mix_int == 1 && color1.a * color2.a < 0.5) || (mix_int == 0 && color1.a < 0.5)) {
	    discard;
    }
    if (mix_int == 1) {
        out_color = mix(color1, color2, 0.5);
    } else {
        out_color = color1;
    }
}
