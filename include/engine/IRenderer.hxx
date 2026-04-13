#pragma once

class IRenderer {
public:
    virtual ~IRenderer() {}
    virtual bool Initialize(int w, int h, const char* title) = 0;
	virtual bool ShouldClose() = 0;
    virtual void BeginFrame() = 0;
    virtual void EndFrame() = 0;
};