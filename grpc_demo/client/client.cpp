#include <grpcpp/grpcpp.h>
#include "order.grpc.pb.h"

using grpc::Channel;
using grpc::ClientContext;
using grpc::Status;

using order::OrderService;
using order::OrderRequest;
using order::OrderReply;
using order::OrderId;

class OrderClient {
	std::unique_ptr<OrderService::Stub> stub;

	public:
	OrderClient(std::shared_ptr<Channel> channel)
		: stub(OrderService::NewStub(channel)) {}

	void PlaceOrder() {
		OrderRequest request;
		request.set_item("Pizza");
		request.set_quantity(2);

		OrderReply reply;
		ClientContext context;

		Status status = stub->PlaceOrder(&context, request, &reply);

		if (status.ok()) {
			std::cout << "Order placed! ID: " << reply.id() << std::endl;
		}
	}

	void GetOrder(int id) {
		OrderId request;
		request.set_id(id);

		OrderReply reply;
		ClientContext context;

		Status status = stub->GetOrder(&context, request, &reply);

		if (status.ok()) {
			std::cout << "Order: " << reply.item()
				<< " x" << reply.quantity()
				<< " Status: " << reply.status() << std::endl;
		}
	}
};

int main() {
	OrderClient client(
			grpc::CreateChannel("localhost:50051",
				grpc::InsecureChannelCredentials()));

	client.PlaceOrder();
	client.GetOrder(1);
}
