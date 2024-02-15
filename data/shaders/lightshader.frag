#version 450
layout(binding = 0, std140) uniform Camera {
    mat4 view;
    mat4 projection;
    vec4 position;
} camera;

layout(binding = 1, std140) uniform Material {
    vec4 ambient_color;
    vec4 diffuse_color;
    vec4 specular_color;
} material;

layout(location = 4) uniform vec3 light_color;
layout(location = 5) uniform vec4 light_position;

layout(location = 0) in vec3 frag_position;
layout(location = 1) in vec3 frag_normal;

layout(location = 0) out vec4 final_color;

void main()
{
    vec3 light_vector = light_position.xyz - frag_position * light_position.w;

    // Blinn-Phong components
    vec3 to_light = normalize(light_vector);
    vec3 normal = normalize(frag_normal);
    vec3 to_eye = normalize(camera.position.xyz - frag_position);
    vec3 halfway = normalize(to_light + to_eye);

    float NdotL = max(dot(normal, to_light), 0.0);
    float NdotH = max(dot(normal, halfway), 0.0001);

    vec3 ambient = material.ambient_color.rgb * light_color;
    vec3 diffuse = material.diffuse_color.rgb * light_color;
    vec3 specular = material.specular_color.rgb * light_color;

    // Environment Mapping
    // if (object.ambient_color.w > 0.0)
    //     specular = specular * texture(skybox_texture, vec3(skybox_rotation * vec4(H, 1.0))).rgb;

    vec3 color = ambient + NdotL * diffuse + pow(NdotH, material.specular_color.w) * specular;

    // color = color / (color + 1.0);       // tone mapping
    // color = pow(color, vec3(1.0 / 2.2)); // gamma correction

    final_color = vec4(color, material.diffuse_color.w);
    
}
