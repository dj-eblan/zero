#echo server on python#
import socket
s=socket.socket(socket.AF_INET, socket.SOCK_STREAM)
s.bind(("127.0.0.1", 7))
s.settimeout(1)
s.listen(1)
while(1):
    try:
        client, addr = s.accept()
        print("подключен: ", client)
    except TimeoutError:
        continue
    while(1):
        try:
            dataraw = client.recv(1024)
            if not dataraw:
                client.close()
                break
            data = dataraw.decode('utf-8')
            print(data)
            if data.lstrip() == "exit":
                client.close()
                break
            else:
                client.sendall(dataraw)
        except KeyboardInterrupt:
            break
        except Exception as e:
            print(e)
s.close()