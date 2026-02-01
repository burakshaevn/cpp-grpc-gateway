#ifndef GATEWAYIMPL_H
#define GATEWAYIMPL_H

#include <string>
#include <string_view>
#include <memory>

#include <grpcpp/grpcpp.h>
#include "chat.grpc.pb.h"

/*!
 * \brief The GatewayImpl class
 */
class GatewayImpl : public chat::ChatService::Service
{
public:
    /*!
     * \brief Ctor for GatewayImpl class
     * \param gateway_listen_address - listen address for clients
     * \param server_address - server address for connection
     */
    explicit GatewayImpl(const std::string_view gateway_listen_address, const std::string_view server_address);
    ~GatewayImpl();

    virtual grpc::Status SendMessages(grpc::ServerContext* context,
                                      grpc::ServerReader<chat::TextMessage>* reader,
                                      chat::EmptyResponse* response) override;

    /*!
     * \brief Run
     */
    void Run();

private:
    /*!
     * \brief m_gateway_address
     * \note the address where Gateway listens to clients (used in `Run()`)
     */
    std::string m_gateway_address;

    /*!
     * \brief m_server_stub
     * \note client stub for calling Server methods
     */
    std::unique_ptr<chat::ChatService::Stub> m_stub;

    /*!
     * \brief m_server
     * \note gRPC server instance that listens for client connections
     */
    std::unique_ptr<grpc::Server> m_server;

};

#endif // GATEWAYIMPL_H
