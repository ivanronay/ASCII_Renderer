#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <ft2build.h>
#include FT_FREETYPE_H

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include "shaderstuff.h"

int main() {

	// useful variables
	int width = 1500; int height = 800;
	int font_height = 48;

	// window setup
	GLFWwindow* window = setup_window(width, height, "ASCII Basic Renderer", true);
	if (!window) {
		return -1;  
	}
	int fbwidth, fbheight;
	glfwGetFramebufferSize(window, &fbwidth, &fbheight);
	glViewport(0, 0, fbwidth, fbheight);

	// font library setup
	FT_Library ft;
	if (FT_Init_FreeType(&ft))
	{
		std::cerr << "ERROR::FREETYPE: Could not init FreeType Library" << std::endl;
		return -1;
	}

	FT_Face face;
	if (FT_New_Face(ft, "../fonts/cour.ttf", 0, &face))
	{
		std::cerr << "ERROR::FREETYPE: Failed to load font" << std::endl;
		return -1;
	}

	// generate texture for the character 'f'
	FT_Set_Pixel_Sizes(face, 0, font_height);
	FT_Matrix matrix{ 0x10000L, 0, 0, -0x10000L };
	FT_Set_Transform(face, &matrix, nullptr);
	if (FT_Load_Char(face, 'F', FT_LOAD_RENDER))
	{
		std::cerr << "ERROR::FREETYTPE: Failed to load Glyph" << std::endl;
		return -1;
	}

	glEnable(GL_CULL_FACE);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

	unsigned int texture;
	glGenTextures(1, &texture);
	glBindTexture(GL_TEXTURE_2D, texture);
	glTexImage2D(GL_TEXTURE_2D,
				 0,
				 GL_RED,
				 face->glyph->bitmap.width,
				 face->glyph->bitmap.rows,
				 0,
				 GL_RED,
				 GL_UNSIGNED_BYTE,
				 face->glyph->bitmap.buffer);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
	glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, glm::value_ptr(glm::vec4(0.0f, 0.0f, 0.0f, 1.0f)));
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	// set up vao
	unsigned int vao;
	glGenVertexArrays(1, &vao);

	// set up program
	unsigned int program = create_program_from_file("../shaders/ascii_basic.txt", false);
	glUseProgram(program);
	glUniform2f(glGetUniformLocation(program, "size"), fbwidth, fbheight);
	glUniform2f(glGetUniformLocation(program, "gsize"),face->glyph->bitmap.width,face->glyph->bitmap.rows);
	glUniform1i(glGetUniformLocation(program, "glyph"), 0);

	FT_Done_Face(face);
	FT_Done_FreeType(ft);

	// render loop
	while (!glfwWindowShouldClose(window)) {
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		glUseProgram(program);
		glBindVertexArray(vao);
		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, texture);

		glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

		glfwSwapBuffers(window);
		glfwPollEvents();
	}
	return 0;
};