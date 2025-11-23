#pragma comment(lib, "winmm.lib")
#pragma comment(lib, "opengl32.lib")

#include <iostream>
#include <thread>
#include "BaseRunner.h"
#include "IETThread.h"


int main() 
{
	BaseRunner::getInstance()->run();
}