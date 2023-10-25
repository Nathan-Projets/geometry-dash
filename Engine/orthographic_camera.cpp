#include "orthographic_camera.hpp"

OrthographicCamera::OrthographicCamera(const Frustrum &frustrum, const glm::vec3 &position, float rotation)
{
    this->CameraFrustrum = frustrum;
    this->Rotation = rotation;
    this->Zoom = glm::vec2(1.0f);

    ProjectionMatrix = glm::ortho(this->CameraFrustrum.left, this->CameraFrustrum.right, this->CameraFrustrum.bottom, this->CameraFrustrum.top, this->CameraFrustrum.near, this->CameraFrustrum.far);

    ViewProjectionMatrix = ProjectionMatrix * ViewMatrix;
}

void OrthographicCamera::RecalculateMatrix()
{
    glm::mat4 transform = glm::translate(glm::mat4(1.0f), Position);
    transform = glm::rotate(transform, glm::radians(this->Rotation), glm::vec3(0, 1, 0));
    transform = glm::scale(transform, glm::vec3(this->Zoom, 1.0f));
    
    ViewMatrix = glm::inverse(transform);
    ViewProjectionMatrix = ProjectionMatrix * ViewMatrix;
}