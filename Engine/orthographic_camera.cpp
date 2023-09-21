#include "orthographic_camera.hpp"

OrthographicCamera::OrthographicCamera(const Frustrum &frustrum, const glm::vec3 &position, float rotation)
{
    this->CameraFrustrum = frustrum;
    this->Rotation = rotation;

    ProjectionMatrix = glm::ortho(this->CameraFrustrum.left, this->CameraFrustrum.right, this->CameraFrustrum.bottom, this->CameraFrustrum.top, this->CameraFrustrum.near, this->CameraFrustrum.far);

    ViewProjectionMatrix = ProjectionMatrix * ViewMatrix;
}

void OrthographicCamera::RecalculateMatrix()
{
    glm::mat4 transform = glm::translate(glm::mat4(1.0f), Position);
    transform = glm::rotate(transform, glm::radians(this->Rotation), glm::vec3(0, 1, 0));

    ViewMatrix = glm::inverse(transform);
    ViewProjectionMatrix = ProjectionMatrix * ViewMatrix;
}
