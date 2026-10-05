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

ShaderData read_program_from_file(const std::string& source, const bool log = false);
unsigned int compile_shader(const std::string& source, unsigned int shader_type);
unsigned int create_program(const ShaderData& source);