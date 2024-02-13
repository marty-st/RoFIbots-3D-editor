#version 450
layout(location = 3) uniform vec3 object_color;
layout(location = 4) uniform vec3 light_color;
layout(location = 5) uniform vec4 light_pos;
layout(location = 6) uniform vec3 view_pos;

layout(location = 0) in vec3 frag_position;
layout(location = 1) in vec3 frag_normal;

layout(location = 0) out vec4 final_color;

void main()
{
    //ambient
    float ambientStrength = 0.1;
    vec3 ambient = ambientStrength * light_color;

    // diffuse
    vec3 norm = normalize(frag_normal);

    vec3 lightDir = normalize(light_pos.xyz - frag_position * light_pos.w);

    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = diff * light_color;

    // specular
    float specularStrength = 0.5; // TO DO: Object shine
    vec3 viewDir = normalize(view_pos - frag_position);
    vec3 reflectDir = reflect(-lightDir, norm);  
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32);
    vec3 specular = specularStrength * spec * light_color; 

    vec3 color = (ambient + diffuse + specular) * object_color;

    // color = color / (color + 1.0);       // tone mapping
    // color = pow(color, vec3(1.0 / 2.2)); // gamma correction

    final_color = vec4(color, 1.0);
    
}
