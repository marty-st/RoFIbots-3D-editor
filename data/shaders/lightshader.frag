#version 450
layout(binding = 1, std140) uniform Material {
    vec4 ambient_color;
    vec4 diffuse_color;
    vec4 specular_color;
} material;

layout(location = 4) uniform vec3 light_color;
layout(location = 5) uniform vec4 light_pos;
layout(location = 6) uniform vec3 view_pos;

layout(location = 0) in vec3 frag_position;
layout(location = 1) in vec3 frag_normal;

layout(location = 0) out vec4 final_color;

void main()
{
    //ambient
    vec3 ambient = material.ambient_color.rgb * light_color;

    // diffuse
    vec3 norm = normalize(frag_normal);
    vec3 light_dir = normalize(light_pos.xyz - frag_position * light_pos.w);
    float NdotL = max(dot(norm, light_dir), 0.0);

    vec3 diffuse = NdotL * material.diffuse_color.rgb * light_color;

    // specular
    vec3 viewDir = normalize(view_pos - frag_position);
    vec3 reflectDir = reflect(-light_dir, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.specular_color.w);
    vec3 specular =  spec * material.specular_color.rgb * light_color; 

    vec3 color = (ambient + diffuse + specular);

    // color = color / (color + 1.0);       // tone mapping
    // color = pow(color, vec3(1.0 / 2.2)); // gamma correction

    final_color = vec4(color, 1.0);
    
}
