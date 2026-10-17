#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "shaderstuff.h"

int main() {
	int width = 1500; int height = 800;
	GLFWwindow* window = setup_window(width, height, "ASCII Basic Renderer", true);
	if (!window) {
		return -1;
	}
	//int fbwidth, fbheight;
	//glfwGetFramebufferSize(window, &fbwidth, &fbheight);
	//glViewport(0, 0, fbwidth, fbheight);

	unsigned int vao;
	glGenVertexArrays(1, &vao);

	unsigned int program = create_program_from_file("../shaders/ascii_basic.txt", false);
	glUseProgram(program);
	glUniform2f(glGetUniformLocation(program, "size"), width, height);
	glUniform2f(glGetUniformLocation(program, "gsize"), 50,120);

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