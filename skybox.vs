#version 330 core

layout (location = 0) in vec3 position;

out vec3 texCoords;

uniform mat4 projection;
uniform mat4 view;

void main()
{
    vec4 Position = projection * view * vec4(position, 1.0);
    gl_Position = vec4(Position.x, Position.y, Position.w, Position.w);
    texCoords = vec3(position.x, position.y, -position.z);

    //texCoords = position;
    //vec4 pos = projection * view * vec4(position, 1.0);
   // gl_Position = pos.xyww;
}