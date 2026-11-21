#include "shaderstuff.h"
#include <fstream>
#include <string>
#include <sstream>

void APIENTRY glDebugCallback(GLenum source,
	GLenum type,
	unsigned int id,
	GLenum severity,
	GLsizei length,
	const char* message,
	const void* userParam) {

	std::cerr << "\nOpenGL error(" << id << "):" << message << std::endl;
}

GLFWwindow* setup_window(int width, int height, const char* title,
						 bool log,
						 int opengl_version_major, int opengl_version_minor,
						 GLFWmonitor* monitor, GLFWwindow* share) {
	GLFWwindow* window;

	/* Initialize glfw */
	if (glfwInit() != GLFW_TRUE)
		return nullptr;

	/* Create a windowed mode window and its OpenGL context */
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, opengl_version_major);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, opengl_version_minor);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef _DEBUG
	glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, true);
#endif
	//glfwWindowHint(GLFW_DECORATED, GLFW_FALSE);
	window = glfwCreateWindow(width, height, title, monitor, share);
	if (!window)
	{
		if (log)
			std::cerr << "Failed to initialize GLFW window" << std::endl;
		glfwTerminate();
		return nullptr;
	}

	// minimum sizes
	glfwSetWindowSizeLimits(
		window,
		300,
		200,
		GLFW_DONT_CARE,
		GLFW_DONT_CARE
	);

	/* Make the window's context current */
	glfwMakeContextCurrent(window);

	// initialize glad
	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
	{
		if (log)
			std::cerr << "Failed to initialize OpenGL context" << std::endl;
		return nullptr;
	}

	// Debug context init
	int flags;
	glGetIntegerv(GL_CONTEXT_FLAGS, &flags);
	if (flags & GL_CONTEXT_FLAG_DEBUG_BIT) {
		std::cout << "OpenGL debugging set up\n";
		glEnable(GL_DEBUG_OUTPUT);
		glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
		glDebugMessageCallback(glDebugCallback, nullptr);
	}

	if (log)
		std::cout << "OpenGL version: " << glGetString(GL_VERSION) << std::endl;
	return window;
}

ShaderData read_program_from_file(const std::string& source, const bool log) {
	std::ifstream file(source);

	if (!file.is_open()) {
		std::cerr << "Error! File couldn't be opened: " << source << std::endl;
	}

	std::stringstream ss[(int)ShaderType::LENGTH];
	ShaderType current_shader_type = VERTEX;
	std::string line;
	while (std::getline(file, line)) {

		#define X(type) if (line == "#"#type) { current_shader_type = type; continue;}
		ShaderTypes
		#undef X

		ss[(int)current_shader_type] << line << '\n';
	}

	if (log) {
		#define X(type) std::cout << #type " SHADER\n" << ss[(int)type].str();
		ShaderTypes;
		#undef X
	}

	#define X(type) ss[(int)type].str(),
	return { ShaderTypes };
	#undef X
}

unsigned int compile_shader(const std::string& source, unsigned int shader_type) {
	const unsigned int id = glCreateShader(shader_type);
	const char* source_data = source.c_str();
	glShaderSource(id, 1, &source_data, NULL);
	glCompileShader(id);

	int  success;
	glGetShaderiv(id, GL_COMPILE_STATUS, &success);
	if (!success) {
		int log_size;
		glGetShaderiv(id, GL_INFO_LOG_LENGTH, &log_size);
		char* info_log = (char*)alloca(log_size * sizeof(char));
		glGetShaderInfoLog(id, log_size, NULL, info_log);
		std::cerr << info_log << std::endl;
	}

	return id;
}

unsigned int create_program(const ShaderData& source) {
	unsigned int vertex_shader = compile_shader(source.VERTEX, GL_VERTEX_SHADER);
	unsigned int fragment_shader = compile_shader(source.FRAGMENT, GL_FRAGMENT_SHADER);

	unsigned int program = glCreateProgram();
	glAttachShader(program, vertex_shader);
	glAttachShader(program, fragment_shader);
	glLinkProgram(program);

	int  success;
	glGetProgramiv(program, GL_LINK_STATUS, &success);
	if (!success) {
		int log_size;
		glGetProgramiv(program, GL_INFO_LOG_LENGTH, &log_size);
		char* info_log = (char*)alloca(log_size * sizeof(char));
		glGetProgramInfoLog(program, log_size, NULL, info_log);
		std::cerr << info_log << std::endl;
	}

	glDeleteShader(vertex_shader);
	glDeleteShader(fragment_shader);

	return program;
}

unsigned int create_program_from_file(const std::string& source, const bool log) {
	return create_program(read_program_from_file(source, log));
}