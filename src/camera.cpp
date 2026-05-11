#include "camera.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

Camera camera_init() {
    Camera c;
	
	c.pos = glm::vec3(0.0f, 0.0f, 3.0f);
    c.front = glm::vec3(0.0f, 0.0f, -1.0f);
    c.up = glm::vec3(0.0f, 1.0f, 0.0f);

	return c;
}
