#pragma once

#include <string>

class Texture
{
private:
	unsigned char* texelData;
	int width, height, nrChannels;
public:
	unsigned int texID;
	unsigned int GenTexture(const std::string filepath, unsigned int slot);
};

