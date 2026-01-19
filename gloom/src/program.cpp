// Local headers
#include "program.hpp"
#include "timer_util.h"
#include "gloom/gloom.hpp"
#include "gloom/shader.hpp"
#include "gloom/camera.hpp"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>
#include <filesystem>
#include <opencv2/opencv.hpp>
#include <thread>

#define STB_IMAGE_IMPLEMENTATION

#include "stb_image.h"

using namespace std;
using namespace cv;

// settings
const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;

// camera
Camera camera(glm::vec3(0.0f, 0.0f, 3.0f));
float lastX = (float) SCR_WIDTH / 2.0;
float lastY = (float) SCR_HEIGHT / 2.0;
bool firstMouse = true;

// timing
float deltaTime = 0.0f;
float lastFrame = 0.0f;


void processInput(GLFWwindow *window);

void framebuffer_size_callback(GLFWwindow *window, int width, int height);

void mouse_callback(GLFWwindow *window, double xPosIn, double yPosIn);

void scroll_callback(GLFWwindow *window, double xOffset, double yOffset);

unsigned int loadCubeMap(filesystem::path faces[6]);

pair<Mat, Mat> loadXYMappingTables(filesystem::path &&mappingTableDir);

Mat fisheyeImagesPreprocessing(Mat &imgL, Mat &imgR, int headRowsL, int tailRowsL, int headRowsR, int tailRowsR,
                               int startingColL, int startingColR, Size newSize);

void runProgram(GLFWwindow *window, filesystem::path &shaderDir) {
    glEnable(GL_DEPTH_TEST);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetScrollCallback(window, scroll_callback);
    // tell GLFW to capture our mouse
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    // Configure miscellaneous OpenGL settings
    glEnable(GL_CULL_FACE);

    // =============================== Set up the shaders ===============================
    if (!exists(shaderDir))
        cerr << "Invalid shader path. Please correctly set \"shaderDir\"." << endl;
    // equirectangular to cube map
    filesystem::path vertPath = shaderDir / "ERP2CubeMap.vert";
    filesystem::path fragPath = shaderDir / "ERP2CubeMap.frag";
    Shader ERP2CubeMapShader(vertPath, fragPath);
    // skybox
    vertPath = shaderDir / "skybox.vert";
    fragPath = shaderDir / "skybox.frag";
    Shader skyboxShader(vertPath, fragPath);

    // ==================================== Vertices =====================================
    // skybox
    float skyboxVertices[] = {
            // positions
            -1.0f, 1.0f, -1.0f,
            -1.0f, -1.0f, -1.0f,
            1.0f, -1.0f, -1.0f,
            1.0f, -1.0f, -1.0f,
            1.0f, 1.0f, -1.0f,
            -1.0f, 1.0f, -1.0f,

            -1.0f, -1.0f, 1.0f,
            -1.0f, -1.0f, -1.0f,
            -1.0f, 1.0f, -1.0f,
            -1.0f, 1.0f, -1.0f,
            -1.0f, 1.0f, 1.0f,
            -1.0f, -1.0f, 1.0f,

            1.0f, -1.0f, -1.0f,
            1.0f, -1.0f, 1.0f,
            1.0f, 1.0f, 1.0f,
            1.0f, 1.0f, 1.0f,
            1.0f, 1.0f, -1.0f,
            1.0f, -1.0f, -1.0f,

            -1.0f, -1.0f, 1.0f,
            -1.0f, 1.0f, 1.0f,
            1.0f, 1.0f, 1.0f,
            1.0f, 1.0f, 1.0f,
            1.0f, -1.0f, 1.0f,
            -1.0f, -1.0f, 1.0f,

            -1.0f, 1.0f, -1.0f,
            1.0f, 1.0f, -1.0f,
            1.0f, 1.0f, 1.0f,
            1.0f, 1.0f, 1.0f,
            -1.0f, 1.0f, 1.0f,
            -1.0f, 1.0f, -1.0f,

            -1.0f, -1.0f, -1.0f,
            -1.0f, -1.0f, 1.0f,
            1.0f, -1.0f, -1.0f,
            1.0f, -1.0f, -1.0f,
            -1.0f, -1.0f, 1.0f,
            1.0f, -1.0f, 1.0f
    };
    GLuint skyboxVAO, skyboxVBO;
    glGenVertexArrays(1, &skyboxVAO);
    glGenBuffers(1, &skyboxVBO);
    glBindVertexArray(skyboxVAO);
    glBindBuffer(GL_ARRAY_BUFFER, skyboxVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(skyboxVertices), &skyboxVertices, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void *) 0);

    // =============================== Load Textures & Set Uniforms ==================================
    // Load ERP image using stbi_load
//    stbi_set_flip_vertically_on_load(true);
//    int width, height, nrComponents;
//    unsigned char *data = stbi_load(imgPath.c_str(), &width, &height, &nrComponents, 0);
//
//    if (data) {
//        glGenTextures(1, &ERP_TextureID);
//        glActiveTexture(GL_TEXTURE0);
//        glBindTexture(GL_TEXTURE_2D, ERP_TextureID);
//
//        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
//        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
//        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
//        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
//        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
//
//        stbi_image_free(data);
//    } else
//        std::cout << "Failed to load the image." << std::endl;

    // Load skybox images
//    filesystem::path skyboxDir("/home/lead/Documents/Code/C++/OpenGL/Skybox/data/cubemap_example");
//    filesystem::path faceNames[6]{"right", "left", "top", "bottom", "front", "back"};
//    for (auto &a: faceNames)
//        a = skyboxDir / a.replace_extension("jpg");
//    loadCubeMap(faceNames);

    // ================================================ Rendering Loop =================================================
    VideoCapture stream1(0);
    VideoCapture stream2(2);
    if (!stream1.isOpened())
        cout << "Cannot open camera 1";
    if (!stream2.isOpened())
        cout << "Cannot open camera 2";
    stream1.set(CAP_PROP_FRAME_WIDTH, 1280);
    stream1.set(CAP_PROP_FRAME_HEIGHT, 720);
    stream2.set(CAP_PROP_FRAME_WIDTH, 1280);
    stream2.set(CAP_PROP_FRAME_HEIGHT, 720);
    int targetFPS{24};
    pair<Mat, Mat> mappingTables = loadXYMappingTables("../..");
    INIT_TIMER
    START_TIMER
    while (!glfwWindowShouldClose(window)) {
        // per-frame time logic
        auto currentFrame = static_cast<float>(glfwGetTime());
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;
        double waitTime_ns = 1e9 * (1.0 / targetFPS - deltaTime);
        this_thread::sleep_for(std::chrono::nanoseconds(int64_t(waitTime_ns)));
        cout << 1 / deltaTime << " fps" << endl;

        // input
        processInput(window);
        // render
        glClearColor(0.1f, 0.5f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // skybox
        skyboxShader.use();
        skyboxShader.setInt("skybox", 1);
        glm::mat4 model = glm::mat4(1.0f);
        glm::mat4 view = glm::mat4(glm::mat3(camera.GetViewMatrix()));
        glm::mat4 projection = glm::perspective(glm::radians(camera.Zoom), (float) SCR_WIDTH / (float) SCR_HEIGHT, 0.1f,
                                                100.0f);
        skyboxShader.setMat4("view", view);
        skyboxShader.setMat4("projection", projection);

        // -------------------- Load image and set uniform ---------------------
        // Case 1: Run example video data
//        filesystem::path imgDir("/home/lead/Documents/Code/C++/dualfisheyeequirectangular/dualFisheye");
//        filesystem::path imgPath = imgDir / to_string(frameNumber++);
//        imgPath.replace_extension("jpg");
//        if (imgNumber >= 958)
//            break;
        // Case 2: Run example image data
//        filesystem::path imgPath("/home/lead/Documents/Code/C++/OpenGL/Skybox/data/test1/source.jpg");
//        Mat img = imread(imgPath);
        // Case 3: Run real-time data
//        filesystem::path imgDir("/home/lead/Documents/Code/C++/OpenGL/Skybox/data/test1");
//        Mat imgL = imread(imgDir / "L.jpg"), imgR = imread(imgDir / "R.jpg");
        Mat imgL, imgR;
        stream1.read(imgL);
        stream2.read(imgR);
        // 1920*1080
//        Mat img = fisheyeImagesPreprocessing(imgL, imgR, 0, 116, 116, 0,
//                                             393, 357, Size(960, 960));
        //1280*720
        Mat img = fisheyeImagesPreprocessing(imgL, imgR, 0, 77, 77, 0,
                                             262, 238, Size(960, 960));
        GLuint ERP_TextureID;
        if (!img.empty()) {
            flip(img, img, 0); // upside down
            remap(img, img, mappingTables.first, mappingTables.second, INTER_NEAREST);
            glGenTextures(1, &ERP_TextureID);
            glActiveTexture(GL_TEXTURE0);
            glBindTexture(GL_TEXTURE_2D, ERP_TextureID);

            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, img.cols, img.rows, 0, GL_BGR, GL_UNSIGNED_BYTE, img.ptr());
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        } else
            std::cout << "Failed to load the image." << std::endl;
        ERP2CubeMapShader.use();
        ERP2CubeMapShader.setInt("equirectangularMap", 0);
        ERP2CubeMapShader.setMat4("view", view);
        ERP2CubeMapShader.setMat4("projection", projection);

        // frame buffer
//        unsigned int captureFBO, captureRBO;
//        glGenFramebuffers(1, &captureFBO);
//        glGenRenderbuffers(1, &captureRBO);
//
//        glBindFramebuffer(GL_FRAMEBUFFER, captureFBO);
//        glBindRenderbuffer(GL_RENDERBUFFER, captureRBO);
//        glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, windowWidth, windowHeight);
//        glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, captureRBO);
//
//        unsigned int envCubeMap;
//        glGenTextures(1, &envCubeMap);
//        glBindTexture(GL_TEXTURE_CUBE_MAP, envCubeMap);
//        //  pre-allocating memory for each of its 6 faces
//        for (unsigned int i = 0; i < 6; ++i)
//            glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, GL_RGB, windowWidth, windowHeight, 0, GL_RGB,
//                         GL_UNSIGNED_BYTE, nullptr);
//        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
//        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
//        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
//        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
//        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        // draw skybox
        glDepthFunc(
                GL_LEQUAL);  // change depth function so depth test passes when values are equal to depth buffer's content
        glBindVertexArray(skyboxVAO);
        glDrawArrays(GL_TRIANGLES, 0, 36);
        glBindVertexArray(0);
        glDepthFunc(GL_LESS); // set depth function back to default
        // glfw: swap buffers and poll IO events (keys pressed/released, mouse moved etc.)
        // -------------------------------------------------------------------------------
        glfwSwapBuffers(window);
        glfwPollEvents();
        glDeleteTextures(1, &ERP_TextureID);
    }
    STOP_TIMER("Rendering Loop")
}


unsigned int loadCubeMap(filesystem::path faces[6]) {
    unsigned int textureID;
    glGenTextures(1, &textureID);
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_CUBE_MAP, textureID);

    int width, height, nrChannels;
    for (unsigned int i = 0; i < 6; i++) {
        stbi_set_flip_vertically_on_load(false);
        unsigned char *data = stbi_load(faces[i].c_str(), &width, &height, &nrChannels, 0);
        if (data) {
            glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE,
                         data);
            stbi_image_free(data);
        } else {
            std::cout << "Cubemap texture failed to load at path: " << faces[i] << std::endl;
            stbi_image_free(data);
        }
    }
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

    return textureID;
}

// process all input: query GLFW whether relevant keys are pressed/released this frame and react accordingly
// ---------------------------------------------------------------------------------------------------------
void processInput(GLFWwindow *window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        camera.ProcessKeyboard(FORWARD, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        camera.ProcessKeyboard(BACKWARD, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        camera.ProcessKeyboard(LEFT, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        camera.ProcessKeyboard(RIGHT, deltaTime);
}


void handleKeyboardInput(GLFWwindow *window) {
    // Use escape key for terminating the GLFW window
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, GL_TRUE);
    }
}


// glfw: whenever the window size changed (by OS or user resize) this callback function executes
// ---------------------------------------------------------------------------------------------
void framebuffer_size_callback(GLFWwindow *window, int width, int height) {
    // make sure the viewport matches the new window dimensions; note that width and
    // height will be significantly larger than specified on retina displays.
    glViewport(0, 0, width, height);
}

// glfw: whenever the mouse moves, this callback is called
// -------------------------------------------------------
void mouse_callback(GLFWwindow *window, double xPosIn, double yPosIn) {
    auto xPos = static_cast<float>(xPosIn);
    auto yPos = static_cast<float>(yPosIn);
    if (firstMouse) {
        lastX = xPos;
        lastY = yPos;
        firstMouse = false;
    }

    float xOffset = xPos - lastX;
    float yOffset = lastY - yPos; // reversed since y-coordinates go from bottom to top

    lastX = xPos;
    lastY = yPos;

    camera.ProcessMouseMovement(xOffset, yOffset);
}

// glfw: whenever the mouse scroll wheel scrolls, this callback is called
// ----------------------------------------------------------------------
void scroll_callback(GLFWwindow *window, double xOffset, double yOffset) {
    camera.ProcessMouseScroll(static_cast<float>(yOffset));
}