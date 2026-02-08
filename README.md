# gRPC транслятор: Клиент → Шлюз ApiGateway → Сервер

![C++](https://img.shields.io/badge/C++17-00599C?logo=cplusplus&logoColor=white)
![gRPC](https://img.shields.io/badge/gRPC-3C7BC2?logo=googlegrpc&logoColor=white)
![CMake](https://img.shields.io/badge/CMake-064F8C?logo=cmakebuildsystem&logoColor=white)

## Описание
Консольное приложение, которое демонстрирует возможность добавления **промежуточного шлюза (gateway)** между клиентом и сервером с помощью **gRPC** в C++17. Клиент отправляет сообщения → шлюз их принимает и пересылает → сервер их получает и выводит в консоль.

## Пример
<div align="center">
  <img src="https://github.com/user-attachments/assets/73cfbba2-aa56-4315-b9b9-6064123347b0" alt="image" width="70%">
  <p>Рис. 1 — Запущенный сервер.</p>
</div> 

<table>
  <tr>
    <td>
      <figure>
        <img src="https://github.com/user-attachments/assets/72f06f99-9fe7-46a7-bbc6-95646f2404c7" alt="Image 2">
        <figcaption>Рис. 2 — Запущенный шлюз Gateway.</figcaption>
      </figure>
    </td>
     <td>
      <figure>
        <img src="https://github.com/user-attachments/assets/0800c8c1-6a9b-4914-9558-a080ff2d0b74" alt="Image 2">
        <figcaption>Рис. 3 — Запущенный клиент.</figcaption>
      </figure>
    </td>
  </tr>
</table>

## Структура
```
cpp-grpc-gateway/
├── client/               ← клиент
│   ├── main.cpp
│   ├── ClientImpl.*
├── gateway/              ← шлюз Gateway
│   ├── main.cpp
│   ├── GatewayImpl.*
├── server/               ← сервер
│   ├── main.cpp
│   ├── ServerImpl.*
├── proto/                ← .proto файл
│   └── chat.proto
├── CMakeLists.txt
└── README.md
```

## Требования, установка и запуск

* C++17
* CMake 3.16+
* gRPC

1. Установка с помощью vcpkg
```bash
.\vcpkg.exe install protobuf protobuf:x64-windows
.\vcpkg.exe install grpc:x64-windows
.\vcpkg integrate install
```

2. Сборка проекта
Требуется указать свой путь к `-DCMAKE_TOOLCHAIN_FILE`.
Вместо `Release` можно указать `Debug`.

```bash
mkdir build && cd build
cmake .. -DCMAKE_TOOLCHAIN_FILE:UNINITIALIZED=C:/.dev/vcpkg/scripts/buildsystems/vcpkg.cmake
cmake --build . --config Release
```

3. Запуск
   
   * Вариант 1: Запусть собранный `cpp-grpc-gateway.exe`. После этого на экране появятся 3 консольных окна: `server.exe`, `gateway.exe`, `client.exe`.
   
   * Вариант 2: Запустить сначала `server.exe`, затем `gateway.exe`, в последнюю очередь `client.exe`.

После запуска в окне сервера указать адрес и порт шлюза Gateway. После этого в окне клиента указать адрес и порт шлюза Gateway. **Можно отдельно запускать новых клиентов** через `client.exe`, их может быть неограниченное количество.
