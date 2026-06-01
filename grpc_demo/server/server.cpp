#include <grpcpp/grpcpp.h>
#include "order.grpc.pb.h"
#include <map>
#include <iostream>

using grpc::Server;
using grpc::ServerBuilder;
using grpc::ServerContext;
using grpc::Status;

using order::OrderService;
using order::OrderRequest;
using order::OrderReply;
using order::OrderId;

class OrderServiceImpl final : public OrderService::Service {
	std::map<int, OrderReply> orders;
	int current_id = 1;

	Status PlaceOrder(ServerContext* context, const OrderRequest* request,
			OrderReply* reply) override {

		std::cout << "[SERVER] Received Order Request:" << std::endl;
		std::cout << "Item: " << request->item() << std::endl;
		std::cout << "Quantity: " << request->quantity() << std::endl;

		reply->set_id(current_id);
		reply->set_item(request->item());
		reply->set_quantity(request->quantity());
		reply->set_status("CONFIRMED");

		orders[current_id] = *reply;

		std::cout << "[SERVER] Order stored with ID: " << current_id << std::endl;

		current_id++;

		return Status::OK;
	}
	Status GetOrder(ServerContext* context, const OrderId* request,
			OrderReply* reply) override {
		if (orders.find(request->id()) == orders.end()) {
			return Status(grpc::NOT_FOUND, "Order not found");
		}

		*reply = orders[request->id()];
		return Status::OK;
	}
};

int main() {
	std::string address("0.0.0.0:50051");
	OrderServiceImpl service;

	ServerBuilder builder;
	builder.AddListeningPort(address, grpc::InsecureServerCredentials());
	builder.RegisterService(&service);

	std::unique_ptr<Server> server(builder.BuildAndStart());
	std::cout << "Server running at " << address << std::endl;

	server->Wait();
}
