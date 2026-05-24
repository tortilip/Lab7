#version 410 core

layout (location = 0) in vec3 vp;
layout (location = 1) in vec3 aNormal;

out vec3 FragPos;
out vec3 Normal;

uniform mat4 transform;
uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main() {
    vec4 worldPos = model * transform * vec4(vp, 1.0);

    FragPos = vec3(worldPos);
    Normal = mat3(transpose(inverse(model * transform))) * aNormal;

    gl_Position = projection * view * worldPos;
}