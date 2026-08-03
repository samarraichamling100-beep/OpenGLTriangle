#include <iostream>
#include "glad/glad.h"
#include "GLFW/glfw3.h"

int ErrorCall(){
    std::cout << "Error Has occured" << std::endl;
    glfwTerminate();
    return -1;
}

int main (){
    glfwInit();
    //if not Setup GLFW properly
    if(!glfwInit()){
        ErrorCall();
    }
    //GLAD Loader

    const int ScreenWidth = 800;
    const int ScreenHeight = 800;
    const char * Title = "SquareLoader";

    GLFWwindow * window = glfwCreateWindow(ScreenWidth,ScreenHeight,Title,NULL,NULL);

    glfwMakeContextCurrent(window);

    if(!gladLoadGLLoader(GLADloadproc(glfwGetProcAddress))){
        ErrorCall();
    }
    //The Source Code For the GPU
    const char * SquareVertexShaderSource = 
    "#version 330 core\n"
    "layout (location = 0) in vec4 apos ;\n"
    "void main ()\n"
    "{\n"
    "   gl_Position = apos;\n"
    "}\n";
    //The Source Code For the GPU
    const char * SquareFragmentShaderSource =
    "#version 330 core \n"
    "out vec4 FragColor;\n"
    "void main (){\n"
    "\n"
    "   FragColor = vec4(0.2,0.3,0.3,1);\n"
    "\n"
    "}\n";

    float vertices[]=
    {
        -0.5f, -0.5f,0.0f,
        0.5f,0.5f,0.0f,
        0.5f,-0.5f,0.0f,

        -0.5f,0.5f,0.0f,
        0.0f,0.5f,0.0f,
        -0.5,-0.5,0.0f
    };
    unsigned int VBO,VAO;

    //Giving The VAO RANDOM SEED FOR THE USAGE
    glGenVertexArrays(1,&VAO);
    //Generating AN EMPTY BUFFER INSIDE VBO
    glGenBuffers(1,&VBO);
    //Gives that Id VAlue to An Buffer Type Function
    glBindVertexArray(VAO);
    //Note VAO is emoty right now
    //We want the Id for GL_ARRAY_BUFFER SO WE BINDED VAO EARLER
    glBindBuffer(GL_ARRAY_BUFFER,VBO);
    // WE GIVE THE ID OF THE BUFFER TO GL_ARRAY_BUFFER
    glBufferData(
        GL_ARRAY_BUFFER,
        sizeof(vertices),
        vertices,
        GL_STATIC_DRAW
    );
    //Helps to give the value to the graphics card
    glVertexAttribPointer(
        0,
        3,
        GL_FLOAT,GL_FALSE,
        3*sizeof(float),
        (void*)0
    );
    //Sents the Information necessary for the GPU to understand the type of information given to it
    glEnableVertexAttribArray(0);
    //To save the memory
    unsigned int VertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(VertexShader,1,&SquareVertexShaderSource,NULL);
    glCompileShader(VertexShader);

    unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader,1,&SquareFragmentShaderSource,NULL);
    glCompileShader(fragmentShader);

    unsigned int MainShader = glCreateProgram();
    glAttachShader(MainShader,VertexShader);
    glAttachShader(MainShader,fragmentShader);

    glUseProgram(MainShader);

    glDeleteShader(VertexShader);
    glDeleteShader(fragmentShader);

    while(!glfwWindowShouldClose(window))
    {   
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES, 0, 6);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteProgram(MainShader);
    glfwTerminate();
    return 0;
}