//simple fun bash util
#include <iostream>
#include <string>
#include <asio.hpp>
#include <thread>
void reader(int id, asio::ip::tcp::socket& socket) 
{
    try {
        while(1){
            char reply[1024] = {0};
            socket.read_some(asio::buffer(reply));
            std::cout << reply << std::endl;
        };
    }
    catch (std::exception& e) {
        std::cout << e.what() << std::endl;
        std::exit(0);
    };
};
int main(int argc, char *argv[])
{
    if (argv[1] == nullptr)
    {
        std::cout << "кетчуп" << std::endl;
    }
    else
    {
        std::string arg = argv[1];
        if (arg == "-h" || arg == "--help")
        {
            std::cout << "zero v2.2.1\n    -h --help | shows this help\n    -n --name | print hi\n    -c --connect | connect to server (tcp client)" << std::endl;
        }
        else if (arg == "-l" || arg == "--leaf")
        {
            std::cout << "what the fuck do you mean?? what the fuck is leaf??" << std::endl;
        }
        else if (arg == "-n" || arg == "--name")
        {
            if (argv[2] == nullptr)
            {
                std::cout << "Invalid Input, use --help" << std::endl;
            }
            else
            {
                std::string name = argv[2];
                std::cout << "Привет, " << name << "!" << std::endl;
            };
        }
        else if (arg == "-c" || arg == "--connect")
        {
            std::string addr;
            std::string portstr;
            if (argv[2] == nullptr || argv[3] == nullptr)
            {
                std::cout << "addres: ";
                std::cin >> addr;
                std::cout << "port: ";
                std::cin >> portstr;
                std::cin.ignore();
            }
            else
            {
                addr = argv[2];
                portstr = argv[3];
            };
            try
            {
                std::string msg;
                int port = std::stoi(portstr);
                asio::io_context io;
                asio::ip::tcp::socket socket(io);
                asio::ip::tcp::endpoint ep(asio::ip::make_address(addr), port);
                socket.connect(ep);
                std::thread t(reader, 1, std::ref(socket));
                t.detach();
                while (1)
                {
                    std::cout << addr << ":" << port << ">";
                    std::getline(std::cin, msg);
                    msg += "\r\n";
                    socket.send(asio::buffer(msg));
                };
            }
            catch (std::exception &e)
            {
                std::cout << e.what() << std::endl;
            };
        }
    };
    return 0;
}
