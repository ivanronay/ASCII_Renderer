#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "shaderstuff.h"

int main() {
	int width = 1500; int height = 800;
	GLFWwindow* window = setup_window(width, height, "Function graph", true);
	if (!window) {
		return -1;
	}

	unsigned int vao; 
	glGenVertexArrays(1, &vao);

	unsigned int program = create_program_from_file("../shaders/canvas.txt", true);

	while (!glfwWindowShouldClose(window)) {
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		glUseProgram(program);
		glBindVertexArray(vao);

		glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

		glfwSwapBuffers(window);
		glfwPollEvents();
	}
	return 0;
};