#pragma once

#include "BatchVertex.h"

#include <iostream>
#include <array>
#include <vector>

class BatchVertexBuffer
{
private:
	unsigned int m_RendererID;
public:
	BatchVertexBuffer(unsigned int size);
	~BatchVertexBuffer();

	void Bind(std::vector<BatchVertex> vertices) const;
	void Unbind() const;
};