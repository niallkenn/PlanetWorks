#ifndef CAM_HPP
#define CAM_HPP

#define GLM_ENABLE_EXPERIMENTAL

#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtx/quaternion.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "shader.hpp"

class Camera
{
private:
	void updateVectors();

	void moveOnSphere(
		const glm::vec3& direction,
		float dt,
		const glm::vec3& planetCenter
	);

	glm::quat m_orientation;
	glm::mat4 m_projectionMatrix;

public:
	glm::vec3 position;
	glm::vec3 front;
	glm::vec3 up;
	glm::vec3 right;
	glm::vec3 worldUp;

	float yaw;
	float pitch;

	float movementSpeed;
	float cameraSensitivity;
	float fov;

	Camera(
		glm::vec3 positionIn = glm::vec3(0.0f),
		glm::vec3 upIn = glm::vec3(0.0f, 1.0f, 0.0f),
		float yawIn = -90.0f,
		float pitchIn = 0.0f
	);

	void moveForward(float dt);
	void moveBackward(float dt);
	void moveRight(float dt);
	void moveLeft(float dt);
	void moveUp(float dt);
	void moveDown(float dt);

	void setDirection(float yawIn, float pitchIn);

	void processMouseMovement(float xoffset, float yoffset, bool constrainPitch = true);
	void processMouseScroll(float yoffset, bool constrainFov = true);

	void setUpDirection(const glm::vec3& newUp);

	inline const glm::mat4 getViewMatrix() const
	{
		return glm::lookAt(position, position + front, up);
	}

	inline const glm::mat4 getProjectionMatrix() const
	{
		return m_projectionMatrix;
	}

	void moveForwardOnSphere(float dt, const glm::vec3& planetCenter);
	void moveBackwardOnSphere(float dt, const glm::vec3& planetCenter);
	void moveRightOnSphere(float dt, const glm::vec3& planetCenter);
	void moveLeftOnSphere(float dt, const glm::vec3& planetCenter);
	void moveUpFromSphere(float dt, const glm::vec3& planetCenter);
	void moveDownToSphere(float dt, const glm::vec3& planetCenter);

	void setProjectionMatrix(float aspectRatio, float nearPlane, float farPlane);

	void bind(Shader& shader);
};

#endif // CAM_HPP
