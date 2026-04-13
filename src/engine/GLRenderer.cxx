#include "engine/GLRenderer.hxx"
#include <iostream>

GLRenderer::GLRenderer() : m_window(nullptr) {}

GLRenderer::~GLRenderer() {
	if (m_window) {
		glfwDestroyWindow(m_window);
	}
	glfwTerminate();
}

bool GLRenderer::Initialize(int w, int h, const char* title) {
	if (!glfwInit()) {
		std::cerr << "OpenX: Failed to initialize GLFW!" << std::endl;
		return false;
	}

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif


	m_window = glfwCreateWindow(w, h, title, nullptr, nullptr);
	if (!m_window) {
		glfwTerminate();
		std::cerr << "OpenX: Failed to create GLFW window!" << std::endl;
		return false;
	}

	glfwMakeContextCurrent(m_window);

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
		std::cerr << "OpenX: Failed to initialize GLAD!" << std::endl;
		return false;
	}

	glViewport(0, 0, w, h);

	return true;
}

bool GLRenderer::ShouldClose() {
	glfwPollEvents();
	return glfwWindowShouldClose(m_window);
}

void GLRenderer::BeginFrame() {
	glClearColor(1.0f, 0.0f, 0.0f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void GLRenderer::EndFrame() {
	glfwSwapBuffers(m_window);
}