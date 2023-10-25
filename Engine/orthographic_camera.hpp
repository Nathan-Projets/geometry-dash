#ifndef ORTHOGRAPHIC_CAMERA_HPP
#define ORTHOGRAPHIC_CAMERA_HPP

#include "camera.hpp"

class OrthographicCamera : public Camera
{
public:
    struct Frustrum
    {
        float left;
        float right;
        float bottom;
        float top;
        float near;
        float far;
    };

    glm::vec2 Zoom;

public:
    OrthographicCamera(const Frustrum &frustrum = {-1.0f, 1.0f, -1.0f, 1.0f, 1.0f, -1.0f},
                       const glm::vec3 &position = glm::vec3(0.0f), float rotation = 0.0f);
    ~OrthographicCamera() = default;

    OrthographicCamera(const OrthographicCamera &camera) : Camera(camera)
    {
        this->Rotation = camera.Rotation;
        this->CameraFrustrum = camera.CameraFrustrum;
    }

    void SetRotation(float rotation)
    {
        this->Rotation = rotation;
        this->RecalculateMatrix();
    }

    void SetFrustrum(const Frustrum &frustrum)
    {
        this->CameraFrustrum = frustrum;
        this->RecalculateMatrix();
    }

    void SetZoom(glm::vec2 scale)
    {
        this->Zoom = scale;
        this->RecalculateMatrix();
    }

    void ResetPosition()
    {
        this->SetPosition(glm::vec3(0.0f));
    }

protected:
    void RecalculateMatrix();

protected:
    float Rotation; // in degrees around the Z axis
    Frustrum CameraFrustrum;
};

#endif