#pragma once

#include "Test.h"

#include "batch/BatchVertexBuffer.h"
#include "batch/BatchVertexBufferLayout.h"

#include <memory>
#include <fstream>

namespace test {
	
	class TestVectDraw :public Test
	{
	public:
		TestVectDraw();
		~TestVectDraw();

		void DrawGridPoints();
		void DrawLine(float x1, float y1, float x2, float y2);
		void CreateLine();
		void Clear();
		void SaveLines();
		std::vector<std::string> recursiveSearch(std::string numbers);
		void LoadLines();

		void OnWindowUpdate(float width, float height) override;
		void OnUpdate(float deltaTime) override;
		void OnRender() override;
		void OnImGuiRender() override;
	private:
		std::unique_ptr<BatchVertexArray> m_VAO;
		std::unique_ptr<BatchVertexBuffer>m_VertexBuffer;
		std::unique_ptr<BatchIndexBuffer> m_PointsIndexBuffer;
		std::unique_ptr<BatchIndexBuffer> m_LinesIndexBuffer;
		std::unique_ptr<Shader> m_Shader;

		glm::mat4 m_Proj, m_View;
		glm::vec3 m_translationA;

		std::vector<BatchVertex> points;
		std::vector<unsigned int> m_pointsIndices;
		std::vector<BatchVertex> lines;
		std::vector<unsigned int> m_linesIndices; // Order of vertices to draw
		std::vector<BatchVertex> normalLines; // used to draw the normal dir of the actual lines
		std::vector<unsigned int> m_normalLinesIndices;

		float m_width, m_height;
		unsigned int n_lines = 0;
		unsigned int n_normalLines = 0;
		std::vector<std::vector<bool>> m_gridClick;
		std::vector<std::vector<int>> m_gridIBO;
		int m_gridIndex = 0;
		bool m_newVertex = false;
		float x1=-1, y1=-1, x2=-1, y2=-1;
		float m_dimensions[3] = {1.0f, 1.0f, 1.0f};
		float m_heights[2] = { 0.0f, 5.0f };
		int m_sectorID = 0;
		int m_nSectors = 0;
		float m_sectorFloor = 0.0f;
		float m_sectorCeiling = 0.0f;

		std::ofstream file;
		char m_path[500] = "./res/";
		char m_filename[500] = "";
	};
}