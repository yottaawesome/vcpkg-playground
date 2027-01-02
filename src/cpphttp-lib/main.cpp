import std;
import CppServer;

// MSVC bug, won't compile, hence the redundant include for httplib: https://developercommunity.microsoft.com/t/C-Modules:-LNK2019-unresolved-external/11159803
auto main() -> int
{
	auto server = Setup::Setup();
	server->listen("0.0.0.0", 8080);

	return 0;
}

