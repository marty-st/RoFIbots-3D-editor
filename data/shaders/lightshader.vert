#version 450
layout(location = 0) uniform mat4 model;
layout(location = 1) uniform mat4 view;
layout(location = 2) uniform mat4 projection;

layout(location = 0) in vec3 position;
layout(location = 1) in vec3 normal;

layout(location = 0) out vec3 frag_position;
layout(location = 1) out vec3 frag_normal;

void main()
{
    frag_normal = vec3(model * vec4(normal, 0.0));
    frag_position = vec3(model * vec4(position, 1.0));
    
    gl_Position = projection * view * vec4(frag_position, 1.0);
}
