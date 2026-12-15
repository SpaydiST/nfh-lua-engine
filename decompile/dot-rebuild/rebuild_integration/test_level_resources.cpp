#include "level_resources.hpp"
#include <cassert>
#include <stdexcept>
int main(int argc,char** argv) {
    if (argc!=2) return 2;
    auto resources=nfh::rebuild::readLevel(nfh::bnd::Archive::open(argv[1]),"example");
    assert(resources.layout.alias=="example" && resources.tricks.size()==1);
    assert(resources.tricks[0].quota[0]==15 && !resources.tricks[0].quota[3]);
    try {
        (void)nfh::rebuild::buildRoutingGraph(resources.layout,{});
        return 3;
    } catch (const std::runtime_error&) {}
    using namespace nfh::b84::routing;
    const auto graph=nfh::rebuild::buildRoutingGraph(resources.layout,
      {{"a/b",{1,0},routing_door_mask,{}},{"b/a",{3,0},routing_door_mask,{}}});
    const auto a=graph.findRoom("a").value(), b=graph.findRoom("b").value();
    assert(graph.room(a).outgoing.size()==1 && graph.room(a).outgoing[0].destination==b);
    assert(graph.room(b).outgoing.empty());
}
