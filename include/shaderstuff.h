#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>

#define ShaderTypes \
	X(VERTEX) \
	X(FRAGMENT) \
	X(GEOMETRY) \
	X(COMPUTE)

#define X(type) type,
enum ShaderType {
	ShaderTypes
	LENGTH
};
#undef X

#define X(type) std::string type;
struct ShaderData {
	ShaderTypes
};
#undef X

GLFWwindow* setup_window(int width, int height, const char* title,
	bool log = false,
	int opengl_version_major = 4,
	int opengl_version_minor = 5,
	GLFWmonitor* monitor = NULL,
	GLFWwindow* share = NULL);
ShaderData read_program_from_file(const std::string& source, const bool log = false);
unsigned int compile_shader(const std::string& source, unsigned int shader_type);
unsigned int create_program(const ShaderData& source);
unsigned int create_program_from_file(const std::string& source, const bool log);