#ifndef CAMERA_H
#define CAMERA_H

#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

class Camera {
public:
    Camera();
    glm::mat4 view() const;
    void processInput(GLFWwindow* window, float deltaTime);

private:
    glm::vec3 cameraPos;
    glm::vec3 cameraFront;
    glm::vec3 cameraUp;
    float yaw, pitch;
    void viraCamera(float x, float y);
};

#endif
