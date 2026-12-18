#include "glad/glad.h"
#include "shader.hpp"
#include "stb_image.h"
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void process_input(GLFWwindow* window);
void mouse_callback(GLFWwindow* window, double xpos, double ypos);
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);


// --GLOBALS---
//
// size settings
const unsigned int SCR_WIDTH  { 800 };
const unsigned int SCR_HEIGHT { 600 };
// useful globals, texture mix and timing
float mix_amount    { 0.2f };
float delta_time    { 0.0f };
float last_frame    { 0.0f };
float current_frame { 0.0f };
// exists for the camera mov for process input
glm::vec3 camera_pos    = glm::vec3(0.0f, 0.0f, 3.0f);
glm::vec3 camera_front  = glm::vec3(0.0f, 0.0f, -1.0f);
glm::vec3 camera_up     = glm::vec3(0.0f, 1.0f, 0.0f);
// exists for the camera mouse input
// yaw is initialized to -90.0 degrees since a yaw of 0.0 results in a direction vector 
// pointing to the right so we initially rotate a bit to the left.float yaw { -90.0f };
bool  first_mouse   { true };
float yaw           { -90.0f };
float pitch         { 0.0f };
float last_x        { SCR_WIDTH / 2.0f };
float last_y        { SCR_HEIGHT / 2.0f };
float fov           { 45.0f };
//
// ---GLOBALS---

int main()
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "LEARN OPENGL", NULL, NULL);
    if (window == NULL)
    {
        std::cout << "Smt went wrong during window creation!" << '\n';
        glfwTerminate();
        return 1;
    }

    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetScrollCallback(window, scroll_callback);
    // To tell gflw to capture our mouse
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Smt went wrong during GLAD loading!" << '\n';
        glfwTerminate();
        return 1;
    }

    // ---CONFIGURE GLOBAL OPENGL STATE---
    //
    // it is recommended that viewport should be set up before the first draw so that 
    // your first frame will be in correct size;
    glViewport(0, 0, SCR_WIDTH, SCR_HEIGHT);
    glEnable(GL_DEPTH_TEST);
    //
    // ---CONFIGURE GLOBAL OPENGL STATE---

    Shader our_shader("../resources/shader.vs", "../resources/shader.fs");

    // the first three are x, y, z and the last two are texcoord.x and texcoord.y
    float vertices[] = {
    -0.5f, -0.5f, -0.5f,  0.0f, 0.0f,
     0.5f, -0.5f, -0.5f,  1.0f, 0.0f,
     0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
     0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
    -0.5f,  0.5f, -0.5f,  0.0f, 1.0f,
    -0.5f, -0.5f, -0.5f,  0.0f, 0.0f,

    -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
     0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
     0.5f,  0.5f,  0.5f,  1.0f, 1.0f,
     0.5f,  0.5f,  0.5f,  1.0f, 1.0f,
    -0.5f,  0.5f,  0.5f,  0.0f, 1.0f,
    -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,

    -0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
    -0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
    -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
    -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
    -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
    -0.5f,  0.5f,  0.5f,  1.0f, 0.0f,

     0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
     0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
     0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
     0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
     0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
     0.5f,  0.5f,  0.5f,  1.0f, 0.0f,

    -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
     0.5f, -0.5f, -0.5f,  1.0f, 1.0f,
     0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
     0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
    -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
    -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,

    -0.5f,  0.5f, -0.5f,  0.0f, 1.0f,
     0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
     0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
     0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
    -0.5f,  0.5f,  0.5f,  0.0f, 0.0f,
    -0.5f,  0.5f, -0.5f,  0.0f, 1.0f
    };

    // world space positions of our cubes
    glm::vec3 cube_positions[] = {
        glm::vec3( 0.0f,  0.0f,  0.0f),
        glm::vec3( 2.0f,  5.0f, -15.0f),
        glm::vec3(-1.5f, -2.2f, -2.5f),
        glm::vec3(-3.8f, -2.0f, -12.3f),
        glm::vec3( 2.4f, -0.4f, -3.5f),
        glm::vec3(-1.7f,  3.0f, -7.5f),
        glm::vec3( 1.3f, -2.0f, -2.5f),
        glm::vec3( 1.5f,  2.0f, -2.5f),
        glm::vec3( 1.5f,  0.2f, -1.5f),
        glm::vec3(-1.3f,  1.0f, -1.5f)
    };

    unsigned int VAO, VBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);

    // 2 layouts in vertex shader, so 2 times vertex attributes
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), (float*)vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 5, (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(float) * 5, (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    // You can unbind firstly VBO and then VAO. You should not unbind EBO while VAO is bound
    // because EBO is directly a part of VAO, so you ll lose EBO info inside VAO.
    // EBO does not have something like glVertexAttribPointer that we do for VBO.
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0); 

    // load and create texture
    unsigned int textures[2];
    // first arg is the number of texture object we want to create
    glGenTextures(2, &textures[0]);
    // we do not use activetexture here, we will call find uniform function later
    // we bind the first texture and set it up
    glBindTexture(GL_TEXTURE_2D, textures[0]);
    // set the texture wrapping parameters (GL_REPEAT is default)
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    // set the texture filtering parameters. remember we do not need mipmap for magnifying
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    // load image, create texture and generate mipmaps
    int width, height, nr_channels;
    // to correct the flip
    stbi_set_flip_vertically_on_load(true);  
    unsigned char* data = stbi_load("../resources/container.jpg", &width, &height, &nr_channels, 0);
    if (data)
    {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    }

    else
    {
        std::cout << "Failed to load texture!" << '\n';
        return 1;
    }

    stbi_image_free(data);

    // we do not use activetexture here, we will call find uniform function later
    // we bind the first texture and set it up
    glBindTexture(GL_TEXTURE_2D, textures[1]);
    // set the texture wrapping parameters (GL_REPEAT is default)
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    // set the texture filtering parameters. remember we do not need mipmap for magnifying
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    data = stbi_load("../resources/awesomeface.png", &width, &height, &nr_channels, 0);
    if (data)
    {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    }

    else
    {
        std::cout << "Failed to load texture!" << '\n';
        return 1;
    }

    stbi_image_free(data);
    glBindTexture(GL_TEXTURE_2D, 0);

    // ---SET UNIFORMS---
    //
    // you gotta use the shader program to set uniforms
    our_shader.use();
    // either set it manually like so:
    glUniform1i(glGetUniformLocation(our_shader.get_program_id(), "a_texture1"), 0);
    // or set it via the texture class
    our_shader.set("a_texture2", 1);
    // for the exercise, to control the mixture amount. initial value.
    our_shader.set("mix_amount", mix_amount);
    //
    // ---SET UNIFORMS---

    // ---RENDER LOOP---
    //
    while (!glfwWindowShouldClose(window))
    {
        // timing calculation
        // ------------------
        current_frame   = static_cast<float>(glfwGetTime());
        delta_time      = current_frame - last_frame;
        last_frame      = current_frame;

        // input
        // -----
        process_input(window);

        // render
        // ------
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // program use. you can bind textures without this anyways
        // -----------
        our_shader.use();

        // texture
        // -------
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, textures[0]);
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, textures[1]);

        // uniform mixture amount
        // ----------------------
        our_shader.set("mix_amount", mix_amount);

        // camera/view transformation
        // --------------------------
        // pass projection matrix to shader (note that in this case it could change every frame)
        glm::mat4 projection = glm::perspective(glm::radians(fov), (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.1f, 50.0f);
        our_shader.set("projection", 1, GL_FALSE, &projection[0][0]);
        /*
        make sure to initialize matrix to identity matrix first
        lookat function requires 3 params
        - camera position vec3 (not the scene position)
        - target position vec3 (this is not direction vector!, direction vector: targetpos - camerapos)
        - vector that represents the up vector in world space vec3
            (the up vector we used for calculating the right vector) */
        glm::mat4 view = glm::lookAt(camera_pos, camera_pos + camera_front, camera_up);
        our_shader.set("view", 1, GL_FALSE, &view[0][0]);

        // render boxes
        // ------------
        glBindVertexArray(VAO);
        for (unsigned int i = 0; i < 10; i++)
        {
            // model order, SRT
            // ----------------
            float angle = 20.0f * i;
            glm::mat4 model = glm::mat4(1.0f);
            model = glm::translate(model, cube_positions[i]);
            model = glm::rotate(model, glm::radians(angle), glm::vec3(1.0f, 0.3f, 0.5f));
            model = glm::scale(model, glm::vec3(1.0f));
            our_shader.set("model", 1, GL_FALSE, &model[0][0]);
            glDrawArrays(GL_TRIANGLES, 0, 36);
        }

        // unbind
        // ------
        glBindTexture(GL_TEXTURE_2D, 0);
        glBindVertexArray(0);
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    //
    // ---RENDER LOOP---

    // ---CLEAN---
    //
    glDeleteTextures(2, &textures[0]);
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteProgram(our_shader.get_program_id());
    glfwTerminate();
    //
    // ---CLEAN---

    return 0;
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}

void process_input(GLFWwindow* window)
{
    // ---UTILITIES---
    //
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
    glfwSetWindowShouldClose(window, true);
    //
    // ---UTILITIES---

    // ---CAMERA MOVEMENT---
    //
    const float camera_speed { 2.5f * delta_time };
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        camera_pos += camera_speed * camera_front;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        camera_pos -= camera_speed * camera_front;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        camera_pos -= glm::normalize(glm::cross(camera_front, camera_up)) * camera_speed;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        camera_pos += glm::normalize(glm::cross(camera_front, camera_up)) * camera_speed;
    //
    // ---CAMERA MOVEMENT---

    // ---FILL OR LINE---
    //
    if (glfwGetKey(window, GLFW_KEY_L) == GLFW_PRESS)
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    if (glfwGetKey(window, GLFW_KEY_P) == GLFW_PRESS)
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    //
    // ---FILL OR LINE---

    // ---MIXTURE TEXTURES---
    //
    const float mix_speed { 0.5f * delta_time };
    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
        mix_amount = glm::clamp(mix_amount + mix_speed, 0.0f, 1.0f);
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
        mix_amount = glm::clamp(mix_amount - mix_speed, 0.0f, 1.0f);
    //
    // ---MIXTURE TEXTURES---
}

void mouse_callback(GLFWwindow* window, double xpos_in, double ypos_in)
{
    float xpos = static_cast<float>(xpos_in);
    float ypos = static_cast<float>(ypos_in);

    if (first_mouse)
    {
        last_x = xpos;
        last_y = ypos;
        first_mouse = false;
    }

    float xoffset = xpos - last_x;
    float yoffset = last_y - ypos; // reversed since y-coordinates go from bottom to top

    last_x = xpos;
    last_y = ypos;

    float sensitivity = 0.1f; // change this value to your liking
    xoffset *= sensitivity;
    yoffset *= sensitivity;

    yaw += xoffset;
    pitch += yoffset;

    // make sure that when pitch is out of bounds, screen doesn't get flipped
    if (pitch > 89.0f)
    {
        pitch = 89.0f;
    }
        
    if (pitch < -89.0f)
    {
        pitch = -89.0f;
    }

    glm::vec3 front;
    front.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    front.y = sin(glm::radians(pitch));
    front.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
    camera_front = glm::normalize(front);
}

void scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
    fov -= (float)yoffset;
    
    if (fov < 1.0f)
    {
        fov = 1.0f;
    }

    if (fov > 45.0f)
    {
        fov = 45.0f;
    }
}