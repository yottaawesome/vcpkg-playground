#define CPPHTTPLIB_OPENSSL_SUPPORT
#include <httplib.h>

import std;

auto main() -> int
{
	// HTTP
	auto svr = httplib::Server{};

	// HTTPS
	//httplib::SSLServer svr("./cert.pem", "./key.pem");

	svr.Get(
		"/hi", 
		[](const httplib::Request&, httplib::Response& res) 
		{
			res.set_content("Hello World!", "text/plain");
		});

	svr.listen("0.0.0.0", 8080);

	return 0;
}

