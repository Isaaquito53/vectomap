# vectomap

I created **vectomap** in order to make my life easier when I create 3D environments for my OpenGL graphics engine.

I took inspiration on the map editor of **DOOM** and it works in a similar but more reduced and simple way.

---

## Project generation:

You should have installed **VisualStudio2022**
You should follow these steps to properly generate and execute this piece of software:

1. Install **premake-5.0.0-beta7** from the official github: https://github.com/premake/premake-core
2. Copy & paste the *premake5.exe* inside the following directory:
``` cmd
vendor/bin/premake
```
3. Double-click on the *GenerateProjects.bat* of the root folder. This will execute the *premake5.lua* that will generate the projects and solution.

## External libraries:

This project uses some external libraries:
1. GLFW 3.4 (https://www.glfw.org/):
    - Copy the following files in **"Core/include/GLFW"**: *glfw3.h* and *glfw3native.h*.
    - Copy the following files in **"Core/lib/GLFW/lib-vc2022"**: *glfw3.lib* and *glfw3_mt.lib*
2. GLEW 2.1.0 (https://glew.sourceforge.net/):
    - Copy the following files in **"Core/include/GL"**: *eglew.h*, *glew.h*, *glxew.h* and *wglew.h*.
    - Copy the following files in **"Core/lib/GL/Win32"**: *glew32.lib* and *glew32s.lib*
3. GLM last version (https://github.com/g-truc/glm):
    Copy all the content inside **"Core/src/vendor/glm"**
4. ImGUI 1.60 (https://github.com/ocornut/imgui):
    Copy all the content except the main inside **"Core/src/vendor/imgui"**

## _vectomap_ Execution:

Onec you have generated the projects and solution, you can follow the next steps:

1. Double-click on the new *vectomap.sln* to open the solution of vectomap.
2. Define _vectomap_ as **starting project**, by right-clicking on the **_vectomap_ project**.
3. You will need to **compile twice the _vectomap_ project**.
4. Click on the **VisualStudio Debug** button.
5. You will see that a new GLFW window is opened. This window show an ImGui interface with a test button.
6. Click the button and enjoy **vectomap**!

---

## How to use _vectomap_?:

---

## Credits and References:
