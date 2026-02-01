#ifndef CLIENTIMPL_H
#define CLIENTIMPL_H

#include <string>
#include <string_view>
#include <memory>

#include <grpcpp/grpcpp.h>
#include "chat.grpc.pb.h"

/*!
 * \brief The ClientImpl class
 * \note Client that sends messages to Gateway via gRPC streaming
 */
class ClientImpl
{
public:
    /*!
     * \brief Constructor for ClientImpl class
     * \param gateway_address The address of the Gateway server to connect to
     */
    explicit ClientImpl(const std::string_view gateway_address);
    ~ClientImpl();

    /*!
     * \brief Run the client
     * \note Connects to Gateway and starts sending messages from user input
     */
    void Run();

private:
    /*!
     * \brief m_gateway_address
     * \note The address of the Gateway server
     */
    std::string m_gateway_address;

    /*!
     * \brief m_stub
     * \note Client stub for calling Gateway methods
     */
    std::unique_ptr<chat::ChatService::Stub> m_stub;
};

#endif // CLIENTIMPL_H
