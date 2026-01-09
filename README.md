# vectomap

I created **vectomap** in order to make my life easier when I create 3D environments for my OpenGL graphics engine.

I took inspiration on the map editor of **DOOM** and it works in a similar but more reduced and simple way.

---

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

## Project generation:

You should have installed **VisualStudio2022**
You should follow these steps to properly generate and execute this piece of software:

1. Install **premake-5.0.0-beta7** from the official github: https://github.com/premake/premake-core
2. Copy & paste the *premake5.exe* inside the following directory:
``` cmd
vendor/bin/premake
```
3. Double-click on the *GenerateProjects.bat* of the root folder. This will execute the *premake5.lua* that will generate the projects and solution.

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
### Controls:
- **Draw Lines:** You can draw a line by *right_clicking* on the screen. It will appear a new *guide line*, starting from the nearest point that you have clicked and ending to the mouse position. If you click a new position (a new point) you will create a line. This line shows its *normal line*, necessary for things like collision detection or lightning.
- **Delete Lines:** You can delete the last line by pressing *Shift*.
### File management:
- **Save Map:** *Fill the Input box* to give your map a name (ended with .txt). This will save your map as a .txt inside "vectomap/res".
- **Load Map:** *Fill the Input box* with the name of the map that you want to open (ended with .txt and existing inside "vectomap/res"). This will delete the current map and load the map from the Input box.
### Drawing parameters:
Some of these parameters make sense only if vectomap is used with a interpreter.
You can change the color of your lines by setting different values for the *Color/Wall dimension sliders*.
### Drawing modes:
- **Clear vectomap:** Deletes all the lines of the map.
- **Create a new vertex when drawing?:** If true, this makes that vectomap saves a vertex for every initial or ending point of a line. If false, vectomap will has a little optimisation by not creating a new vertex if there ealready exists one on the same position.
### More Features (this can change, because of maybe a want to aim different things with vectomap):
- **Half Space Test:** this is a collision detector, made using a BSP. If you are in front of all the normal lines of the map, the checkbox turns on, otherwise false.

## How to add/change features/parameters on _vectomap_?:
- You can add new control variables at the end of "TestVectDraw.h" and make them dynamic by adding ImGui code at the end of "TestVectDraw.cpp", inside "OnImGuiRender()".
- You can change the parameters that are saved in a vertex by setting them in "TestVectDraw.cpp", inside the "DrawLine" function. Make sure that you also change the map saving (SaveLines()) and the map opening (LoadLines()).
- Feel free to add new things and improve vectomap!
---

## Credits and References:
- The Cherno OpenGL youtube series: https://www.youtube.com/watch?v=W3gAzLwfIP0&list=PLlrATfBNZ98foTJPJ_Ev03o2oq3-GGOS2 (Basic OpenGL knowledge and "engine").
- Learn OpenGL: https://learnopengl.com/ (Better understanding of what is possible with OpenGL).
- Wikipedia, Binary space partitioning: https://en.wikipedia.org/wiki/Binary_space_partitioning (BSP understanding).
- Miguel Casillas, Half Space Test: https://www.miguelcasillas.com/?p=43 (Half Space Test understanding).
