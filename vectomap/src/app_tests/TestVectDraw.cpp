#include "TestVectDraw.h"

#include "batch/BatchRenderer.h"
#include "imgui/imgui.h"

#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"

#include <iostream>
#include <array>

namespace test {

    float xVD = 0.0f, yVD = 0.0f;

    const size_t MaxCount = 2000;
    const size_t MaxVertexCount = MaxCount * 4;
    const size_t MaxIndexCount = MaxCount * 6;
    const float gW = 35;
    const float gH = 35;

    /* --------------------------- */
    /* DRAWING & ERASING FUNCTIONS */
    /* --------------------------- */

    void TestVectDraw::DrawGridPoints()
    {
        float r = 1.0f; float g = 1.0f; float b = 1.0f; float a = 1.0f;
        int rows = 1920 / gW + 1;   int cols = 1080 / gH + 1;
        for (int i = 0; i < rows; i++)
        {
            for (int j = 0; j < cols; j++)
            {
                points.push_back(BatchVertex{
                { gW * i + gW/2, gH * j + gH/2, 0.0f},
                { r, g, b, a },
                {0.0f, 0.0f}, { 0.0f, 0.0f, 0.0f }
                    });
                
            }
        }
    }

    std::vector<int> TestVectDraw::screen2Grid(float x1, float y1)
    {
        return { int(x1 / gW), int(y1 / gH) };
    }

    void TestVectDraw::DrawLine(float x1, float y1, float x2, float y2)
    {
        /* Convert mouse coords to grid indices */
        std::vector<int> ind1 = screen2Grid(x1, y1);
        std::vector<int> ind2 = screen2Grid(x2, y2);

        // Unblock the clicked tiles
        m_gridClick[ind1[0]][ind1[1]] = false;
        m_gridClick[ind2[0]][ind2[1]] = false;

        // Define line parameters
        float r = m_dimensions[0]; float g = m_dimensions[1]; float b = m_dimensions[2]; float a = m_dimensions[3];
        m_nSectors = glm::max(m_nSectors, m_sectorID);

        /* Create line with 2 points/vertices and define point/vertex parameters */
        // Convert grid indices to screen coords
        float px1 = gW * ind1[0] + gW / 2, py1 = gH * ind1[1] + gH / 2;
        float px2 = gW * ind2[0] + gW / 2, py2 = gH * ind2[1] + gH / 2;
        /*Add the line to the BSP tree */
        BSPRoot.AddLine({ px1,py1 }, { px2,py2 });
        // Create the batchvertex considering the selected parameters
        BatchVertex bv1 = {
                { px1, py1, 0.0f},
                { r, g, b, a },
                {m_heights[0], m_heights[1]},
                {float(m_sectorID), m_sectorFloor, m_sectorCeiling}
        };
        BatchVertex bv2 = {
                { px2, py2, 0.0f },
                { r, g, b, a },
                {m_heights[0], m_heights[1]},
                { float(m_sectorID), m_sectorFloor, m_sectorCeiling}
        };
        bool newVertex = m_newVertex;
        
        if (m_gridIBO[ind1[0]][ind1[1]] != -1 && !newVertex)    // There exists a vertex in ind1.x,ind1.y
        {
            if (!(lines[m_gridIBO[ind1[0]][ind1[1]]] == bv1))   // But it is not the same vertex (different color, normal, etc.)
                newVertex = true;                               // Force to create a new batchvertex in the lines vector
        }
        /* Create new batchvertex P1 */
        if (m_gridIBO[ind1[0]][ind1[1]] == -1 || newVertex)
        {
            lines.push_back(bv1);
            m_gridIBO[ind1[0]][ind1[1]] = m_gridIndex;
            m_gridIndex++;
        }
        newVertex = m_newVertex;
        if (m_gridIBO[ind2[0]][ind2[1]] != -1 && !newVertex)    // There exists a vertex in ind2.x,ind2.y
        {
            if (!(lines[m_gridIBO[ind2[0]][ind2[1]]] == bv2))   // But it is not the same vertex (different color, normal, etc.)
                newVertex = true;                               // Force to create a new batchvertex in the lines vector
        }
        /* Create new batchvertex P2 */
        if (m_gridIBO[ind2[0]][ind2[1]] == -1 || newVertex)
        {
            lines.push_back(bv2);
            m_gridIBO[ind2[0]][ind2[1]] = m_gridIndex;
            m_gridIndex++;
        }
        // Add the corresponding index of the vertex that will be passed to the IBO
        m_linesIndices.push_back(m_gridIBO[ind1[0]][ind1[1]]);
        m_linesIndices.push_back(m_gridIBO[ind2[0]][ind2[1]]);
        n_lines += 1;

        /* Create Normal guide lines (right->left = down, left->right = up) */
        glm::vec3 norm = glm::normalize(glm::cross(
            glm::vec3(px1 - px2, py1 - py2, 0.0f),
            glm::vec3(px2 - px2, py2 - py2, 1.0f)));

        glm::vec3 mid = glm::vec3(abs(px2 + px1) / 2, abs(py2 + py1) / 2, 0.0f);

        /* norm+mid */
        normalLines.push_back(BatchVertex{
            { 10*norm.x+mid.x, 10*norm.y+mid.y, 0.0f },
            { r, g, b, a },
            {m_heights[0], m_heights[1]},
            { float(m_sectorID), m_sectorFloor, 0.0f}
            });
        /* mid */
        normalLines.push_back(BatchVertex{
            { mid.x, mid.y, 0.0f },
            { r, g, b, a },
            {m_heights[0], m_heights[1]},
            { float(m_sectorID), m_sectorFloor, 0.0f}
            });

        m_normalLinesIndices.push_back(0 + n_normalLines*2);
        m_normalLinesIndices.push_back(1 + n_normalLines*2);
        n_normalLines += 1;
    }

    void TestVectDraw::DrawAcknowledgementLine(float x1, float y1, float x2, float y2)
    {
        /* Convert mouse coords to grid indices */
        std::vector<int> ind1 = screen2Grid(x1, y1);
        std::vector<int> ind2 = screen2Grid(x2, y2);
        float px1 = gW * ind1[0] + gW / 2, py1 = gH * ind1[1] + gH / 2;
        float px2 = gW * ind2[0] + gW / 2, py2 = gH * ind2[1] + gH / 2;

        acknowledgementLine.push_back(BatchVertex{
            {px1, py1, 0.0f},
            {m_dimensions[0], m_dimensions[1], m_dimensions[2], m_dimensions[3] / 2},
            {0.0f, 0.0f},
            {0.0f, 0.0f, 0.0f}
            });
        acknowledgementLine.push_back(BatchVertex{
            {px2, py2, 0.0f},
            {m_dimensions[0], m_dimensions[1], m_dimensions[2], m_dimensions[3] / 2},
            {0.0f, 0.0f},
            {0.0f, 0.0f, 0.0f}
            });
    }

    void TestVectDraw::EraseLastLine()
    {
        n_lines--;
        n_normalLines--;

        std::vector<Vec2> lineErased;
        Vec3 pointErased = lines[m_linesIndices[m_linesIndices.size() - 1]].Position;
        lineErased.push_back({ pointErased.x, pointErased.y });
        pointErased = lines[m_linesIndices[m_linesIndices.size() - 2]].Position;
        lineErased.push_back({ pointErased.x, pointErased.y });
        BSPRoot.DeleteLine(lineErased[1], lineErased[0]); // line[1] is actually p2 and line[0] p1

        bool lineUnique = true;
        for (unsigned int l = 0; l < 2; l++)
        {
            lineUnique = true;
            for (unsigned int i = 0; i < m_linesIndices.size() - 1 - l; i++)
            {
                if (m_linesIndices[i] == m_linesIndices[m_linesIndices.size() - 1 - l])
                {
                    lineUnique = false;
                    break;
                }
            }
            if (lineUnique)
            {
                /* Convert mouse coords to grid indices */
                std::vector<int> ind = screen2Grid(lines.back().Position.x, lines.back().Position.y);
                m_gridIBO[ind[0]][ind[1]] = -1;
                m_gridIndex--;
                lines.pop_back();
            }
        }

        m_linesIndices.pop_back();
        m_linesIndices.pop_back();
        normalLines.pop_back();
        normalLines.pop_back();
        m_normalLinesIndices.pop_back();
        m_normalLinesIndices.pop_back();
    }

    void TestVectDraw::CreateLine()
    {
        /* Get mouse position */
        xVD = ImGui::GetIO().MousePos.x;
        yVD = m_height - ImGui::GetIO().MousePos.y;
        /* Convert mouse coords to grid indices */
        std::vector<int> ind = screen2Grid(xVD, yVD);
        /* Mouse collision */
        float px1 = gW * ind[0] + gW / 2, py1 = gH * ind[1] + gH / 2;
        //if (ImGui::GetIO().KeyAlt)
        m_halfSpaceTest = BSPRoot.CheckPoint({ px1, py1 });
        /* Check Ctrl and right click */
        
        if (ImGui::IsKeyReleased(ImGui::GetKeyIndex(ImGuiKey_Shift)))
        {
            /* Delete last line */
            if (n_lines != 0)
            {
                EraseLastLine();
            }
        }
        /* Check first or second click (they must be on different tiles) */
        if (ImGui::GetIO().MouseReleased[1] && !m_gridClick[ind[0]][ind[1]])
        {
            m_gridClick[ind[0]][ind[1]] = true;   // Block the clicked tile
            if (x1 == -1 && y1 == -1)
            {
                x1 = xVD;   y1 = yVD;   // Set pos1
            }
            else
            {
                x2 = xVD;   y2 = yVD;   // Set pos2
            }
        }
        acknowledgementLine.clear();
        /* If only pos1 is set, Draw the aknowledgement line */
        if (x1 != -1 && y1 != -1)
        {
            DrawAcknowledgementLine(x1, y1, xVD, yVD);
        }
        /* If pos2 is set, Draw the line and reset everything */
        if (x2 != -1 && y2 != -1)
        {
            DrawLine(x1, y1, x2, y2);
            x1 = -1;   y1 = -1;
            x2 = -1;   y2 = -1;
        }
    }

    void TestVectDraw::Clear()
    {
        /* Set up draw index grid */
        m_gridIBO.clear();
        int rows = 1920 / gW + 1;   int cols = 1080 / gH + 1;
        for (int i = 0; i < rows; i++)
        {
            std::vector<int> auxIBO;
            std::vector<bool> auxClick;
            for (int j = 0; j < cols; j++)
            {
                auxIBO.push_back(-1);
                auxClick.push_back(false);
            }
            m_gridIBO.push_back(auxIBO);
            m_gridClick.push_back(auxClick);
        }
        n_lines = 0;
        n_normalLines = 0;
        m_gridIndex = 0;
        lines.clear();
        m_linesIndices.clear();
        normalLines.clear();
        m_normalLinesIndices.clear();
        BSPRoot.Clear();
    }

    /* ------------------------ */
    /* SAVE & LOADING FUNCTIONS */
    /* ------------------------ */

    void TestVectDraw::SaveLines()
    {
        file.close();
        std::string path = m_path;
        path += m_filename;
        file = std::ofstream(path.c_str());
        float r, g, b, a = 1.0f;
        float sectorID, sectorFloor, sectorCeiling, min_h, max_h;
        float px1, py1;
        float px2, py2;
        // Save number of sectors:
        file << "N points: " << std::endl;
        file << std::to_string(lines.size() * 4) << std::endl;
        file << "N sectors: " << std::endl;
        file << std::to_string(m_nSectors) << std::endl;
        /* Save all the lines in groups of 2 points */
        for (unsigned int i = 0; i < m_linesIndices.size(); i += 2)
        {
            /* Load line parameters */
            unsigned int ind = m_linesIndices[i];
            unsigned int ind2 = m_linesIndices[i+1];
            r = lines[ind].Color.r;   g = lines[ind].Color.g;   b = lines[ind].Color.b; a = lines[ind].Color.a;
            sectorID = lines[ind].Normal.x;   sectorFloor = lines[ind].Normal.y;    sectorCeiling = lines[ind].Normal.z;
            min_h = lines[ind].Texture.x;     max_h = lines[ind].Texture.y;
            px1 = (lines[ind].Position.x - gW/2) / gW;       py1 = (lines[ind].Position.y - gH/2) / gH;
            px2 = (lines[ind2].Position.x - gW / 2) / gW;    py2 = (lines[ind2].Position.y - gH / 2) / gH;

            // Save line:   Color, Sector, Position
            file << "W: " << std::endl;
            // Color:   R, G, B, a
            file << "C:" << std::endl;
            file << std::to_string(r) << " " << std::to_string(g) << " " << std::to_string(b) << " " << std::to_string(a) << std::endl;
            // Sector:  sectorID, sectorFloor, sectorCeiling, min height, max height
            file << "S:" << std::endl;
            file << std::to_string(sectorID) << " " << std::to_string(sectorFloor) << " " << std::to_string(sectorCeiling) << " ";
            file << std::to_string(min_h) << " " << std::to_string(max_h) << std::endl;
            // Pos:     p.x, py, indexVBO
            file << "P1:" << std::endl;
            file << std::to_string(px1) << " " << std::to_string(py1) << " " << std::to_string(ind) << std::endl;
            file << "P2:" << std::endl;
            file << std::to_string(px2) << " " << std::to_string(py2) << " " << std::to_string(ind2) << std::endl;
        }
    }

    std::vector<std::string> TestVectDraw::recursiveSearch(std::string numbers)
    {
        bool space = false;
        int i = 0;
        std::vector<std::string> nums;
        std::string num;
        while (!space && i < numbers.size())
        {
            if (numbers[i] == ' ')
                space = true;
            else
                num.push_back(numbers[i]);
            i++;
        }
        nums.push_back(num);
        if (i != numbers.size())
        {
            std::vector<std::string> next_nums = recursiveSearch(numbers.erase(0, i));
            for (std::string next_num : next_nums)
                nums.push_back(next_num);
        }

        return nums;
    }

    void TestVectDraw::LoadLines()
    {
        Clear();

        std::string path = m_path;
        path += m_filename;
        std::ifstream stream(path.c_str());

        Vec2 p1, p2;
        std::string line;
        while (getline(stream, line))
        {
            /*
            N sectors # Number of sectors
            float(nSectors)
            W: # Wall
            C: # Color
            float(R), float(G), float(B), float(a) -> m_dimensions
            S: # Sector
            float(sectorID),float(sectorFloor), float(sectorCeiling), float(min_h), float(max_h) -> m_sectorID, m_sectorFloor, m_heights
            P1: # Point1
            float(x), float(z)
            P2: # Point2
            float(x), float(z)
            W:...
            */
        
            if (line.find("N sec") != std::string::npos)
            {
                getline(stream, line);
                m_nSectors = std::stoi(line);
            }
            else if (line.find("W") != std::string::npos)
            {
                getline(stream, line);
                if (line.find("C") != std::string::npos)
                {
                    getline(stream, line);
                    std::vector<std::string> color = recursiveSearch(line);
                    m_dimensions[0] = std::stof(color[0]);  m_dimensions[1] = std::stof(color[1]); 
                    m_dimensions[2] = std::stof(color[2]);  m_dimensions[3] = std::stof(color[3]);
                }
                getline(stream, line);
                if (line.find("S") != std::string::npos)
                {
                    getline(stream, line);
                    std::vector<std::string> sector = recursiveSearch(line);
                    m_sectorID = std::stoi(sector[0]);    
                    m_sectorFloor = std::stof(sector[1]); m_sectorCeiling = std::stof(sector[2]);
                    m_heights[0] = std::stof(sector[3]);  m_heights[1] = std::stof(sector[4]);
                }
                getline(stream, line);
                if (line.find("P1") != std::string::npos)
                {
                    getline(stream, line);
                    std::vector<std::string> pos = recursiveSearch(line);
                    p1.x = std::stof(pos[0]);   p1.y = std::stof(pos[1]);
                }
                getline(stream, line);
                if (line.find("P2") != std::string::npos)
                {
                    getline(stream, line);
                    std::vector<std::string> pos = recursiveSearch(line);
                    p2.x = std::stof(pos[0]);   p2.y = std::stof(pos[1]);
                }
                // The points are saved as world coords, that why it has to be multiplied by the amount of width/height of the current "tile"
                DrawLine(p1.x * gW, p1.y * gH, p2.x * gW, p2.y * gH);
            }
        }
    }

    void TestVectDraw::HalfSpaceTest() 
    {
        m_halfSpaceTest = true;
        /* Get mouse position */
        xVD = ImGui::GetIO().MousePos.x;
        yVD = m_height - ImGui::GetIO().MousePos.y;
        
        // For each line
        for (unsigned int i = 0; i < m_linesIndices.size(); i += 2)
        {
            // Get P1 of the line
            unsigned int ind = m_linesIndices[i];
            unsigned int ind2 = m_linesIndices[i+1];
            BatchVertex p1 = lines[ind];
            BatchVertex p2 = lines[ind2];
            // V = P1-MousePoint
            Vec2 v = { p1.Position.x - xVD, p1.Position.y - yVD };
            // Create Normal line 
            glm::vec3 norm = glm::normalize(glm::cross(
                glm::vec3(p1.Position.x - p2.Position.x, p1.Position.y - p2.Position.y, 0.0f),
                glm::vec3(p2.Position.x - p2.Position.x, p2.Position.y - p2.Position.y, 1.0f)));
            // if N·V (dot product) < 0 --> m_halfSpaceTest = false
            float dotProduct = glm::dot(glm::vec2(norm.x, norm.y), glm::vec2(v.x, v.y));
            std::cout << "Norms: " << norm.x << "," << norm.y << std::endl;
            if (dotProduct > 10)
            {
                m_halfSpaceTest = false;
                break;
            }
        }
    }

    /* -------------- */
    /* TEST FUNCTIONS */
    /* -------------- */

    TestVectDraw::TestVectDraw()
        : m_Proj(glm::ortho(0.0f, 960.0f, 0.0f, 540.0f, -1.0f, 1.0f)),
        m_View(glm::translate(glm::mat4(1.0f), glm::vec3(0, 0, 0))),
        m_translationA(1, 1, 0)
    {
        Clear();
        /* Draw grid of points */
        DrawGridPoints();

        /* Set up of OpenGL flags */
        GLCall(glEnable(GL_BLEND));
        GLCall(glDisable(GL_DEPTH_TEST));
        GLCall(glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA));

        unsigned int offset = 0;

        /* Set up point index buffer */
        for (size_t i = 0; i < MaxIndexCount; i += 6)
        {
            m_pointsIndices.push_back(0 + offset);
            m_pointsIndices.push_back(1 + offset);
            m_pointsIndices.push_back(2 + offset);

            m_pointsIndices.push_back(2 + offset);
            m_pointsIndices.push_back(3 + offset);
            m_pointsIndices.push_back(0 + offset);

            offset += 4;
        }
        m_PointsIndexBuffer = std::make_unique<BatchIndexBuffer>(m_pointsIndices.data(), MaxIndexCount);

        /* Set up lines index buffer */
        m_LinesIndexBuffer = std::make_unique<BatchIndexBuffer>(m_linesIndices.data(), MaxIndexCount);
        /* Set up of vertex buffer */
        m_VertexBuffer = std::make_unique<BatchVertexBuffer>(MaxVertexCount);
        /* Set up of vertex buffer layout */
        BatchVertexBufferLayout layout;
        layout.Push<float>(3);
        layout.Push<float>(4);
        layout.Push<float>(2);
        layout.Push<float>(3);
        /* Set up of vertex array (bind vb and layout together) */
        m_VAO = std::make_unique<BatchVertexArray>();
        m_VAO->AddBuffer(*m_VertexBuffer, layout);
        /* Set up shader(s) */
        m_Shader = std::make_unique<Shader>("./res/shaders/2D.shader");
        m_Shader->Bind();
    }

    TestVectDraw::~TestVectDraw()
    {
        m_PointsIndexBuffer->Unbind();
        m_LinesIndexBuffer->Unbind();
        m_VertexBuffer->Unbind();
        m_VAO->Unbind();
        m_Shader->Unbind();
    }

    void TestVectDraw::OnWindowUpdate(float width, float height)
    {
        m_Proj = glm::ortho(0.0f, width, 0.0f, height, -1.0f, 1.0f);
        m_width = width;    m_height = height;
    }

    void TestVectDraw::OnUpdate(float deltaTime)
    {
    }

    void TestVectDraw::OnRender()
    {
        //HalfSpaceTest();
        /* Reset the needed OpenGL flags */
        GLCall(glClearColor(0.0f, 0.0f, 0.0f, 0.0f));
        GLCall(glClear(GL_COLOR_BUFFER_BIT));

        CreateLine();

        //m_LinesIndexBuffer->SetCount(n_lines * 2);
        /* Define test renderer */
        BatchRenderer renderer;

        /* Uniforms + Draw call */
        /* Draw guide points */
        {
            glm::mat4 model = glm::translate(glm::mat4(1.0f), m_translationA);
            glm::mat4 mvp = m_Proj * m_View * model;
            //proj = glm::ortho(-2.0f + cos(r), 2.0f + cos(r), -1.5f + sin(r), 1.5f + sin(r), -1.0f, 1.0f);
            m_Shader->Bind();
            m_Shader->SetUniformMat4f("u_MVP", mvp);

            m_PointsIndexBuffer->Bind(m_pointsIndices);
            m_VertexBuffer->Bind(points);
            renderer.Draw(GL_POINTS, *m_VAO, *m_PointsIndexBuffer, *m_Shader);
        }
        /* Draw wall lines */
        {
            
            glm::mat4 model = glm::translate(glm::mat4(1.0f), m_translationA);
            glm::mat4 mvp = m_Proj * m_View * model;
            //proj = glm::ortho(-2.0f + cos(r), 2.0f + cos(r), -1.5f + sin(r), 1.5f + sin(r), -1.0f, 1.0f);
            m_Shader->Bind();
            m_Shader->SetUniformMat4f("u_MVP", mvp);

            m_LinesIndexBuffer->Bind(m_linesIndices);
            m_LinesIndexBuffer->SetCount(n_lines * 2);
            m_VertexBuffer->Bind(lines);
            renderer.Draw(GL_LINES, *m_VAO, *m_LinesIndexBuffer, *m_Shader);
        }
        /* Draw Normal guide lines */
        {
            
            glm::mat4 model = glm::translate(glm::mat4(1.0f), m_translationA);
            glm::mat4 mvp = m_Proj * m_View * model;
            //proj = glm::ortho(-2.0f + cos(r), 2.0f + cos(r), -1.5f + sin(r), 1.5f + sin(r), -1.0f, 1.0f);
            m_Shader->Bind();
            m_Shader->SetUniformMat4f("u_MVP", mvp);

            m_LinesIndexBuffer->Bind(m_normalLinesIndices);
            m_LinesIndexBuffer->SetCount(n_normalLines * 2);
            m_VertexBuffer->Bind(normalLines);
            renderer.Draw(GL_LINES, *m_VAO, *m_LinesIndexBuffer, *m_Shader);
        }
        /* Draw acknowledgement lines while drawing */
        if (!acknowledgementLine.empty())
        {
            
            glm::mat4 model = glm::translate(glm::mat4(1.0f), m_translationA);
            glm::mat4 mvp = m_Proj * m_View * model;
            //proj = glm::ortho(-2.0f + cos(r), 2.0f + cos(r), -1.5f + sin(r), 1.5f + sin(r), -1.0f, 1.0f);
            m_Shader->Bind();
            m_Shader->SetUniformMat4f("u_MVP", mvp);

            m_LinesIndexBuffer->Bind({0, 1});
            m_LinesIndexBuffer->SetCount(2);
            m_VertexBuffer->Bind(acknowledgementLine);
            renderer.Draw(GL_LINES, *m_VAO, *m_LinesIndexBuffer, *m_Shader);
        }
    }

    void TestVectDraw::OnImGuiRender()
    {
        //ImGui::SliderFloat("Translation X", &xVD, 0.0f, 960.0f);
        //ImGui::SliderFloat("Translation Y", &yVD, 0.0f, 540.0f);
        if (ImGui::TreeNode("FILE MANAGEMENT:"))
        {
            ImGui::InputText("Filename", m_filename, 50);
            if (ImGui::Button("Save Map"))
            {
                if (m_filename != "")
                    SaveLines();
            }
            if (ImGui::Button("Open Map"))
            {
                if (m_filename != "")
                    LoadLines();
            }

            ImGui::TreePop();
        }
        if (ImGui::TreeNode("DRAWING PARAMETERS:"))
        {
            ImGui::SliderFloat4("Color/Wall dimensions", m_dimensions, 0.0f, 1.0f);
            ImGui::InputFloat("Sector Min Height", &m_heights[0]);
            ImGui::InputFloat("Sector Max Height", &m_heights[1]);
            ImGui::InputInt("Sector ID", &m_sectorID);
            ImGui::InputFloat("Sector Floor", &m_sectorFloor);
            ImGui::InputFloat("Sector Ceiling", &m_sectorCeiling);

            ImGui::TreePop();
        }
        if (ImGui::TreeNode("DRAWING MODES:"))
        {
            if (ImGui::Button("Clear vectomap"))
            {
                Clear();
            }
            ImGui::Checkbox("Create a new vertex when drawing?", &m_newVertex);

            ImGui::TreePop();
        }
        ImGui::Checkbox("Half Space Test (Front=True, Back=False)", &m_halfSpaceTest);
        ImGui::Text("This vecto-map will generate %i vertex", lines.size()*2);
        ImGui::Text("Application average %.3f ms/frame (%.1f FPS)", 1000.0f / ImGui::GetIO().Framerate, ImGui::GetIO().Framerate);
    }
}