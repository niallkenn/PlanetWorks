#ifndef MAT_HPP
#define MAT_HPP

#include <cstdint>
#include <vector>
#include "texture.hpp"
#include "shader.hpp"

enum class TexFlags : uint8_t
{
	DIFFUSE = 1 << 0,
	SPECULAR = 1 << 1,
	EMISSION = 1 << 2
};

class Material
{
public:
	Material(std::vector<Texture> textures, float shininess, float emissionStrength);

	Material() = default;

	~Material() = default;

	Material(const Material& other) = delete;
	Material& operator=(const Material& other) = delete;

	Material(Material&& other) noexcept = default;
	Material& operator=(Material&& other) noexcept = default;

	uint8_t flags;
	std::vector<Texture> textures;

	float shininess;
	float emissionStrength;

	void bind(Shader& shader);
	void updateTextures(std::vector<Texture> newTextures);
};

#endif // MAT_HPP