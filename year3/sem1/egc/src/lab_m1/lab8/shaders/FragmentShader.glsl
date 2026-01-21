#version 330

// Input
in vec3 world_position;
in vec3 world_normal;

// Uniforms for light properties
uniform vec3 light_direction[2];
uniform vec3 light_position[2];
uniform vec3 eye_position;

uniform float material_kd;
uniform float material_ks;
uniform int material_shininess;

// TODO(student): Declare any other uniforms
uniform int is_spot;
uniform float spot_angle;

uniform vec3 object_color;

// Output
layout(location = 0) out vec4 out_color;

void point_light_contribution(vec3 light_pos, vec3 light_dir, vec3 lightColor, out vec3 ambient_light, out vec3 diffuse_light, out vec3 specular_light);

void main()
{
    // TODO(student): Compute the total light. You can just add the components
    // together, but if you're feeling extra fancy, you can add individual
    // colors to the light components. To do that, pick some vec3 colors that
    // you like, and multiply them with the respective light components.

    vec3 ambient_light[2], diffuse_light[2], specular_light[2];
    vec3 lightColor[2];
    lightColor[0]= vec3(1);
    lightColor[1]= vec3(1, 0, 0);
    vec3 lightColorFinal = vec3(0);
    for (int i = 0; i < 2; i++) {
        point_light_contribution(light_position[i], light_direction[i], lightColor[i], ambient_light[i], diffuse_light[i], specular_light[i]);
        lightColorFinal += ambient_light[i] + 1 / pow(distance(light_position[i], world_position), 2) * (diffuse_light[i] + specular_light[i]);
    }

    out_color = vec4(lightColorFinal * object_color, 1);
}

void point_light_contribution(vec3 light_pos, vec3 light_dir, vec3 lightColor, out vec3 ambient_light, out vec3 diffuse_light, out vec3 specular_light) {
    // It's important to distinguish between "reflection model" and
    // "shading method". In this shader, we are experimenting with the Phong
    // (1975) and Blinn-Phong (1977) reflection models, and we are using the
    // Phong (1975) shading method. Don't mix them up!

    vec3 V = normalize(eye_position - world_position);
    vec3 L = normalize(light_pos - world_position);
    //vec3 N = normalize(mat3(Model) * V);
    vec3 N = world_normal;
    vec3 H = normalize(L + V);
    vec3 R = reflect(-L, N);

    ambient_light = vec3(material_kd * 0.25);
    diffuse_light = material_kd * lightColor * max (dot(N,L), 0);
    specular_light = vec3(0);

    if (diffuse_light.x > 0 || diffuse_light.y > 0 || diffuse_light.z > 0)
    {
        specular_light = material_ks * lightColor * pow(max(dot(V, R), 0), material_shininess);
        // specular_light = material_ks * lightColor * pow(max(dot(N, H), 0), material_shininess);
    }

    // TODO(student): If (and only if) the light is a spotlight, we need to do
    // some additional things.
    if (is_spot == 1) {
        float cut_off = radians(spot_angle);
        float spot_light = dot(-L, light_dir);
        float spot_light_limit = cos(cut_off);
        if (spot_light > spot_light_limit)
        {
	        // fragmentul este iluminat de spot, deci se calculeaza valoarea luminii conform  modelului Phong
	        // se calculeaza atenuarea luminii
            float linear_att = (spot_light - spot_light_limit) / (1.0f - spot_light_limit);
            float light_att_factor = pow(linear_att, 2);
            diffuse_light = diffuse_light * light_att_factor;
            specular_light = specular_light * light_att_factor;
        } else {
			diffuse_light = vec3(0);
			specular_light = vec3(0);
        }
    }
}
