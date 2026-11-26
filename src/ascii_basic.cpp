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

#define IM_CLAMP(V, MN, MX)     ((V) < (MN) ? (MN) : (V) > (MX) ? (MX) : (V))

namespace Palette
{
	// Neutrals
	inline constexpr ImVec4 Grey1 = ImVec4(0.055f, 0.058f, 0.065f, 1.0f); // surfaces
	inline constexpr ImVec4 Grey2 = ImVec4(0.075f, 0.080f, 0.090f, 1.0f); // surfaces
	inline constexpr ImVec4 Grey3 = ImVec4(0.100f, 0.105f, 0.118f, 1.0f); // surfaces
	inline constexpr ImVec4 Grey4 = ImVec4(0.135f, 0.140f, 0.155f, 1.0f); // surfaces
	inline constexpr ImVec4 Grey5 = ImVec4(0.180f, 0.185f, 0.205f, 1.0f); // borders
	inline constexpr ImVec4 Grey6 = ImVec4(0.250f, 0.255f, 0.280f, 1.0f); // borders
	inline constexpr ImVec4 Grey7 = ImVec4(0.420f, 0.430f, 0.460f, 1.0f); // text
	inline constexpr ImVec4 Grey8 = ImVec4(0.680f, 0.690f, 0.720f, 1.0f); // text
	inline constexpr ImVec4 Grey9 = ImVec4(0.880f, 0.885f, 0.900f, 1.0f); // text

	// Reds
	inline constexpr ImVec4 Red1 = ImVec4(0.180f, 0.075f, 0.085f, 1.0f); // subtle
	inline constexpr ImVec4 Red2 = ImVec4(0.280f, 0.095f, 0.110f, 1.0f); // subtle
	inline constexpr ImVec4 Red3 = ImVec4(0.420f, 0.120f, 0.145f, 1.0f); // hover, active
	inline constexpr ImVec4 Red4 = ImVec4(0.620f, 0.180f, 0.210f, 1.0f); // hover, active
	inline constexpr ImVec4 Red5 = ImVec4(0.780f, 0.240f, 0.275f, 1.0f); // strong accent
	inline constexpr ImVec4 Red6 = ImVec4(0.900f, 0.340f, 0.380f, 1.0f); // strong accent
}

bool inline generate_glyph_atlas(unsigned int& glyph_atlas,const unsigned int font_height_px, const char* glyphs, unsigned int& glyph_width, unsigned int& glyph_height) {

	// font library setup
	FT_Library ft;
	if (FT_Init_FreeType(&ft))
	{
		std::cerr << "ERROR::FREETYPE: Could not init FreeType Library" << std::endl;
		return false;
	}

	FT_Face face;
	if (FT_New_Face(ft, "../assets/fonts/cour.ttf", 0, &face))
	{
		std::cerr << "ERROR::FREETYPE: Failed to load font" << std::endl;
		return false;
	}

	FT_Set_Pixel_Sizes(face, 0, font_height_px);
	FT_Matrix matrix{ 0x10000L, 0, 0, -0x10000L };
	FT_Set_Transform(face, &matrix, nullptr);
	if (!FT_IS_FIXED_WIDTH(face)) {
		std::cerr << "WARNING::FREETYPE: Font is not monospaced" << std::endl;
	}
	glyph_width = face->size->metrics.max_advance >> 6;
	glyph_height = face->size->metrics.height >> 6;
	glGenTextures(1, &glyph_atlas);
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D_ARRAY, glyph_atlas);
	std::vector<unsigned char> empty(glyph_width * glyph_height * strlen(glyphs), 0);
	glTexImage3D(GL_TEXTURE_2D_ARRAY,
		0,
		GL_RED,
		glyph_width,
		glyph_height,
		strlen(glyphs),
		0,
		GL_RED,
		GL_UNSIGNED_BYTE,
		empty.data());

	auto glyph_length = strlen(glyphs);
	for (int i = 0; i < glyph_length; i++) {
		if (FT_Load_Char(face, glyphs[i], FT_LOAD_RENDER))
		{
			std::cerr << "ERROR::FREETYTPE: Failed to load Glyph" << std::endl;
			return false;
		}
		auto bitmap = face->glyph->bitmap;
		int x_offset = (glyph_width - bitmap.width) / 2;
		int y_offset = (glyph_height - bitmap.rows) / 2;
		glTexSubImage3D(GL_TEXTURE_2D_ARRAY,
			0,
			x_offset,
			y_offset,
			i,
			bitmap.width,
			bitmap.rows,
			1,
			GL_RED,
			GL_UNSIGNED_BYTE,
			bitmap.buffer);
	}

	glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
	glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);

	glm::vec4 border_color(0.0f, 0.0f, 0.0f, 1.0f);
	glTexParameterfv(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_BORDER_COLOR, glm::value_ptr(border_color));

	glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

	FT_Done_Face(face);
	FT_Done_FreeType(ft);
	return true;
}

void inline ApplyGlobalStyle(ImGuiStyle& style) {
	style.FontSizeBase = 21.0f;

	style.WindowPadding = ImVec2(8.0f, 8.0f);
	style.FramePadding = ImVec2(6.0f, 3.0f);
	style.ItemSpacing = ImVec2(6.0f, 4.0f);
	style.ItemInnerSpacing = ImVec2(4.0f, 3.0f);
	style.CellPadding = ImVec2(5.0f, 3.0f);

	style.IndentSpacing = 14.0f;
	style.ScrollbarSize = 12.0f;
	style.GrabMinSize = 10.0f;

	style.WindowBorderSize = 0.0f;
	style.ChildBorderSize = 0.0f;
	style.FrameBorderSize = 1.0f;
	style.PopupBorderSize = 1.0f;

	style.WindowRounding = 0.0f;
	style.ChildRounding = 0.0f;
	style.FrameRounding = 2.0f;
	style.PopupRounding = 3.0f;
	style.ScrollbarRounding = 2.0f;
	style.GrabRounding = 2.0f;

	style.ImageBorderSize = 0.0f;

	// adjust colors
	ImVec4* c = style.Colors;
	c[ImGuiCol_WindowBg] = Palette::Grey2;
	c[ImGuiCol_ChildBg] = Palette::Grey2;
	c[ImGuiCol_PopupBg] = Palette::Grey3;
	c[ImGuiCol_MenuBarBg] = Palette::Grey4;
	c[ImGuiCol_FrameBg] = Palette::Grey4;

	c[ImGuiCol_Text] = Palette::Grey9;
	c[ImGuiCol_TextDisabled] = Palette::Grey7;

	c[ImGuiCol_Border] = Palette::Grey5;
	c[ImGuiCol_Separator] = Palette::Grey5;

	c[ImGuiCol_Button] = Palette::Grey5;
	c[ImGuiCol_ButtonHovered] = Palette::Red3;
	c[ImGuiCol_ButtonActive] = Palette::Red4;

	c[ImGuiCol_Header] = Palette::Red1;
	c[ImGuiCol_HeaderHovered] = Palette::Red3;
	c[ImGuiCol_HeaderActive] = Palette::Red4;

	c[ImGuiCol_ScrollbarBg] = Palette::Grey2;
	c[ImGuiCol_ScrollbarGrab] = Palette::Grey3;
	c[ImGuiCol_ScrollbarGrabHovered] = Palette::Grey4;
	c[ImGuiCol_ScrollbarGrabActive] = Palette::Red2;

	c[ImGuiCol_CheckMark] = Palette::Red5;
	c[ImGuiCol_SliderGrab] = Palette::Red4;
	c[ImGuiCol_SliderGrabActive] = Palette::Red5;

	c[ImGuiCol_TableBorderLight] = Palette::Grey5;
	c[ImGuiCol_TableBorderStrong] = Palette::Grey6;
	c[ImGuiCol_SeparatorHovered] = Palette::Red4;
	c[ImGuiCol_SeparatorActive] = Palette::Red5;
}

struct InspectorData {
	ImU32   ImageBgColor = ImGui::ColorConvertFloat4ToU32(Palette::Grey1);
	bool    ViewReset = true;
	ImVec2  ViewOffset; // in image space
	float   Zoom = 1.0f;
	float   ZoomMin = 0.1f;
	float   ZoomMax = 1000.0f;
};

void InspectorWidget(InspectorData& data, const char* label, ImVec2 widget_size, ImTextureRef buffer, ImVec2 canvas_size) {
	ImGuiIO& io = ImGui::GetIO();
	ImGuiPlatformIO& platform_io = ImGui::GetPlatformIO();
	ImDrawList* draw_list = ImGui::GetWindowDrawList();
	IM_ASSERT(widget_size.x >= 0.0f && widget_size.y >= 0.0f);

	// Layout canvas
	ImGui::InvisibleButton(label, widget_size);
	ImVec2 inspector_min = ImGui::GetItemRectMin();
	ImVec2 inspector_max = ImGui::GetItemRectMax();

	if (data.ViewReset)
		data.ViewOffset = ImVec2((widget_size.x * 0.5f / data.Zoom) - 0.5f, (widget_size.y * 0.5f / data.Zoom) - 0.5f); // Add half a pixel padding
	data.ViewReset = false;

	// Handle inputs
	if (ImGui::SetItemKeyOwner(ImGuiKey_MouseWheelY))
		if (io.MouseWheel != 0.0f) {
			data.Zoom = IM_CLAMP(data.Zoom * (1.0f + io.MouseWheel * 0.10f), data.ZoomMin, data.ZoomMax);
			data.ViewOffset.x += (io.MousePos.x - inspector_min.x) * (io.MouseWheel * 0.10f) / data.Zoom;
			data.ViewOffset.y += (io.MousePos.y - inspector_min.y) * (io.MouseWheel * 0.10f) / data.Zoom;
		}
	float zoom = data.Zoom;
	if (ImGui::IsItemActive() && ImGui::IsMouseDragging(0))
	{
		data.ViewOffset.x -= io.MouseDelta.x / zoom;
		data.ViewOffset.y -= io.MouseDelta.y / zoom;
	}

	// Display buffer
	ImVec2 buffer_min, buffer_max;
	buffer_min.x = (float)(int)((inspector_min.x - (data.ViewOffset.x * zoom)) + (widget_size.x * 0.5f));
	buffer_min.y = (float)(int)((inspector_min.y - (data.ViewOffset.y * zoom)) + (widget_size.y * 0.5f));
	buffer_max.x = (float)(int)(buffer_min.x + canvas_size.x * zoom);
	buffer_max.y = (float)(int)(buffer_min.y + canvas_size.y * zoom);
	draw_list->AddRect(ImVec2(inspector_min.x - 1.0f, inspector_min.y - 1.0f), ImVec2(inspector_max.x + 1.0f, inspector_max.y + 1.0f), IM_COL32(255, 0, 0, 255));
	draw_list->PushClipRect(inspector_min, inspector_max, true);
	draw_list->AddRectFilled(buffer_min, buffer_max, data.ImageBgColor);
	/*if (platform_io.DrawCallback_SetSamplerNearest != NULL)
		draw_list->AddCallback(platform_io.DrawCallback_SetSamplerNearest);*/
	draw_list->AddImage(buffer, buffer_min, buffer_max);
	/*if (platform_io.DrawCallback_SetSamplerLinear != NULL)
		draw_list->AddCallback(ImGui::GetPlatformIO().DrawCallback_SetSamplerLinear);*/

	draw_list->PopClipRect();
}

void inline DrawUI(ImGuiViewport* viewport, ImTextureRef image, InspectorData& inspector_data, ImVec2 canvas_size) {
	/*ImGui::SetNextWindowPos(viewport->WorkPos);
	ImGui::SetNextWindowSize(viewport->WorkSize);*/

	/*ImGui::ShowDemoWindow();*/

	ImGui::SetNextWindowPos(viewport->WorkPos);
	ImGui::SetNextWindowSize(viewport->WorkSize);

	ImGui::PushStyleVarY(ImGuiStyleVar_FramePadding, 10.0f);
	if (!ImGui::Begin("MainWindow", nullptr,
		ImGuiWindowFlags_MenuBar |
		ImGuiWindowFlags_NoDecoration |
		ImGuiWindowFlags_NoMove |
		ImGuiWindowFlags_NoResize |
		ImGuiWindowFlags_NoBringToFrontOnFocus |
		ImGuiWindowFlags_NoNavFocus |
		ImGuiWindowFlags_NoSavedSettings
	)) {
		ImGui::End();
		ImGui::PopStyleVar();
		return;
	}

	// UI description
	if (ImGui::BeginMenuBar()) {

		if (ImGui::BeginMenu("File")) {
			ImGui::MenuItem("New");
			ImGui::MenuItem("Open");
			ImGui::MenuItem("Save");
			ImGui::MenuItem("Export");
			ImGui::EndMenu();
		}
		ImGui::EndMenuBar();
	}

	ImGui::PopStyleVar();

	if (ImGui::BeginTable("Layout", 2, ImGuiTableFlags_Resizable)) {

		ImGui::TableSetupColumn("Leftpanel", ImGuiTableColumnFlags_WidthStretch);
		ImGui::TableSetupColumn("Controls", ImGuiTableColumnFlags_WidthFixed, 300.0f);
		ImGui::TableNextColumn();

		if (ImGui::BeginChild("Viewport", ImVec2(0, -100), ImGuiChildFlags_ResizeY, ImGuiWindowFlags_NoSavedSettings)) {
			
			//ImGui::Image(image, ImVec2(2*643, 2*360));
			InspectorWidget(inspector_data,"##Inspector",ImVec2(0,0), image, canvas_size);
		}
		ImGui::EndChild();

		ImGui::Separator();
		if (ImGui::BeginChild("Info", ImVec2(0, 0), ImGuiChildFlags_FrameStyle)) {

			ImGui::Text("Some infos!");
		}
		ImGui::EndChild();

		ImGui::TableNextColumn();
		if (ImGui::BeginChild("Controls", ImVec2(0, 0), ImGuiChildFlags_FrameStyle)) {

			ImGui::Text("Some controls");
			ImGui::Button("Click me");
		}
		ImGui::EndChild();

		ImGui::EndTable();
	}

	ImGui::End();
}

int main() {

	// useful variables
	unsigned int window_width = 1500;
	unsigned int window_height = 800;
	unsigned int n_cells_x = 125; // output resolution
	unsigned int font_height_px = 18;
	const char* glyphs = " .,+:;oxS@#";

	// window setup
	GLFWwindow* window = setup_window(window_width, window_height, "ASCII Basic Renderer", true);
	if (!window) {
		return -1;  
	}

	// OpenGL state
	glEnable(GL_CULL_FACE);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

	// generate glyph atlas
	unsigned int glyph_atlas, glyph_width, glyph_height;
	if (!generate_glyph_atlas(glyph_atlas, font_height_px, glyphs, glyph_width, glyph_height)) {
		return -1;
	}

	// import image
	stbi_set_flip_vertically_on_load(false);
	int input_width, input_height, channels;
	unsigned char* data = stbi_load("../assets/images/rubiks.jpg", &input_width, &input_height, &channels, 1);
	if(!data) {
		std::cerr << "Failed to load image" << std::endl;
		return -1;
	}
	//std::vector<unsigned char> empty(input_width * input_height,250);
	unsigned int input_image;
	glGenTextures(1, &input_image);
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, input_image);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RED, input_width, input_height, 0, GL_RED, GL_UNSIGNED_BYTE, data);

	glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
	glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	stbi_image_free(data);

	float group_width = (float)input_width / n_cells_x;
	float group_height = group_width * ((float)glyph_height / glyph_width);
	unsigned int n_cells_y = input_height / group_height;
	unsigned int output_width = n_cells_x * glyph_width;
	unsigned int output_height = n_cells_y * glyph_height;
	glViewport(0, 0, output_width, output_height);

	unsigned int output_image;
	glGenTextures(1, &output_image);
	glBindTexture(GL_TEXTURE_2D, output_image);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, output_width, output_height, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	unsigned int fbo;
	glGenFramebuffers(1, &fbo);
	glBindFramebuffer(GL_FRAMEBUFFER, fbo);
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, output_image,0);

	// set up vao
	unsigned int vao;
	glGenVertexArrays(1, &vao);

	// set up program
	unsigned int program = create_program_from_file("../shaders/ascii_basic.txt", false);
	glUseProgram(program);
	glUniform2i(glGetUniformLocation(program, "n_cells"), n_cells_x, n_cells_y);
	glUniform1i(glGetUniformLocation(program, "glyphs"), 0);

	// Rendering
	glBindFramebuffer(GL_FRAMEBUFFER, fbo);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glUseProgram(program);
	glBindVertexArray(vao);
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, input_image);
	glBindTexture(GL_TEXTURE_2D_ARRAY, glyph_atlas);

	glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

	glBindTexture(GL_TEXTURE_2D, output_image);
	glGenerateMipmap(GL_TEXTURE_2D);
	glBindFramebuffer(GL_FRAMEBUFFER, 0);

	// ImGui setup
	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGui_ImplGlfw_InitForOpenGL(window, true);
	ImGui_ImplOpenGL3_Init();

	ImGuiIO& io = ImGui::GetIO();
	ImGuiViewport* viewport = ImGui::GetMainViewport();
	ImFont* font = io.Fonts->AddFontFromFileTTF("../assets/fonts/cour.ttf");
	ImGuiStyle& style = ImGui::GetStyle();
	InspectorData inspector_data;
	ApplyGlobalStyle(style);

	// render loop
	while (!glfwWindowShouldClose(window)) {
		ImGui_ImplOpenGL3_NewFrame();
		ImGui_ImplGlfw_NewFrame();
		ImGui::NewFrame();

		DrawUI(viewport, (void*)(intptr_t)output_image, inspector_data, ImVec2(output_width, output_height));

		ImGui::Render();
		ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

		glfwSwapBuffers(window);
		glfwPollEvents();
	}

	glDeleteTextures(1, &input_image);
	glDeleteTextures(1, &output_image);
	glDeleteFramebuffers(1, &fbo);
	glDeleteProgram(program);
	glDeleteVertexArrays(1, &vao);


	ImGui_ImplOpenGL3_Shutdown();
	ImGui_ImplGlfw_Shutdown();
	ImGui::DestroyContext();

	glfwDestroyWindow(window);
	glfwTerminate();
	return 0;
};