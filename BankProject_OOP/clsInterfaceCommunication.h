#pragma once
#include<iostream>
#include <string>
using namespace std;

class clsInterfaceCommunication
{
public:

	virtual void SendEmail(string Tital, string Body) = 0;
	virtual void SendFax(string Tital, string Body) = 0;
	virtual void SendSms(string Tital, string Body) = 0;
};

