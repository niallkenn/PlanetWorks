#include "camera.hpp"

void Camera::updateVectors()
{
	glm::vec3 front;

	front.x = cos(glm::radians(Yaw)) * cos(glm::radians(Pitch));
	front.y = sin(glm::radians(Pitch));
	front.z = sin(glm::radians(Yaw)) * cos(glm::radians(Pitch));
	
	Front = glm::normalize(front);

	Right = glm::normalize(glm::cross(Front, WorldUp));
	Up = glm::normalize(glm::cross(Right, Front));
}

Camera::Camera(
	glm::vec3 position,
	glm::vec3 up,
	float yaw,
	float pitch
)
	: Position(position), Front(glm::vec3(0.0f, 0.0f, -1.0f)), Up(up), Right(0), WorldUp(up), Yaw(yaw), Pitch(pitch),
	MovementSpeed(2.5f), CameraSensitivity(0.085f), Fov(45.0f)
{
	updateVectors();
}

void Camera::MoveForward(float dt)
{
	Position += glm::normalize(glm::vec3(Front.x, 0.0f, Front.z)) * MovementSpeed * dt;
}

void Camera::MoveBackward(float dt)
{
	Position -= glm::normalize(glm::vec3(Front.x, 0.0f, Front.z)) * MovementSpeed * dt;
}

void Camera::MoveRight(float dt)
{
	Position += glm::normalize(glm::vec3(Right.x, 0.0f, Right.z)) * MovementSpeed * dt;
}

void Camera::MoveLeft(float dt)
{
	Position -= glm::normalize(glm::vec3(Right.x, 0.0f, Right.z)) * MovementSpeed * dt;
}

void Camera::MoveUp(float dt)
{
	Position += WorldUp * MovementSpeed * dt;
}

void Camera::MoveDown(float dt)
{
	Position -= WorldUp * MovementSpeed * dt;
}

void Camera::SetDirection(float yaw, float pitch)
{
	Yaw = yaw;
	Pitch = pitch;
	updateVectors();
}

void Camera::ProcessMouseMovement(float xoffset, float yoffset, bool constrainPitch)
{
	xoffset *= CameraSensitivity;
	yoffset *= CameraSensitivity;

	Yaw += xoffset;
	Pitch += yoffset;

	if (constrainPitch)
	{
		if (Pitch > 89.0f)
			Pitch = 89.0f;
		if (Pitch < -89.0f)
			Pitch = -89.0f;
	}

	updateVectors();
}

void Camera::ProcessMouseScroll(float yoffset, bool constrainFov)
{
	Fov -= yoffset;

	float minFov = 10.0f;
	float maxFov = 45.0f;

	if (constrainFov)
	{
		if (Fov < minFov)
			Fov = minFov;

		if (Fov > maxFov)
			Fov = maxFov;
	}
}