#include "backends/imgui_impl_glfw.h"
#include "backends/imgui_impl_opengl3.h"
#include "imgui.h"
#include <iostream>
#include <stdio.h>
#include <vector>

#define GL_SILENCE_DEPRECATION
#include <GLFW/glfw3.h> // Will drag system OpenGL headers

#include "bodies.h"
#include "pixel_canvas.h"

#define CANVAS_WIDTH 2000
#define CANVAS_HEIGHT 2000

static void glfw_error_callback(int error, const char *description) {
  fprintf(stderr, "GLFW Error %d: %s\n", error, description);
}

int main(int, char **) {
  glfwSetErrorCallback(glfw_error_callback);
  if (!glfwInit())
    return 1;

  // GL 3.0 + GLSL 130
  const char *glsl_version = "#version 130";
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);

  // Create window with graphics context
  GLFWwindow *window =
      glfwCreateWindow(3840, 2160, "ImGui Test Window", NULL, NULL);
  if (window == NULL)
    return 1;
  glfwMakeContextCurrent(window);
  glfwSwapInterval(0); // Enable vsync

  // Setup Dear ImGui context
  IMGUI_CHECKVERSION();
  ImGui::CreateContext();
  ImGuiIO &io = ImGui::GetIO();
  (void)io;
  io.ConfigFlags |=
      ImGuiConfigFlags_NavEnableKeyboard;           // Enable Keyboard Controls
  io.ConfigFlags |= ImGuiConfigFlags_DockingEnable; // Enable Docking

  // Setup Dear ImGui style
  ImGui::StyleColorsDark();

  // Zoom in: Scale font and widgets
  io.FontGlobalScale = 2.0f;
  ImGui::GetStyle().ScaleAllSizes(4.0f);

  // Setup Platform/Renderer backends
  ImGui_ImplGlfw_InitForOpenGL(window, true);
  ImGui_ImplOpenGL3_Init(glsl_version);

  std::vector<Body> bodies = initBodies(1000);

  float zoom = 0.5f;
  bool scaleBodies = true;
  int stepsPerFrame = 1; // Physics steps per render frame

  int count = 0;
  // Main loop
  while (!glfwWindowShouldClose(window)) {

    // count++;
    // if (count > 4) {
    //   break;
    // }

    // Run physics simulation multiple times per frame for faster simulation
    for (int step = 0; step < stepsPerFrame; ++step) {
      calculateMovements(bodies);
    }
    // checkCollisions -> merge bodies if necessary
    // camera()

    glfwPollEvents();

    // Start the Dear ImGui frame
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    // // 1. Show a simple window
    {
      static float f = 0.0f;
      static int counter = 0;

      ImGui::Begin("Test Window"); // Create a window called "Test Window"

      ImGui::SliderFloat("Zoom", &zoom, 0.000001f, 1.0f);
      ImGui::Checkbox("Scale Bodies", &scaleBodies);
      ImGui::SliderInt("Physics Steps/Frame", &stepsPerFrame, 1, 500);

      ImGui::End();
    }

    // 2. Canvas Window (Fullscreen, Texture-based)
    {

      static PixelCanvas canvas;
      static bool initialized = false;
      static ImVec2 last_mouse_pos_canvas = ImVec2(-1, -1);

      // Initialize on first run
      if (!initialized) {
        // Determine a reasonable initial size (e.g., specific or desktop size)
        // For now, let's pick a fixed large size
        canvas.Init(CANVAS_WIDTH, CANVAS_HEIGHT);
        initialized = true;
      }

      // Set window to fullscreen
      const ImGuiViewport *viewport = ImGui::GetMainViewport();
      ImGui::SetNextWindowPos(viewport->WorkPos);
      ImGui::SetNextWindowSize(viewport->WorkSize);
      ImGui::SetNextWindowViewport(viewport->ID);

      ImGuiWindowFlags window_flags =
          ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove |
          ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoBringToFrontOnFocus |
          ImGuiWindowFlags_NoNavFocus;

      ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
      ImGui::Begin("Canvas", NULL, window_flags);
      ImGui::PopStyleVar();

      // Display texture
      ImGui::Image((void *)(intptr_t)canvas.textureId,
                   ImVec2((float)canvas.width, (float)canvas.height));

      // Input handling
      // We need to map screen mouse coordinates to texture coordinates if the
      // image is scaled/offset Since we are forcing 1:1 mapping (mostly) and
      // 0,0 padding, GetCursorScreenPos should be top-left of window (viewport
      // pos) But let's be robust
      ImVec2 image_min = ImGui::GetItemRectMin();
      ImVec2 mouse_pos_screen = io.MousePos;
      ImVec2 mouse_pos_canvas = ImVec2(mouse_pos_screen.x - image_min.x,
                                       mouse_pos_screen.y - image_min.y);

      bool is_hovered = ImGui::IsItemHovered();
      bool is_mouse_down = ImGui::IsMouseDown(ImGuiMouseButton_Left);

      canvas.Clear(IM_COL32(0, 0, 0, 255));

      drawBodies(bodies, canvas, zoom, scaleBodies);
      canvas.UpdateTexture();

      if (is_hovered && is_mouse_down) {
        if (last_mouse_pos_canvas.x != -1) {
          canvas.DrawLine((int)last_mouse_pos_canvas.x,
                          (int)last_mouse_pos_canvas.y, (int)mouse_pos_canvas.x,
                          (int)mouse_pos_canvas.y,
                          IM_COL32(255, 255, 255, 255));
        } else {
          canvas.SetPixel((int)mouse_pos_canvas.x, (int)mouse_pos_canvas.y,
                          IM_COL32(255, 255, 255, 255));
        }
        last_mouse_pos_canvas = mouse_pos_canvas;

        // IMPORTANT: In a real app, you might want to call UpdateTexture() once
        // per frame at most, not per pixel/line if possible. But for
        // interactivity, updating here is fine for simple drawing.
        canvas.UpdateTexture();
      } else if (!is_mouse_down) {
        last_mouse_pos_canvas = ImVec2(-1, -1);
      }

      if (is_hovered && ImGui::IsMouseClicked(ImGuiMouseButton_Right)) {
        canvas.DrawCircle((int)mouse_pos_canvas.x, (int)mouse_pos_canvas.y, 30,
                          IM_COL32(0, 255, 255, 255));
        canvas.UpdateTexture();
      }

      // Just a little hint text overlay
      ImGui::SetCursorPos(ImVec2(10, 10));
      // ImGui::TextColored(ImVec4(1, 1, 0, 1),
      //                    "Canvas Mode (Fullscreen) - Draw with Left Mouse");
      ImGui::TextColored(ImVec4(1, 1, 0, 1),
                         "Application average %.3f ms/frame (%.1f FPS)",
                         1000.0f / io.Framerate, io.Framerate);

      ImGui::End();
    }

    // Rendering
    ImGui::Render();
    int display_w, display_h;
    glfwGetFramebufferSize(window, &display_w, &display_h);
    glViewport(0, 0, display_w, display_h);
    glClearColor(0.45f, 0.55f, 0.60f, 1.00f);
    glClear(GL_COLOR_BUFFER_BIT);
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

    glfwSwapBuffers(window);
  }

  // Cleanup
  ImGui_ImplOpenGL3_Shutdown();
  ImGui_ImplGlfw_Shutdown();
  ImGui::DestroyContext();

  glfwDestroyWindow(window);
  glfwTerminate();

  return 0;
}
