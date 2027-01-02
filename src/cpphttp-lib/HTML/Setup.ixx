module;

#define CPPHTTPLIB_OPENSSL_SUPPORT
#include <httplib.h>

export module CppServer:Setup;
import std;
import cpphttplib;

export namespace Setup
{
	[[nodiscard]]
	auto ReadHtmlFile(std::filesystem::path file) -> std::string
	{
		file = std::filesystem::path{ "html" } / file;

		if (not std::filesystem::exists(file))
			throw std::runtime_error{ std::format("Not found: {}", file.string()) };

		auto ifstream = std::ifstream{ file.string() };
		if (ifstream.bad())
			throw std::runtime_error{ std::format("Failed opening file: {}", file.string()) };

		auto ss = std::ostringstream{};
		ss << ifstream.rdbuf();
		return std::move(ss).str();
	}

	auto HttpGet(std::string_view fileName, httplib::Response& res, const std::string& contentType) -> void
	try
	{
		res.set_content(ReadHtmlFile(fileName), contentType);
	}
	catch (const std::exception& ex)
	{
		res.status = 500;
	}
	catch (...)
	{
		res.status = 500;
	}

	[[nodiscard]]
	auto Setup() -> std::unique_ptr<httplib::Server>
	{
		// HTTP
		auto svr = std::make_unique<httplib::Server>();

		// HTTPS
		//httplib::SSLServer svr("./cert.pem", "./key.pem");

		svr->Get(
			"/index",
			[](const httplib::Request&, httplib::Response& res)
			{
				Setup::HttpGet("index.html", res, "text/html");
			});

		svr->Get(
			"/style.css",
			[](const httplib::Request&, httplib::Response& res)
			{
				Setup::HttpGet("style.css", res, "text/css");
			});

		return svr;
	}
}