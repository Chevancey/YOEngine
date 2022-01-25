//#pragma once
//
////STD
//#include <memory>
//#include <map>
//#include <vector>
//#include <algorithm>
//#include <iostream>
//
////GlEW
//#include <GL/glew.h>
//
//// GLFW
//#include <GLFW/glfw3.h>
//
////GLM
//#include <glm/glm.hpp>
//#include <glm/gtc/matrix_transform.hpp>
//#include <glm/gtc/type_ptr.hpp>
//#include <glm/gtx/string_cast.hpp>
//
////#include "Camera.h"
//#include "Window.h"
//#include <map>
//#include <vector>
//
//class KeyInput {
//    // Main KeyInput functionality
//public:
//    // Takes a list of which keys to keep state for
//    KeyInput(std::vector<int> keysToMonitor);
//    ~KeyInput();
//    // If this KeyInput is enabled and the given key is monitored,
//    // returns pressed state.  Else returns false.
//    bool getIsKeyDown(int key);
//    // See _isEnabled for details
//    bool getIsEnabled() { return _isEnabled; }
//    void setIsEnabled(bool value) { _isEnabled = value; }
//private:
//    // Used internally to update key states.  Called by the GLFW callback.
//    void setIsKeyDown(int key, bool isDown);
//    // Map from monitored keyes to their pressed states
//    std::map<int, bool> _keys;
//    // If disabled, KeyInput.getIsKeyDown always returns false
//    bool _isEnabled;
//
//    // Workaround for C++ class using a c-style-callback
//public:
//    // Must be called before any KeyInput instances will work
//    static void setupKeyInputs(Window& window);
//private:
//    // The GLFW callback for key events.  Sends events to all KeyInput instances
//    static void callback(
//        GLFWwindow* window, int key, int scancode, int action, int mods);
//    // Keep a list of all KeyInput instances and notify them all of key events
//    static std::vector<KeyInput*> _instances;
//};
//
////class Inputs{
////public:
////
////	Inputs(Window& window_, Camera& camera);
////	~Inputs();
////
////	int height, width;
////
////	GLfloat lastX = width / 2.0f;
////	GLfloat lastY = height / 2.0f;
////
////	bool keys[1024];
////	bool firstMouse;
////
////	void DoMovement(double deltaTime);
////
////private:
////
////	static void KeyCallbackStatic(GLFWwindow* window, int key, int scancode, int action, int mode);
////	void KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mode);
////
////	static void MouseCallbackStatic(GLFWwindow* window, double xPos, double yPos);
////	void MouseCallback(GLFWwindow* window, double xPos, double yPos);
////
////	Window* currentWindow;
////	Camera* currentCamera;
////
////};