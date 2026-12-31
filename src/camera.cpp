#include "camera.hpp"

static glm::vec3 getSurfaceForward(
	const glm::vec3& front,
	const glm::vec3& worldUp)
{
	glm::vec3 tangent =
		front - glm::dot(front, worldUp) * worldUp;

	if (glm::length(tangent) < 0.0001f)
		return glm::vec3(0.0f);

	return glm::normalize(tangent);
}

static glm::quat rotationBetween(
	const glm::vec3& from,
	const glm::vec3& to)
{
	float dot = glm::clamp(glm::dot(from, to), -1.0f, 1.0f);

	if (dot < -0.999999f)
	{
		glm::vec3 axis = glm::cross(from, glm::vec3(1, 0, 0));

		if (glm::length(axis) < 0.0001f)
			axis = glm::cross(from, glm::vec3(0, 1, 0));

		axis = glm::normalize(axis);

		return glm::angleAxis(glm::radians(180.0f), axis);
	}

	glm::vec3 axis = glm::cross(from, to);

	return glm::normalize(
		glm::quat(1.0f + dot, axis.x, axis.y, axis.z)
	);
}

void Camera::updateVectors()
{
	front = glm::normalize(
		m_orientation * glm::vec3(0, 0, -1)
	);

	right = glm::normalize(
		m_orientation * glm::vec3(1, 0, 0)
	);

	up = glm::normalize(
		m_orientation * glm::vec3(0, 1, 0)
	);
}

Camera::Camera(
	glm::vec3 positionIn,
	glm::vec3 upIn,
	float yawIn,
	float pitchIn
)
	: m_orientation(glm::quat(1.0f, 0.0f, 0.0f, 0.0f)), m_projectionMatrix(glm::mat4(1.0f)), position(positionIn), front(glm::vec3(0.0f, 0.0f, -1.0f)), up(upIn), right(0), worldUp(upIn), yaw(yawIn), pitch(pitchIn),
	movementSpeed(2.5f), cameraSensitivity(0.085f), fov(45.0f)
{
	setDirection(yawIn, pitchIn);
}

void Camera::moveForward(float dt)
{
	position += glm::normalize(glm::vec3(front.x, 0.0f, front.z)) * movementSpeed * dt;
}

void Camera::moveBackward(float dt)
{
	position -= glm::normalize(glm::vec3(front.x, 0.0f, front.z)) * movementSpeed * dt;
}

void Camera::moveRight(float dt)
{
	position += glm::normalize(glm::vec3(right.x, 0.0f, right.z)) * movementSpeed * dt;
}

void Camera::moveLeft(float dt)
{
	position -= glm::normalize(glm::vec3(right.x, 0.0f, right.z)) * movementSpeed * dt;
}

void Camera::moveUp(float dt)
{
	position += worldUp * movementSpeed * dt;
}

void Camera::moveDown(float dt)
{
	position -= worldUp * movementSpeed * dt;
}

void Camera::setDirection(float yawIn, float pitchIn)
{
	yaw = yawIn;
	pitch = pitchIn;

	glm::vec3 frontTemp;

	frontTemp.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
	frontTemp.y = sin(glm::radians(pitch));
	frontTemp.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));

	frontTemp = glm::normalize(frontTemp);

	right = glm::normalize(glm::cross(frontTemp, worldUp));
	up = glm::normalize(glm::cross(right, frontTemp));

	glm::mat3 rotationMatrix(right, up, -frontTemp);

	m_orientation = glm::normalize(glm::quat_cast(rotationMatrix));

	updateVectors();
}

void Camera::processMouseMovement(float xoffset, float yoffset, bool constrainPitch)
{
	xoffset *= cameraSensitivity;
	yoffset *= cameraSensitivity;

	glm::quat yawRotation = glm::angleAxis(
		glm::radians(-xoffset),
		glm::normalize(worldUp)
	);

	m_orientation = yawRotation * m_orientation;

	updateVectors();

	float pitchChange = yoffset;

	if (constrainPitch)
	{
		float newPitch = glm::clamp(pitch + yoffset, -89.0f, 89.0f);

		pitchChange = newPitch - pitch;
		pitch = newPitch;
	}
	else {
		pitch += yoffset;
	}

	glm::quat pitchRotation = glm::angleAxis(glm::radians(pitchChange), right);

	m_orientation = pitchRotation * m_orientation;

	m_orientation = glm::normalize(m_orientation);																																																														

	updateVectors();
}

void Camera::processMouseScroll(float yoffset, bool constrainFov)
{
	fov -= yoffset;

	float minFov = 10.0f;
	float maxFov = 60.0f;

	if (constrainFov)
	{
		if (fov < minFov)
			fov = minFov;

		if (fov > maxFov)
			fov = maxFov;
	}
}

void Camera::setUpDirection(const glm::vec3& newUp)
{
	if (glm::length(newUp) < 0.0001f)
		return;

	glm::vec3 oldUp = glm::normalize(worldUp);
	glm::vec3 targetUp = glm::normalize(newUp);

	glm::quat rotation = glm::rotation(oldUp, targetUp);

	m_orientation = glm::normalize(rotation * m_orientation);

	worldUp = targetUp;

	updateVectors();
}

void Camera::moveOnSphere(
	const glm::vec3& direction,
	float dt,
	const glm::vec3& planetCenter)
{
	glm::vec3 oldUp =
		glm::normalize(position - planetCenter);

	float radius = glm::length(position - planetCenter);

	if (radius < 0.0001f)
		return;

	glm::vec3 tangent =
		direction - glm::dot(direction, oldUp) * oldUp;

	if (glm::length(tangent) < 0.0001f)
		return;

	tangent = glm::normalize(tangent);

	float distance = movementSpeed * dt;
	float angle = distance / radius;

	glm::vec3 newUp =
		glm::normalize(oldUp * cos(angle) + tangent * sin(angle));

	position = planetCenter + newUp * radius;

	glm::quat rotation = rotationBetween(oldUp, newUp);

	m_orientation = glm::normalize(rotation * m_orientation);

	worldUp = newUp;

	updateVectors();
}

void Camera::moveForwardOnSphere(float dt, const glm::vec3& center)
{
	glm::vec3 forward = getSurfaceForward(front, worldUp);
	moveOnSphere(forward, dt, center);
}

void Camera::moveBackwardOnSphere(float dt, const glm::vec3& center)
{
	glm::vec3 forward = getSurfaceForward(front, worldUp);
	moveOnSphere(-forward, dt, center);
}

void Camera::moveRightOnSphere(float dt, const glm::vec3& center)
{
	glm::vec3 forward = getSurfaceForward(front, worldUp);

	if (glm::length(forward) < 0.0001f)
		return;

	glm::vec3 surfaceRight =
		glm::normalize(glm::cross(forward, worldUp));

	moveOnSphere(surfaceRight, dt, center);
}

void Camera::moveLeftOnSphere(float dt, const glm::vec3& center)
{
	glm::vec3 forward = getSurfaceForward(front, worldUp);

	if (glm::length(forward) < 0.0001f)
		return;

	glm::vec3 surfaceRight =
		glm::normalize(glm::cross(forward, worldUp));

	moveOnSphere(-surfaceRight, dt, center);
}

void Camera::moveUpFromSphere(float dt, const glm::vec3 & planetCenter)
{
	glm::vec3 moveUp = glm::normalize(position - planetCenter);

	position += moveUp * movementSpeed * dt;
}

void Camera::moveDownToSphere(float dt, const glm::vec3 & planetCenter)
{
	glm::vec3 moveUp = glm::normalize(position - planetCenter);

	position -= moveUp * movementSpeed * dt;
}

void Camera::setProjectionMatrix(float aspectRatio, float nearPlane, float farPlane)
{
	m_projectionMatrix = glm::perspective(glm::radians(fov), aspectRatio, nearPlane, farPlane);
}

void Camera::bind(Shader& shader)
{
	shader.setMat4("view", getViewMatrix());
	shader.setMat4("projection", getProjectionMatrix());
	shader.setVec3("viewPos", position);
}