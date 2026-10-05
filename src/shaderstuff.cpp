#include <glad/glad.h>
#include <fstream>
#include <iostream>
#include <string>
#include <sstream>
#include "shaderstuff.h"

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