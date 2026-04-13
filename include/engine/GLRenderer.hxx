#pragma once
#include "IRenderer.hxx"
#include <glad/glad.h>
#include <GLFW/glfw3.h>

class GLRenderer : public IRenderer {
public:
	GLRenderer();
	virtual ~GLRenderer();

	bool Initialize(int w, int h, const char* title) override;
	void BeginFrame() override;
	void EndFrame() override;
	bool ShouldClose() override;

private:
	GLFWwindow* m_window;
};