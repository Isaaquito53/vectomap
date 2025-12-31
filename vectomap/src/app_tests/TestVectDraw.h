#pragma once

#include "Test.h"
#include "BSP.h"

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
		std::vector<int> screen2Grid(float x1, float y1);
		void DrawLine(float x1, float y1, float x2, float y2);
		void DrawAcknowledgementLine(float x1, float y1, float x2, float y2);
		void EraseLastLine();
		void CreateLine();
		void Clear();
		void SaveLines();
		std::vector<std::string> recursiveSearch(std::string numbers);
		void LoadLines();
		void HalfSpaceTest();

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
		std::vector<unsigned int> m_linesIndices;			// Order of vertices to draw
		std::vector<BatchVertex> normalLines;				// used to draw the normal dir of the actual lines
		std::vector<unsigned int> m_normalLinesIndices;
		std::vector<BatchVertex> acknowledgementLine;		// acknowledgement line while drawing

		float m_width, m_height;							// Screen dimensions
		unsigned int n_lines = 0;							// Number of lines
		unsigned int n_normalLines = 0;						// Number of normal lines
		std::vector<std::vector<bool>> m_gridClick;			// Grid to check clicks
		std::vector<std::vector<int>> m_gridIBO;			// Grid of IBO (at position x,y -> index of VBO where the point(x,y) is located)
		int m_gridIndex = 0;								// Aux var to add new vertex to the VBO
		bool m_newVertex = false;							// If true, every new point is a new vertex in the VBO
		float x1=-1, y1=-1, x2=-1, y2=-1;					// Mouse coord for the first and second click
		float m_dimensions[4] = {1.0f, 1.0f, 1.0f, 1.0f};	// Selected color
		float m_heights[2] = { 0.0f, 5.0f };				// Selected min/max height
		int m_sectorID = 0;									// Selected sector index
		int m_nSectors = 0;									// Number of sectors (used when saving/loading a map)
		float m_sectorFloor = 0.0f;							// Selected sector floor height
		float m_sectorCeiling = 0.0f;						// Selected sector ceiling height

		std::ofstream file;									// Aux var to control the opened file
		char m_path[500] = "./res/";						// Path where the file is located/saved
		char m_filename[500] = "";							// Aux var to store the file name

		bool m_halfSpaceTest = true;
		BSPNode BSPRoot;

		float m_controlTime = 0.0f;
	};
}