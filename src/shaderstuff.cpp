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

void compile_program(const ShaderData& source) {

}