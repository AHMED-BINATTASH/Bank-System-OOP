#include <iostream>
#include "clsBankClient.h"
#include "clsLoginScreen.h"


int main()
{

	while (true)
	{

		if (!clsLoginScreen::ShowLoginScreen()) {

			break;  // Exit loop if login screen returns false
		}
	}

	return 0;
}