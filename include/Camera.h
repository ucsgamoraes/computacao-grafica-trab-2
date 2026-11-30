#ifndef CAMERA_H
#define CAMERA_H

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

class Camera {
public:
    Camera();
    glm::mat4 view() const;
    glm::vec3 position() const { return cameraPos; }
    glm::vec3 front() const { return cameraFront; }
    void processInput(GLFWwindow* window, float deltaTime);

private:
    glm::vec3 cameraPos;
    glm::vec3 cameraFront;
    glm::vec3 cameraUp;
    float yaw, pitch;
    void viraCamera(float x, float y);
};

#endif
