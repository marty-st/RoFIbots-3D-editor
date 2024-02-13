#version 450
layout(location = 3) uniform vec3 object_color;

layout(location = 0) out vec4 final_color;

void main()
{
    final_color = vec4(object_color, 1.0);
}
