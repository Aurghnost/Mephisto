#version 460 core

//! Not often modified data
layout (binding = 0) uniform UniformBufferObject {
	float truc;
} ubo;

//! Often modified data
layout(push_constant, std430) uniform Transform {
	mat4 model; 
	mat4 camera;
} transform;

layout (location = 0) in vec3 vertPosition;
layout (location = 1) in vec3 vertColor;
layout(location = 2) in vec2 texCoord;

layout (location = 0) out vec3 fragColor;
layout (location = 1) out vec2 fragTexCoord;

void main() {
	gl_Position = transform.camera * transform.model * vec4(vertPosition, 1.0);
	fragColor = vertColor;
	fragTexCoord = texCoord;
}
