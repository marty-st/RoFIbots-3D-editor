#version 450
layout(location = 3) uniform vec3 objectColor;

layout(location = 0) out vec4 FragColor;

void main()
{
    FragColor = vec4(objectColor, 1.0f);
}
