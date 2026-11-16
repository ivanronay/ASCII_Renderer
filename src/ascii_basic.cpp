#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <ft2build.h>
#include FT_FREETYPE_H

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

#include "shaderstuff.h"

int main() {

	// useful variables
	int width = 1500; int height = 800;
	int font_height_px = 12;
	const char* glyphs = " .,+:;oxS@#";

	// window setup
	GLFWwindow* window = setup_window(width, height, "ASCII Basic Renderer", true);
	if (!window) {
		return -1;  
	}
	int frame_buffer_width, frame_buffer_height;
	glfwGetFramebufferSize(window, &frame_buffer_width, &frame_buffer_height);
	glViewport(0, 0, frame_buffer_width, frame_buffer_height);

	// ImGui setup
	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO();

	ImGui_ImplGlfw_InitForOpenGL(window, true);
	ImGui_ImplOpenGL3_Init();

	// font library setup
	FT_Library ft;
	if (FT_Init_FreeType(&ft))
	{
		std::cerr << "ERROR::FREETYPE: Could not init FreeType Library" << std::endl;
		return -1;
	}

	FT_Face face;
	if (FT_New_Face(ft, "../assets/fonts/cour.ttf", 0, &face))
	{
		std::cerr << "ERROR::FREETYPE: Failed to load font" << std::endl;
		return -1;
	}

	// OpenGL state
	glEnable(GL_CULL_FACE);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

	// generate glyph atlas
	FT_Set_Pixel_Sizes(face, 0, font_height_px);
	FT_Matrix matrix{ 0x10000L, 0, 0, -0x10000L };
	FT_Set_Transform(face, &matrix, nullptr);

	if (!FT_IS_FIXED_WIDTH(face)) {
		std::cerr << "WARNING::FREETYPE: Font is not monospaced" << std::endl;
	}
	unsigned int cell_width = face->size->metrics.max_advance >> 6;
	unsigned int cell_height = face->size->metrics.height >> 6;
	unsigned int glyph_atlas;
	glGenTextures(1, &glyph_atlas);
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D_ARRAY, glyph_atlas);
	glTexImage3D(GL_TEXTURE_2D_ARRAY,
		0,
		GL_RED,
		cell_width,
		cell_height,
		strlen(glyphs),
		0,
		GL_RED,
		GL_UNSIGNED_BYTE,
		nullptr);
	for (int i = 0; i < strlen(glyphs); i++) {
		if (FT_Load_Char(face, glyphs[i], FT_LOAD_RENDER))
		{
			std::cerr << "ERROR::FREETYTPE: Failed to load Glyph" << std::endl;
			return -1;
		}
		int x_offset = (cell_width - face->glyph->bitmap.width) / 2;
		int y_offset = (cell_height - face->glyph->bitmap.rows) / 2;
		glTexSubImage3D(GL_TEXTURE_2D_ARRAY,
			0,
			x_offset,
			y_offset,
			i,
			face->glyph->bitmap.width,
			face->glyph->bitmap.rows,
			1,
			GL_RED,
			GL_UNSIGNED_BYTE,
			face->glyph->bitmap.buffer);
	}

	glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
	glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);

	glm::vec4 border_color(0.0f, 0.0f, 0.0f, 1.0f);
	glTexParameterfv(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_BORDER_COLOR, glm::value_ptr(border_color));
	
	glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

	// import image
	stbi_set_flip_vertically_on_load(true);
	int image_width, image_height, channels;
	unsigned char* data = stbi_load("../assets/images/rubiks.jpg", &image_width, &image_height, &channels, 1);
	if(!data) {
		std::cerr << "Failed to load image" << std::endl;
		return -1;
	}
	unsigned int image_texture;
	glGenTextures(1, &image_texture);
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, image_texture);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RED, image_width, image_height, 0, GL_RED, GL_UNSIGNED_BYTE, data);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	// set up vao
	unsigned int vao;
	glGenVertexArrays(1, &vao);

	// set up program
	unsigned int program = create_program_from_file("../shaders/ascii_basic.txt", false);
	glUseProgram(program);
	glUniform2f(glGetUniformLocation(program, "size"), frame_buffer_width, frame_buffer_height);
	//glUniform2f(glGetUniformLocation(program, "gsize"),cell_width,cell_height);
	glUniform1i(glGetUniformLocation(program, "glyphs"), 0);

	FT_Done_Face(face);
	FT_Done_FreeType(ft);

	// render loop
	while (!glfwWindowShouldClose(window)) {
		ImGui_ImplOpenGL3_NewFrame();
		ImGui_ImplGlfw_NewFrame();
		ImGui::NewFrame();

		ImGuiViewport* viewport = ImGui::GetMainViewport();

		/*ImGui::SetNextWindowPos(viewport->WorkPos);
		ImGui::SetNextWindowSize(viewport->WorkSize);*/

		//ImGui::ShowDemoWindow();

		ImGui::SetNextWindowPos(viewport->WorkPos);
		ImGui::SetNextWindowSize(viewport->WorkSize);
		ImGui::Begin(
			"MainWindow",
			nullptr,
			ImGuiWindowFlags_MenuBar |
			ImGuiWindowFlags_NoDecoration |
			ImGuiWindowFlags_NoMove |
			ImGuiWindowFlags_NoResize |
			ImGuiWindowFlags_NoBringToFrontOnFocus |
			ImGuiWindowFlags_NoNavFocus |
			ImGuiWindowFlags_NoSavedSettings
		);

		// UI description
		ImGui::BeginMenuBar();

		if (ImGui::BeginMenu("File")) {
			ImGui::MenuItem("New");
			ImGui::MenuItem("Open");
			ImGui::MenuItem("Save");
			ImGui::MenuItem("Export");
			ImGui::EndMenu();
		}

		ImGui::EndMenuBar();

		ImGui::BeginTable("Layout", 2, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg | ImGuiTableFlags_Resizable);
		
		ImGui::TableSetupColumn("Leftpanel", ImGuiTableColumnFlags_WidthStretch);
		ImGui::TableSetupColumn("Controls", ImGuiTableColumnFlags_WidthFixed, 300.0f);

		ImGui::TableNextColumn();
		ImGui::BeginChild("Viewport", ImVec2(0,-100), ImGuiChildFlags_ResizeY);
		ImGui::Image((void*)(intptr_t)image_texture, ImVec2(800, 600));
		ImGui::EndChild();

		ImGui::BeginChild("Info", ImVec2(0,0), ImGuiChildFlags_FrameStyle);
		ImGui::Text("Some infos!");
		ImGui::EndChild();

		ImGui::TableNextColumn();
		ImGui::Text("Some controls");

		ImGui::EndTable();


		ImGui::End();

		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		//glUseProgram(program);
		//glBindVertexArray(vao);
		//glActiveTexture(GL_TEXTURE0);
		//glBindTexture(GL_TEXTURE_2D_ARRAY, glyph_atlas);

		//glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

		ImGui::Render();
		ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

		glfwSwapBuffers(window);
		glfwPollEvents();
	}

	ImGui_ImplOpenGL3_Shutdown();
	ImGui_ImplGlfw_Shutdown();
	ImGui::DestroyContext();

	glfwDestroyWindow(window);
	glfwTerminate();
	return 0;
};