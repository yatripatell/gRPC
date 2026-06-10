#include <grpcpp/grpcpp.h>
#include "order.grpc.pb.h"

#include <iostream>
#include <map>
#include <ctime>

using grpc::Server;
using grpc::ServerBuilder;
using grpc::ServerContext;
using grpc::Status;

using order::OrderService;
using order::OrderRequest;
using order::OrderReply;
using order::OrderId;

class OrderServiceImpl final : public OrderService::Service
{
	private:
		std::map<int, OrderReply> orders;
		int current_id = 1;

	public:

		Status PlaceOrder(ServerContext* context, const OrderRequest* request, OrderReply* reply) override
		{
			std::cout << "\n========== NEW ORDER ==========\n";

			std::cout << "Item      : " << request->item() << '\n';

			std::cout << "Quantity  : " << request->quantity() << '\n';

			std::cout << "RequestID : " << request->request_id() << '\n';

			/*
			 * Validation 1
			 */
			if (request->quantity() <= 0)
			{
				reply->mutable_status()->set_code(order::STATUS_INVALID_REQUEST);

				reply->mutable_status()->set_all_ok(false);

				reply->mutable_status()->set_message("Quantity must be > 0");

				return Status::OK;
			}

			/*
			 * Validation 2
			 */
			if (request->client_info().client_version()!= "2.0")
			{
				reply->mutable_status()->set_code(order::STATUS_UNSUPPORTED_VERSION);

				reply->mutable_status()->set_all_ok(false);

				reply->mutable_status()->set_message("Unsupported Client Version");

				return Status::OK;
			}

			/*
			 * Success
			 */
			reply->mutable_status()->set_code(order::STATUS_OK);

			reply->mutable_status()->set_all_ok(true);

			reply->mutable_status()->set_message("Order placed successfully");

			reply->set_id(current_id);

			reply->set_item(request->item());

			reply->set_quantity(request->quantity());

			reply->set_order_status("CONFIRMED");

			reply->set_priority(request->priority());

			reply->set_express_delivery(request->express_delivery());

			reply->set_request_id(request->request_id());

			reply->set_timestamp(time(NULL));

			orders[current_id] = *reply;

			std::cout<< "Stored Order ID : "<< current_id<< std::endl;

			current_id++;

			return Status::OK;
		}

		Status GetOrder(ServerContext* context, const OrderId* request, OrderReply* reply) override
		{
			auto it = orders.find(request->id());

			if (it == orders.end())
			{
				reply->mutable_status()->set_code(order::STATUS_ORDER_NOT_FOUND);

				reply->mutable_status()->set_all_ok(false);

				reply->mutable_status()->set_message("Order not found");

				return Status::OK;
			}

			*reply = it->second;

			return Status::OK;
		}
};

int main()
{
	std::string server_address ="0.0.0.0:50051";

	OrderServiceImpl service;

	ServerBuilder builder;

	builder.AddListeningPort(server_address,grpc::InsecureServerCredentials());

	builder.RegisterService(&service);

	std::unique_ptr<Server> server(builder.BuildAndStart());

	std::cout<< "Server started at "<< server_address<< std::endl;

	server->Wait();

	return 0;
}
