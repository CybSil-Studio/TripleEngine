#ifndef CAMERA_COMPONENT_H
#define CAMERA_COMPONENT_H

#include <triple/math/Mat4.h>

namespace triple::game
{
    struct CameraComponent
    {
        float fov = 70.0f;
        float nearPlane = 0.01f;
        float farPlane = 1000.0f;
        float aspectRatio = 16.0f / 9.0f;

        triple::math::Mat4 projectionMatrix{1.0f};
        triple::math::Mat4 viewMatrix{1.0f};
    };
} // namespace triple::game

#endif // CAMERA_COMPONENT_H
