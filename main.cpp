#include <iostream>
#include <glad/glad.h>
#include <glfw/glfw3.h>



int main (){

    //Incase glfw in not setup properly
    if(!glfwInit()){

        std::cout << "Error" << std::endl;
    }
    //GLSI CODe
    const char * VertexShaderSource = 
    "#version 330 core\n"
    "layout (location = 0) in vec3 aPos;\n"
    "void main()\n"
    "{\n"
    "   gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
    "}\0";
    //GLSI CODE
    const char * FragmentShaderSource =
    "#version 330 core\n"
    "out vec4 FragColor;\n"
    "void main (){\n"
    "   FragColor = {1.0f,0.5f,0.1f,1.0f};\n"
    "}\n\0";

    //Setting Window
    int ScreenWidth = 800;//ScreenWidth = Width of the window
    int ScreenHeight = 800;//Screenheight = Height of the Window
    const char * Title = "OpenGlWindow";//title
    //Hints which version are there
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR,3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR,3);
    glfwWindowHint(GLFW_OPENGL_PROFILE,GLFW_OPENGL_CORE_PROFILE);

    //creating the window
    //glfwCreateWindow creates the window by giving signal to the operating system
    //GLFWwindow gets the adress and setups the information correctly for the other functions to process

    GLFWwindow* window = glfwCreateWindow(ScreenWidth,ScreenHeight,Title,NULL,NULL);


    //Tells the glfw to do all things in window 
    glfwMakeContextCurrent(window);
    //gladLoadGLLoader loads the thing but it doesnt know which OS so
    //glfwGetProcAddress is used to give it that data
    //Since glfwGetProcAdress is not understandable for loader we use (GLADloadproc) a typecast to make it suitable
    gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);

    //Justs creates an empty Id in GPU
    unsigned int VertexShader = glCreateShader(GL_VERTEX_SHADER);
    //Gives all the arguments requried to activate the VertexShader
    //CPU copies the memory given by those arguments
    glShaderSource(VertexShader,1,&VertexShaderSource,NULL);
    //Runs the shader
    glCompileShader(VertexShader);
    //Creates the fragement shader
    unsigned int FragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(FragmentShader,1,&FragmentShaderSource,NULL);
    glCompileShader(FragmentShader);

    unsigned int ShaderProgram = glCreateProgram();
    glAttachShader(ShaderProgram,VertexShader);
    glAttachShader(ShaderProgram,FragmentShader);
    glLinkProgram(ShaderProgram);
    
    //Deleting the shader because we dint need it anymore
    glDeleteShader(VertexShader);
    glDeleteShader(FragmentShader);

    //Vertices to load data
    float vertices[]  = {
        0.0f,0.5f,0.0f,
        -0.5f,-0.5f,0.0f,
        0.5f,-0.5f,0.0f
    };
    // VAO stores how to read that data to GPU
    // VBO is the data which contains raw pixel to draw in screen

    unsigned int VAO,VBO; //Unsigned int is used for making VAO,VBO 
    glGenVertexArrays(1,&VAO);//Gen Id for VAO
    glGenBuffers(1,&VBO);//Gen ID for Buffer

    glBindVertexArray(VAO);//To activate the VAO

    glBindBuffer(GL_ARRAY_BUFFER,VBO);//Connects GL_ARRAY BUFFER TO THE VBO
    //This changes the VBO
    glBufferData(GL_ARRAY_BUFFER,sizeof(vertices),vertices,GL_STATIC_DRAW);//GIVES THE ARITUBUTES TO USE 

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    //Gives Null Value to those to save up memory
    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER,0);

    while(!glfwWindowShouldClose(window)){
        //Gives that value to GL_COLOR_BUFFER_BIT
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f); // Set background color (Dark Teal)
        //Draws the color given by glClearColor in GL_COLOR_BUFFER_BIT
        glClear(GL_COLOR_BUFFER_BIT); 
        // Activate the shader program
        glUseProgram(ShaderProgram);
        // Bind the triangle configuration state
        glBindVertexArray(VAO);
        // Draw the primitive triangle using 3 vertices starting from index 0
        glDrawArrays(GL_TRIANGLES, 0, 3);
        // Swaos the old buffer after processing the new one
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
