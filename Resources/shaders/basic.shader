#shader vertex
#version 330 core

layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aColor;
layout(location = 2) in vec2 aTexCoord;	

out vec4 vertexColor;
out vec2 texCoord;

uniform mat4 mvp;

void main()
{
	gl_Position = mvp * vec4(aPos, 1.0);
	vertexColor = vec4(aColor, 1.0);
	texCoord = aTexCoord;
}

#shader fragment
#version 330 core

out vec4 FragColor;
in vec4 vertexColor;
in vec2 texCoord;

uniform vec4 ourColor;
uniform sampler2D texture1;
uniform sampler2D texture2;

void main()
{
//	FragColor = mix(texture(texture1, texCoord), texture(texture2, texCoord), 0.2);
	FragColor = texture(texture2, texCoord);
}