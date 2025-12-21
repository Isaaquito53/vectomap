#pragma once

#include <vector>

class BatchIndexBuffer
{
private:
	unsigned int m_RendererID;
	unsigned int m_Count;
	const unsigned int* m_data;
public:
	BatchIndexBuffer(const unsigned int* data, unsigned int count);
	~BatchIndexBuffer();

	void Bind() const;
	void Unbind() const;

	inline unsigned int GetCount() const { return m_Count; }
	inline const unsigned int* GetData() const { return m_data; }

	inline void SetCount(unsigned int count) { m_Count = count; }
};