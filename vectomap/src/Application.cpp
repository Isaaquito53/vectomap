#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include <iostream>
#include <fstream>
#include <string>
#include <sstream>

#include "Renderer.h"

#include "VertexBuffer.h"
#include "VertexBufferLayout.h"
#include "IndexBuffer.h"
#include "VertexArray.h"
#include "Shader.h"
#include "Texture.h"

#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"

#include "imgui/imgui.h"
#include "imgui/imgui_impl_glfw_gl3.h"

#include "app_tests/TestVectDraw.h"
#include <string>

std::vector<std::string> recursiveSearch(std::string numbers)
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
    if (i != 1)
    {
        std::vector<std::string> next_nums = recursiveSearch(numbers.erase(0, i));
        for (std::string next_num : next_nums)
            nums.push_back(next_num);
    }

    return nums;
}

int main(void)
{
    std::vector<std::string> nums = recursiveSearch("5 4 3 2 1");
    for (int i = 0; i < nums.size(); i++)
        std::cout << nums[i] << std::endl;

    GLFWwindow* window;
    float delta, lastFrame = 0.0f, currentFrame = 0.0f;

    /* Initialize GLFW context */
    if (!glfwInit())
        return -1;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    /* Create a windowed mode window and its OpenGL context */
    window = glfwCreateWindow(960, 540, "Hello World", NULL, NULL);
    if (!window)
    {
        glfwTerminate();
        return -1;
    }

    /* Make the window's context current */
    glfwMakeContextCurrent(window);

    glfwSwapInterval(1);

    if (glewInit() != GLEW_OK)
        std::cout << "Error!" << std::endl;

    std::cout << glGetString(GL_VERSION) << std::endl;

    {
        /* Enagle OpenGL flags and settings */
        GLCall(glEnable(GL_BLEND));
        GLCall(glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA));

        /* Create the ImGui context */
        ImGui::CreateContext();
        ImGui_ImplGlfwGL3_Init(window, true);
        ImGui::StyleColorsDark();

        /* Create the renderer */
        Renderer renderer;

        /* Set up the main menu */
        test::Test* currentTest = nullptr;
        test::TestMenu* testMenu = new test::TestMenu(currentTest);
        currentTest = testMenu;

        /* Register all the tests */
        testMenu->RegisterTest<test::TestVectDraw>("Vectorial Drawing");

        while (!glfwWindowShouldClose(window))
        {
            /* Set window properties with GLFW and ImGui*/
            int width, height;
            glfwGetWindowSize(window, &width, &height);
            GLCall(glViewport(0, 0, width, height));

            GLCall(glClearColor(0.2f, 0.5f, 0.6f, 1.0f));
            renderer.Clear();

            ImGui_ImplGlfwGL3_NewFrame();
            if (currentTest)
            {
                /* Delta time compute */
                currentFrame = glfwGetTime();
                delta = currentFrame - lastFrame;
                lastFrame = currentFrame;
                /* Test functions */
                currentTest->OnWindowUpdate(width, height);
                currentTest->OnUpdate(delta);
                currentTest->OnRender();
                ImGui::Begin("Test");
                if (currentTest != testMenu && ImGui::Button("<-"))
                {
                    delete currentTest;
                    currentTest = testMenu;
                }
                currentTest->OnImGuiRender();
                ImGui::End();
            }
            ImGui::Render();
            ImGui_ImplGlfwGL3_RenderDrawData(ImGui::GetDrawData());

            glfwSwapBuffers(window);

            currentTest->OnPickingObjects(width, height);

            glfwPollEvents();
        }
        delete currentTest;
        if (currentTest != testMenu)
            delete testMenu;
    }

    ImGui_ImplGlfwGL3_Shutdown();
    ImGui::DestroyContext();
    glfwTerminate();
    return 0;
}