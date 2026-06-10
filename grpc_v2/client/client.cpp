#include <grpcpp/grpcpp.h>
#include "order.grpc.pb.h"

#include <iostream>

using grpc::Channel;
using grpc::ClientContext;
using grpc::Status;

using order::OrderService;
using order::OrderRequest;
using order::OrderReply;
using order::OrderId;

class OrderClient
{
private:
        std::unique_ptr<OrderService::Stub> stub;

public:

        OrderClient(
                std::shared_ptr<Channel> channel) : stub(OrderService::NewStub(channel))
        {
        }

        void PlaceOrder()
        {
                OrderRequest request;

                request.set_item("Pizza");

                request.set_quantity(2);

                request.set_priority(order::HIGH);

                request.set_express_delivery(true);

                request.set_notify_customer(true);

                request.set_coupon_code("SAVE20");

                request.set_request_id("REQ-001");

                request.mutable_client_info()->set_client_name("DemoClient");

                request.mutable_client_info() ->set_client_version("2.0");

                request.mutable_client_info() ->set_machine_name("Laptop");

                OrderReply reply;

                ClientContext context;

                Status status = stub->PlaceOrder( &context, request, &reply);

                if (!status.ok())
                {
                        std::cout<< "RPC Failed\n";
                        return;
                }

                std::cout << "\n=== PLACE ORDER RESPONSE ===\n";

                std::cout << "Code     : " << reply.status().code() << '\n';

                std::cout << "All OK   : " << reply.status().all_ok() << '\n';

                std::cout << "Message  : " << reply.status().message() << '\n';

                std::cout << "Order ID : " << reply.id() << std::endl;
        }

        void GetOrder(int id)
        {
                OrderId request;

                request.set_id(id);

                OrderReply reply;

                ClientContext context;

                Status status = stub->GetOrder(&context, request, &reply);

                if (!status.ok())
                {
                        std::cout<< "RPC Failed\n";
                        return;
                }

                std::cout<< "\n=== GET ORDER RESPONSE ===\n";

                std::cout<< "Code : "<< reply.status().code()<< '\n';

                std::cout << "Message : "<< reply.status().message() << '\n';

                if (reply.status().all_ok())
                {
                        std::cout<< "Item : "<< reply.item()<< '\n';

                        std::cout<< "Qty : "<< reply.quantity() << '\n';

                        std::cout<< "Status : "<< reply.order_status()<< '\n';

                        std::cout<< "Timestamp : "<< reply.timestamp()<< '\n';
                }
        }
};

int main()
{
        OrderClient client(grpc::CreateChannel("localhost:50051",grpc::InsecureChannelCredentials()));

        client.PlaceOrder();

        client.GetOrder(1);

        client.GetOrder(999);

        return 0;
}
