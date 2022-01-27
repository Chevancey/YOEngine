#include "Inputs.h"


//std::vector<KeyInput*> KeyInput::_instances;
//
//KeyInput::KeyInput(std::vector<int> keysToMonitor) : _isEnabled(true) {
//    for (int key : keysToMonitor) {
//        _keys[key] = false;
//    }
//     Add this instance to the list of instances
//    KeyInput::_instances.push_back(this);
//}
//
//KeyInput::~KeyInput() {
//     Remove this instance from the list of instances
//    _instances.erase(std::remove(_instances.begin(), _instances.end(), this), _instances.end());
//}
//
//bool KeyInput::getIsKeyDown(int key) {
//    bool result = false;
//    if (_isEnabled) {
//        std::map<int, bool>::iterator it = _keys.find(key);
//        if (it != _keys.end()) {
//            result = _keys[key];
//        }
//    }
//    return result;
//}
//
//void KeyInput::setIsKeyDown(int key, bool isDown) {
//    std::map<int, bool>::iterator it = _keys.find(key);
//    if (it != _keys.end()) {
//        _keys[key] = isDown;
//    }
//}
//
//void KeyInput::setupKeyInputs(Window& window) {
//    glfwSetKeyCallback(window.windowDef, KeyInput::callback);
//}
//
//void KeyInput::callback(GLFWwindow* window, int key, int scancode, int action, int mods) {
//     Send key event to all KeyInput instances
//    for (KeyInput* keyInput : _instances) {
//        std::cout << std::to_string(key) << std::endl;
//        keyInput->setIsKeyDown(key, action != GLFW_RELEASE);
//    }
//}

bool Inputs::keys[1024] = { false };
bool Inputs::firstMouse = true;
float Inputs::lastX = 1536.0f;
float Inputs::lastY = 864.0f;
//float Inputs::xOffset;
//float Inputs::yOffset;

Inputs::Inputs(Window& window_, Camera& camera_)
	:
	//currentWindow(&window_),
	currentCamera(&camera_)
{
	currentWindow = &window_;
	//currentWindow = window_;
	//width = currentWindow->getWidth();
	//height = currentWindow->getHeight();

	glfwSetKeyCallback(currentWindow->windowDef, KeyCallbackStatic);
	glfwSetCursorPosCallback(currentWindow->windowDef, MouseCallbackStatic);
}

Inputs::~Inputs()
{
}

void Inputs::KeyCallbackStatic(GLFWwindow* window, int key, int scancode, int action, int mode)
{
	Inputs* that = static_cast<Inputs*>(glfwGetWindowUserPointer(window));
	that->KeyCallback(window, key, scancode, action, mode);
}

void Inputs::KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mode)
{
	// all available keys are assigned
	if (key >= 0 && key < 1024)
	{
		if (action == GLFW_PRESS)
		{
			keys[key] = true;
		}
		if (action == GLFW_RELEASE)
		{
			keys[key] = false;
		}
	}
}

void Inputs::MouseCallbackStatic(GLFWwindow* window, double xPos, double yPos)
{
	Inputs* that = static_cast<Inputs*>(glfwGetWindowUserPointer(window));
	that->MouseCallback(window, xPos, yPos);
}

void Inputs::MouseCallback(GLFWwindow* window, double xPos, double yPos)
{
	// mouse inputs captured
	if (firstMouse)
	{
		lastX = xPos;
		lastY = yPos;
		firstMouse = false;
	}

	GLfloat xOffset = xPos - lastX;
	GLfloat yOffset = lastY - yPos;

	lastX = xPos;
	lastY = yPos;
	
	currentCamera->MouseMovement(xOffset, yOffset, true);
}

//float Inputs::getX() 
//{
//	return xOffset;
//}
//
//float Inputs::getY() 
//{
//	return yOffset;
//}

//void Inputs::DoMovement(double deltaTime, Camera* camera)
//{
//	// Key movement processed
//	if (keys[GLFW_KEY_W])
//	{
//		camera->ProcessKeyboard(FORWARD, deltaTime);
//	}
//
//	if (keys[GLFW_KEY_S])
//	{
//		camera->ProcessKeyboard(BACKWARD, deltaTime);
//	}
//
//	if (keys[GLFW_KEY_A])
//	{
//		camera->ProcessKeyboard(LEFT, deltaTime);
//	}
//
//	if (keys[GLFW_KEY_D])
//	{
//		camera->ProcessKeyboard(RIGHT, deltaTime);
//	}
//
//	if (keys[GLFW_KEY_SPACE])
//	{
//		camera->ProcessKeyboard(UP, deltaTime);
//	}
//
//	if (keys[GLFW_KEY_LEFT_SHIFT])
//	{
//		camera->ProcessKeyboard(DOWN, deltaTime);
//	}
//
//	if (keys[GLFW_KEY_F])
//	{
//		glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
//	}
//	else
//	{
//		glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
//	}
//
//	//if (keys[GLFW_KEY_RIGHT])
//	//{
//	//	timeForward = 1;
//	//}
//	//else if (keys[GLFW_KEY_LEFT])
//	//{
//	//	timeForward = -1;
//	//}
//	//else
//	//{
//	//	timeForward = 0;
//	//}
//
//	//if (keys[GLFW_KEY_UP])
//	//{
//	//	timeSolstice = 1;
//	//}
//	//else if (keys[GLFW_KEY_DOWN])
//	//{
//	//	timeSolstice = -1;
//	//}
//	//else
//	//{
//	//	timeSolstice = 0;
//	//}
//}