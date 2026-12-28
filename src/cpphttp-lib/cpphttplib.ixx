module;

#define CPPHTTPLIB_OPENSSL_SUPPORT
#include <httplib.h>

export module cpphttplib;
import std;

export namespace httplib
{
	using 
		httplib::Server,
		httplib::SSLServer,
		httplib::Request,
		httplib::Response
		;
}
