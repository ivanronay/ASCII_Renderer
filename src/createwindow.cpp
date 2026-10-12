#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <iostream>
#include <fstream>
#include <string>
#include "shaderstuff.h"

template<typename T>
void attrib_layout(GLuint index, GLint size, GLenum type, GLboolean normalized, std::size_t offset) {
    glVertexAttribPointer(index, size, type, normalized,
        sizeof(T),
        reinterpret_cast<void*>(offset));
    glEnableVertexAttribArray(index);
}

struct Vertex {
	glm::vec2 position;
	glm::vec2 tex_coord;
};

int main(void)
{
    GLFWwindow* window;

    /* Initialize glfw */
    if (glfwInit() != GLFW_TRUE)
        return -1;

    /* Create a windowed mode window and its OpenGL context */
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 5);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    window = glfwCreateWindow(800, 600, "Hello World", NULL, NULL);
    if (!window)
    {
        std::cerr << "Failed to initialize GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }

    /* Make the window's context current */
    glfwMakeContextCurrent(window);

    // initialize glad
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cerr << "Failed to initialize OpenGL context" << std::endl;
        return -1;
    }

    std::cout << glGetString(GL_VERSION) << std::endl;

    ShaderData shaderdata = read_program_from_file("../shaders/basic.txt", true);
    unsigned int program = create_program(shaderdata);
    glUseProgram(program);

    Vertex verticies[] = {
        { {-0.5f, -0.5f}, {0.0f, 0.0f}},
        { {0.5f, -0.5f}, {1.0f, 0.0f}},
        { {0.0f,  0.5f}, {0.5f, 1.0f}}
    };

    unsigned int vao;
	glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);

    unsigned int buffer;
    glGenBuffers(1, &buffer);
    glBindBuffer(GL_ARRAY_BUFFER, buffer);
    glBufferData(GL_ARRAY_BUFFER, 3 * sizeof(Vertex), verticies, GL_STATIC_DRAW);

    attrib_layout<Vertex>(0, 2, GL_FLOAT, GL_FALSE, offsetof(Vertex, position));
    attrib_layout<Vertex>(1, 2, GL_FLOAT, GL_FALSE, offsetof(Vertex, tex_coord));
    //glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
    //glEnableVertexAttribArray(0);

    /* Loop until the user closes the window */
    while (!glfwWindowShouldClose(window))
    {
        /* Render here */
        glClear(GL_COLOR_BUFFER_BIT);
		glDrawArrays(GL_TRIANGLES, 0, 3);

        /* Swap front and back buffers */
        glfwSwapBuffers(window);

        /* Poll for and process events */
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}