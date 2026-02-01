#ifndef SERVERIMPL_H
#define SERVERIMPL_H

#include <string>
#include <string_view>
#include <memory>

#include <grpcpp/grpcpp.h>
#include "chat.grpc.pb.h"

/*!
 * \brief The ServerImpl class
 * \note Implements the ChatService server that receives messages from Gateway.
 *       This class handles the final processing of chat messages.
 */
class ServerImpl : public chat::ChatService::Service
{
public:
    /*!
     * \brief Ctor for ServerImpl class
     * \param server_address The address where the server will listen for incoming connections
     */
    explicit ServerImpl(const std::string_view server_address);
    ~ServerImpl();

    /*!
     * \brief Run the gRPC server
     * \note Starts the server and begins listening for incoming connections.
     *       This method blocks until the server is shut down.
     */
    void Run();

    /*!
     * \brief Handle incoming message stream from Gateway
     * \param context Server context for the RPC call
     * \param reader Reader for the stream of TextMessage from Gateway
     * \param response Empty response to send back
     * \return gRPC status of the operation
     */
    grpc::Status SendMessages(grpc::ServerContext* context,
                              grpc::ServerReader<chat::TextMessage>* reader,
                              chat::EmptyResponse* response) override;

private:
    /*!
     * \brief m_server_address
     * \note The address where the server listens for incoming connections (used in Run())
     */
    std::string m_server_address;

    /*!
     * \brief m_server
     * \note gRPC server instance that handles incoming connections and routes requests
     */
    std::unique_ptr<grpc::Server> m_server;
};

#endif // SERVERIMPL_H
